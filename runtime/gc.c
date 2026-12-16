#include "sb_internal.h"

#include <stdlib.h>

#define GC_CHUNK_SIZE 65536u
#define GC_CHUNK_MASK (~(uintptr_t)(GC_CHUNK_SIZE - 1))
#define GC_CLASS_COUNT 12
#define GC_LARGE_LIMIT 2048u

typedef struct GcChunk {
  struct GcChunk *next;
  uint32_t cell_size;
  uint32_t cell_count;
  // cells that survived the last collection
  uint32_t live;
  uint8_t *marks;
  uint8_t *cells;
} GcChunk;

typedef struct GcClass {
  uint8_t *bump;
  uint8_t *limit;
  GcChunk *current;
  uint32_t cursor;
  GcChunk *chunks;
  GcChunk *pending;
} GcClass;

typedef struct GcLarge {
  size_t size;
  bool marked;
} GcLarge;

typedef struct GcRootRange {
  const SbValue *values;
  size_t count;
} GcRootRange;

static const uint32_t gc_class_sizes[GC_CLASS_COUNT] = {
  32, 48, 64, 96, 128, 192, 256, 384, 512, 768, 1024, 2048
};

static GcClass gc_classes[GC_CLASS_COUNT];
static GcChunk *gc_spare_chunks;
static uint8_t gc_class_of[(GC_LARGE_LIMIT >> 4) + 1];

static uintptr_t *gc_chunk_table;
static size_t gc_chunk_table_cap;
static size_t gc_chunk_count;

static GcLarge **gc_large;
static size_t gc_large_count;
static size_t gc_large_cap;

static GcRootRange *gc_roots;
static size_t gc_root_count;
static size_t gc_root_cap;

static uintptr_t gc_heap_min = UINTPTR_MAX;
static uintptr_t gc_heap_max;

#define GC_LARGE_BUDGET ((size_t)64 << 20)

static size_t gc_bytes_since;
static size_t gc_threshold = 2u << 20;
static size_t gc_large_since;
static size_t gc_large_threshold = GC_LARGE_BUDGET;
static size_t gc_live_bytes;

void *sb_stack_bottom;
#if defined(SB_SOLO)
bool sb_gc_wanted;
#endif

static void gc_table_insert(uintptr_t base) {
  size_t mask = gc_chunk_table_cap - 1;
  size_t slot = (base >> 16) & mask;
  while (gc_chunk_table[slot]) {
    slot = (slot + 1) & mask;
  }
  gc_chunk_table[slot] = base;
}

static void gc_table_add(uintptr_t base) {
  if ((gc_chunk_count + 1) * 2 > gc_chunk_table_cap) {
    size_t old_cap = gc_chunk_table_cap;
    uintptr_t *old = gc_chunk_table;
    gc_chunk_table_cap = old_cap ? old_cap * 2 : 256;
    gc_chunk_table = calloc(gc_chunk_table_cap, sizeof(uintptr_t));
    for (size_t i = 0; i < old_cap; i++) {
      if (old[i]) {
        gc_table_insert(old[i]);
      }
    }
    free(old);
  }
  gc_table_insert(base);
  gc_chunk_count++;
}

static GcChunk *gc_table_find(uintptr_t base) {
  if (!gc_chunk_table_cap) {
    return NULL;
  }
  size_t mask = gc_chunk_table_cap - 1;
  size_t slot = (base >> 16) & mask;
  while (gc_chunk_table[slot]) {
    if (gc_chunk_table[slot] == base) {
      return (GcChunk *)base;
    }
    slot = (slot + 1) & mask;
  }
  return NULL;
}

static void gc_note_range(uintptr_t lo, uintptr_t hi) {
  if (lo < gc_heap_min) {
    gc_heap_min = lo;
  }
  if (hi > gc_heap_max) {
    gc_heap_max = hi;
  }
}

static void gc_chunk_setup(GcChunk *chunk, int cls) {
  uint32_t cell_size = gc_class_sizes[cls];
  // header, then one mark byte per cell, then the cells themselves
  uint32_t usable = GC_CHUNK_SIZE - (uint32_t)sizeof(GcChunk);
  uint32_t count = usable / (cell_size + 1);
  uint32_t marks_size = (count + 15u) & ~15u;
  while (sizeof(GcChunk) + marks_size + (size_t)count * cell_size > GC_CHUNK_SIZE) {
    count--;
  }
  chunk->cell_size = cell_size;
  chunk->cell_count = count;
  chunk->live = 0;
  chunk->marks = (uint8_t *)(chunk + 1);
  chunk->cells = chunk->marks + marks_size;
  memset(chunk->marks, 0, marks_size);
  chunk->next = gc_classes[cls].chunks;
  gc_classes[cls].chunks = chunk;
}

static GcChunk *gc_new_chunk(int cls) {
  GcChunk *chunk = gc_spare_chunks;
  if (chunk) {
    gc_spare_chunks = chunk->next;
  } else {
    chunk = sb_aligned_alloc(GC_CHUNK_SIZE, GC_CHUNK_SIZE);
    gc_table_add((uintptr_t)chunk);
    gc_note_range((uintptr_t)chunk, (uintptr_t)chunk + GC_CHUNK_SIZE);
  }
  gc_chunk_setup(chunk, cls);
  return chunk;
}

static void gc_refill(int cls) {
  GcClass *class = &gc_classes[cls];
  for (;;) {
    GcChunk *chunk = class->current;
    if (chunk && class->cursor < chunk->cell_count) {
      uint32_t count = chunk->cell_count;
      uint8_t *first = memchr(chunk->marks + class->cursor, 0, count - class->cursor);
      if (first) {
        uint32_t begin = (uint32_t)(first - chunk->marks);
        uint8_t *taken = memchr(first, 1, count - begin);
        uint32_t finish = taken ? (uint32_t)(taken - chunk->marks) : count;
        class->bump = chunk->cells + (size_t)begin * chunk->cell_size;
        class->limit = chunk->cells + (size_t)finish * chunk->cell_size;
        class->cursor = finish;
        return;
      }
    }
    if (class->pending) {
      class->current = class->pending;
      class->pending = class->pending->next;
    } else {
      class->current = gc_new_chunk(cls);
    }
    class->cursor = 0;
  }
}

static int gc_large_compare(const void *a, const void *b) {
  uintptr_t x = (uintptr_t)(*(GcLarge *const *)a);
  uintptr_t y = (uintptr_t)(*(GcLarge *const *)b);
  return (x > y) - (x < y);
}

static void gc_mark_address(uintptr_t addr) {
  if (addr < gc_heap_min || addr >= gc_heap_max) {
    return;
  }
  GcChunk *chunk = gc_table_find(addr & GC_CHUNK_MASK);
  if (chunk) {
    uintptr_t cells = (uintptr_t)chunk->cells;
    if (addr < cells) {
      return;
    }
    size_t index = (addr - cells) / chunk->cell_size;
    if (index >= chunk->cell_count || chunk->marks[index]) {
      return;
    }
    chunk->marks[index] = 1;
    chunk->live++;
    if (chunk->cell_size != gc_class_sizes[0]) {
      return;
    }
    const SbString *view = (const SbString *)(cells + (index * chunk->cell_size));
    if (!(view->flags & SB_STR_VIEW)) {
      return;
    }
    addr = (uintptr_t)view->chars;
    if (addr < gc_heap_min || addr >= gc_heap_max || gc_table_find(addr & GC_CHUNK_MASK)) {
      return;
    }
  }
  // maybe it points into one of the big standalone blocks
  size_t lo = 0;
  size_t hi = gc_large_count;
  while (lo < hi) {
    size_t mid = (lo + hi) / 2;
    uintptr_t start = (uintptr_t)gc_large[mid];
    if (addr < start) {
      hi = mid;
    } else if (addr >= start + sizeof(GcLarge) + gc_large[mid]->size) {
      lo = mid + 1;
    } else {
      gc_large[mid]->marked = true;
      return;
    }
  }
}

// wasm pointers are half the size, so its stacks get read in smaller bites
#if defined(__EMSCRIPTEN__)
typedef uint32_t GcWord;
#else
typedef uint64_t GcWord;
#endif

SB_INLINE void gc_mark_word(uint64_t word) {
  if ((word >> 48) == 0xFFFE) {
    word &= SB_PTR_MASK;
  }
  if (word >= gc_heap_min && word < gc_heap_max) {
    gc_mark_address((uintptr_t)word);
  }
}

void sb_gc_mark_range(const void *start, const void *end) {
  uintptr_t step = sizeof(GcWord);
  uintptr_t lo = ((uintptr_t)start + step - 1) & ~(step - 1);
  uintptr_t hi = (uintptr_t)end & ~(step - 1);
  for (uintptr_t p = lo; p < hi; p += step) {
    GcWord word;
    memcpy(&word, (const void *)p, sizeof(word));
    gc_mark_word(word);
  }
}

void sb_gc_mark_value(SbValue value) {
  gc_mark_word(sb_bits(value));
}

void sb_gc_add_roots(const SbValue *values, size_t count) {
  if (gc_root_count == gc_root_cap) {
    gc_root_cap = gc_root_cap ? gc_root_cap * 2 : 16;
    gc_roots = realloc(gc_roots, gc_root_cap * sizeof(GcRootRange));
  }
  gc_roots[gc_root_count].values = values;
  gc_roots[gc_root_count].count = count;
  gc_root_count++;
}

static void gc_clear_marks(void) {
  for (int cls = 0; cls < GC_CLASS_COUNT; cls++) {
    for (GcChunk *chunk = gc_classes[cls].chunks; chunk; chunk = chunk->next) {
      memset(chunk->marks, 0, chunk->cell_count);
      chunk->live = 0;
    }
  }
}

// no cell gets touched here
static void gc_sweep(void) {
  gc_live_bytes = 0;
  for (int cls = 0; cls < GC_CLASS_COUNT; cls++) {
    GcClass *class = &gc_classes[cls];
    GcChunk *kept = NULL;
    GcChunk *chunk = class->chunks;
    while (chunk) {
      GcChunk *next = chunk->next;
      if (chunk->live == 0) {
        chunk->cell_count = 0;
        chunk->next = gc_spare_chunks;
        gc_spare_chunks = chunk;
      } else {
        gc_live_bytes += (size_t)chunk->live * chunk->cell_size;
        chunk->next = kept;
        kept = chunk;
      }
      chunk = next;
    }
    class->chunks = kept;
    class->pending = kept;
    class->current = NULL;
    class->cursor = 0;
    class->bump = NULL;
    class->limit = NULL;
  }
  size_t kept = 0;
  for (size_t i = 0; i < gc_large_count; i++) {
    GcLarge *large = gc_large[i];
    if (large->marked) {
      large->marked = false;
      gc_live_bytes += large->size;
      gc_large[kept++] = large;
    } else {
      free(large);
    }
  }
  gc_large_count = kept;
}

__attribute__((noinline)) void sb_gc_collect(void) {
#if !defined(__EMSCRIPTEN__)
  // push every callee saved register into this frame so the scan can see them
  __builtin_unwind_init();
#endif

  qsort(gc_large, gc_large_count, sizeof(GcLarge *), gc_large_compare);
  gc_clear_marks();

  for (size_t i = 0; i < gc_root_count; i++) {
    sb_gc_mark_range(gc_roots[i].values, gc_roots[i].values + gc_roots[i].count);
  }
  sb_runtime_mark_roots();
  gc_sweep();

#if defined(SB_SOLO)
  sb_gc_wanted = false;
#endif
  gc_bytes_since = 0;
  gc_threshold = gc_live_bytes;
  if (gc_threshold < (2u << 20)) {
    gc_threshold = 2u << 20;
  }
  gc_large_since = 0;
  gc_large_threshold = gc_live_bytes > GC_LARGE_BUDGET ? gc_live_bytes : GC_LARGE_BUDGET;
}

static void gc_due(void) {
#if defined(SB_SOLO)
  sb_gc_wanted = true;
  sb_yield_flags.part.sweep = 1;
  sb_stuck = 1;
  sb_lap_mask = 0;
#else
  sb_gc_collect();
#endif
}

void *sb_gc_alloc(size_t size) {
  if (size > GC_LARGE_LIMIT) {
    gc_large_since += size;
    if (SB_UNLIKELY(gc_large_since > gc_large_threshold)) {
      gc_due();
    }
    GcLarge *large = malloc(sizeof(GcLarge) + size);
    large->size = size;
    large->marked = false;
    if (gc_large_count == gc_large_cap) {
      gc_large_cap = gc_large_cap ? gc_large_cap * 2 : 64;
      gc_large = realloc(gc_large, gc_large_cap * sizeof(GcLarge *));
    }
    gc_large[gc_large_count++] = large;
    gc_note_range((uintptr_t)large, (uintptr_t)large + sizeof(GcLarge) + size);
    return large + 1;
  }
  gc_bytes_since += size;
  if (SB_UNLIKELY(gc_bytes_since > gc_threshold)) {
    gc_due();
  }
  if (SB_UNLIKELY(!gc_class_of[1])) {
    // first call, work out which class each size rounds up to
    int cls = 0;
    for (uint32_t slot = 0; slot <= (GC_LARGE_LIMIT >> 4); slot++) {
      while (gc_class_sizes[cls] < (slot << 4)) {
        cls++;
      }
      gc_class_of[slot] = (uint8_t)(cls + 1);
    }
  }
  int cls = gc_class_of[(size + 15u) >> 4] - 1;
  GcClass *class = &gc_classes[cls];
  if (SB_UNLIKELY(class->bump == class->limit)) {
    gc_refill(cls);
  }
  void *cell = class->bump;
  class->bump += gc_class_sizes[cls];
  return cell;
}
