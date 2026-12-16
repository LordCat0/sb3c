#ifndef SB_H
#define SB_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SB_LIKELY(x) __builtin_expect(!!(x), 1)
#define SB_UNLIKELY(x) __builtin_expect(!!(x), 0)
#define SB_INLINE static inline __attribute__((always_inline))
#define SB_COLD __attribute__((noinline, cold))
#define SB_NORETURN __attribute__((noreturn))
#define SB_UNUSED __attribute__((unused))

// browsers are ONLY single threaded
#if defined(__EMSCRIPTEN__) && !defined(SB_SOLO)
#define SB_SOLO 1
#endif

// every scratch value is one double (except strings and booleans)
typedef struct SbValue {
  double d;
} SbValue;

#define SB_TAG_STR 0xFFFE000000000000ull
#define SB_TAG_BOOL 0xFFFF000000000000ull
#define SB_PTR_MASK 0x0000FFFFFFFFFFFFull

#define SB_STR_NUM_KNOWN 1u
#define SB_STR_ASCII_KNOWN 2u
#define SB_STR_ASCII 4u
#define SB_STR_STATIC 8u
#define SB_STR_JOINED 16u
#define SB_STR_VIEW 32u

// immutable utf-16 text
typedef struct SbString {
  uint32_t len;
  uint32_t flags;
  double num;
  const uint16_t *chars;
} SbString;

extern SbString sb_str_empty;
extern SbString sb_str_true;
extern SbString sb_str_false;

SB_INLINE uint64_t sb_bits(SbValue v) {
  uint64_t u;
  memcpy(&u, &v.d, sizeof(u));
  return u;
}

SB_INLINE SbValue sb_from_bits(uint64_t u) {
  SbValue v;
  memcpy(&v.d, &u, sizeof(u));
  return v;
}

SB_INLINE SbValue sb_num(double d) {
  SbValue v;
  v.d = d;
  return v;
}

SB_INLINE SbValue sb_bool(bool b) {
  return sb_from_bits(SB_TAG_BOOL | (uint64_t)b);
}

SB_INLINE SbValue sb_str(const SbString *s) {
  return sb_from_bits(SB_TAG_STR | (uint64_t)(uintptr_t)s);
}

SB_INLINE bool sb_is_str(SbValue v) {
  return (sb_bits(v) >> 48) == 0xFFFE;
}

SB_INLINE bool sb_is_bool(SbValue v) {
  return (sb_bits(v) >> 48) == 0xFFFF;
}

// real NaNs count as numbers here
SB_INLINE bool sb_is_num(SbValue v) {
  return sb_bits(v) < SB_TAG_STR;
}

SB_INLINE SbString *sb_as_str(SbValue v) {
  return (SbString *)(uintptr_t)(sb_bits(v) & SB_PTR_MASK);
}

SB_INLINE bool sb_as_bool(SbValue v) {
  return (sb_bits(v) & 1) != 0;
}

double sb_to_num_slow(SbValue v);
double sb_str_to_num(SbString *s);
double sb_str_to_num_or_nan(SbString *s);
SbString *sb_to_str_slow(SbValue v);
SbString *sb_num_to_str(double d);
bool sb_to_bool_slow(SbValue v);
bool sb_str_to_bool(const SbString *s);
double sb_zero_cold(void);

// number cast, NaN and friends land on zero
SB_INLINE double sb_to_num(SbValue v) {
  if (SB_LIKELY(v.d == v.d)) {
    return v.d;
  }
  return sb_to_num_slow(v);
}

// same cast for something already known to be a plain double
SB_INLINE double sb_nan0(double d) {
  if (SB_UNLIKELY(d != d)) {
    // the empty asm stops this from being removed in optimization
    __asm__ volatile("");
    return 0.0;
  }
  return d;
}

SB_INLINE SbString *sb_to_str(SbValue v) {
  if (sb_is_str(v)) {
    return sb_as_str(v);
  }
  return sb_to_str_slow(v);
}

SB_INLINE bool sb_to_bool(SbValue v) {
  if (sb_is_bool(v)) {
    return sb_as_bool(v);
  }
  return sb_to_bool_slow(v);
}

// number or NaN, used where scratch wants to know if text is numeric
double sb_to_num_or_nan(SbValue v);

double sb_compare(SbValue a, SbValue b);
bool sb_eq_slow(SbValue a, SbValue b);
bool sb_lt_slow(SbValue a, SbValue b);
bool sb_gt_slow(SbValue a, SbValue b);
bool sb_str_eq_ci(const SbString *a, const SbString *b);
bool sb_str_is_plain(const SbString *s);
bool sb_str_eq_ci_plain(const SbString *s, const SbString *plain);
int sb_str_cmp_ci(const SbString *a, const SbString *b);
bool sb_str_contains_ci(const SbString *hay, const SbString *needle);

SB_INLINE bool sb_eq(SbValue a, SbValue b) {
  if (SB_LIKELY(!__builtin_isunordered(a.d, b.d))) {
    return a.d == b.d;
  }
  return sb_eq_slow(a, b);
}

SB_INLINE bool sb_lt(SbValue a, SbValue b) {
  if (SB_LIKELY(!__builtin_isunordered(a.d, b.d))) {
    return a.d < b.d;
  }
  return sb_lt_slow(a, b);
}

SB_INLINE bool sb_gt(SbValue a, SbValue b) {
  if (SB_LIKELY(!__builtin_isunordered(a.d, b.d))) {
    return a.d > b.d;
  }
  return sb_gt_slow(a, b);
}

SbString *sb_str_new(const uint16_t *chars, size_t len);
SbString *sb_str_alloc(size_t len, uint16_t **chars_out);
SbString *sb_str_from_utf8(const char *utf8, size_t byte_len);
SbString *sb_str_from_cstr(const char *utf8);
char *sb_str_to_utf8(const SbString *s, size_t *len_out);
SbString *sb_str_join(SbString *a, SbString *b);
SbString *sb_str_char(uint16_t unit);
SbString *sb_str_lower(const SbString *s);
bool sb_str_eq_exact(const SbString *a, const SbString *b);
bool sb_str_is_ascii(SbString *s);

SB_INLINE SbString *sb_str_letter(SbString *s, double index) {
  if (SB_LIKELY(index >= 1.0 && index <= (double)s->len)) {
    return sb_str_char(s->chars[(size_t)index - 1]);
  }
  return &sb_str_empty;
}

SbString *sb_num_letter(double d, double index);

SB_INLINE bool sb_eq_plain(SbValue v, const SbString *plain) {
  if (SB_LIKELY(sb_is_str(v))) {
    const SbString *s = sb_as_str(v);
    return s == plain || (s->len == plain->len && sb_str_eq_ci_plain(s, plain));
  }
  return sb_eq_slow(v, sb_str(plain));
}

double sb_random(SbValue low, SbValue high);
double sb_random_num(double low, double high, bool both_int);
double sb_random_dd(double low, double high);
double sb_random_unit(void);
double sb_tan(double degrees);

double sb_mod_slow(double n, double modulus);

// whole numbers can skip the slow floating point remainder
SB_INLINE double sb_mod(double n, double modulus) {
  if (SB_LIKELY(fabs(n) < 9.2e18 && fabs(modulus) < 9.2e18)) {
    int64_t whole_n = (int64_t)n;
    int64_t whole_m = (int64_t)modulus;
    if (SB_LIKELY((double)whole_n == n && (double)whole_m == modulus && whole_m != 0)) {
      int64_t result = whole_n % whole_m;
      if (result == 0) {
        // javascript keeps the sign of the left side on a zero remainder
        return copysign(0.0, n);
      }
      if ((result ^ whole_m) < 0) {
        result += whole_m;
      }
      return (double)result;
    }
  }
  return sb_mod_slow(n, modulus);
}

// javascript flavored Math.round, halves go up and tiny negatives keep their sign
SB_INLINE double sb_round(double x) {
  double r = floor(x);
  if (x - r >= 0.5) {
    r += 1.0;
  }
  if (r == 0.0) {
    r = copysign(0.0, x);
  }
  return r;
}

SB_INLINE double sb_sin(double degrees) {
  return sb_round(sin((3.141592653589793 * degrees) / 180.0) * 1e10) / 1e10;
}

SB_INLINE double sb_cos(double degrees) {
  return sb_round(cos((3.141592653589793 * degrees) / 180.0) * 1e10) / 1e10;
}

// javascript truthiness for numbers, zero and NaN are both false
SB_INLINE bool sb_truthy(double d) {
  return d != 0.0 && d == d;
}

SB_INLINE int64_t sb_repeat_count(double times) {
  double rounded = floor(times + 0.5);
  if (rounded >= 9e18) {
    return INT64_MAX;
  }
  if (rounded >= 1.0) {
    return (int64_t)rounded;
  }
  return 0;
}

// truncating cast
SB_INLINE int64_t sb_d2i(double d) {
#if defined(__aarch64__)
  int64_t out;
  __asm__("fcvtzs %x0, %d1" : "=r"(out) : "w"(d));
  return out;
#elif defined(__x86_64__)
  int64_t out;
  __asm__("cvttsd2si %1, %0" : "=r"(out) : "x"(d));
  return out;
#elif defined(__wasm_nontrapping_fptoint__)
  return __builtin_wasm_trunc_saturate_s_i64_f64(d);
#else
  if (d >= -9.2e18 && d <= 9.2e18) {
    return (int64_t)d;
  }
  return INT64_MIN;
#endif
}

typedef struct SbList {
  SbValue *items;
  size_t len;
  size_t cap;
  uint32_t version;
  uint32_t flags;
} SbList;

extern size_t sb_list_limit;

void sb_list_grow(SbList *list, size_t min_cap);
void sb_list_delete(SbList *list, SbValue index);
void sb_list_delete_at(SbList *list, double index);
void sb_list_insert(SbList *list, SbValue index, SbValue item);
void sb_list_replace_slow(SbList *list, SbValue index, SbValue item);
SbValue sb_list_get_slow(const SbList *list, SbValue index);
double sb_list_index_of(const SbList *list, SbValue item);
bool sb_list_contains(const SbList *list, SbValue item);
SbString *sb_list_contents(const SbList *list);
void sb_list_copy(SbList *dst, const SbList *src);

SB_INLINE void sb_list_clear(SbList *list) {
  list->len = 0;
}

SB_INLINE void sb_list_push(SbList *list, SbValue item) {
  size_t len = list->len;
  if (SB_UNLIKELY(len >= sb_list_limit)) {
    return;
  }
  if (SB_UNLIKELY(len == list->cap)) {
    sb_list_grow(list, len + 1);
  }
  list->items[len] = item;
  list->len = len + 1;
}

// index is already a number here
SB_INLINE SbValue sb_list_get(const SbList *list, double index) {
  uint64_t i = (uint64_t)sb_d2i(index) - 1;
  if (SB_LIKELY(i < list->len)) {
    return list->items[i];
  }
  return sb_str(&sb_str_empty);
}

SB_INLINE SbValue sb_list_last(const SbList *list) {
  size_t len = list->len;
  if (SB_LIKELY(len > 0)) {
    return list->items[len - 1];
  }
  return sb_str(&sb_str_empty);
}

SB_INLINE void sb_list_pop(SbList *list) {
  if (SB_LIKELY(list->len > 0)) {
    list->len--;
    }
}

SB_INLINE double sb_list_get_num(const SbList *list, double index) {
  uint64_t i = (uint64_t)sb_d2i(index) - 1;
  if (SB_LIKELY(i < list->len)) {
    return sb_to_num(list->items[i]);
  }
  return 0.0;
}

// for lists that only ever hold numbers, NaN may come back as is
SB_INLINE double sb_list_get_raw(const SbList *list, double index) {
  uint64_t i = (uint64_t)sb_d2i(index) - 1;
  if (SB_LIKELY(i < list->len)) {
    return list->items[i].d;
  }
  return 0.0;
}

SB_INLINE void sb_list_replace(SbList *list, double index, SbValue item) {
  uint64_t i = (uint64_t)sb_d2i(index) - 1;
  if (SB_LIKELY(i < list->len)) {
    list->items[i] = item;
    }
}

SB_INLINE SbValue sb_list_get_any(const SbList *list, SbValue index) {
  if (SB_LIKELY(index.d == index.d)) {
    return sb_list_get(list, index.d);
  }
  return sb_list_get_slow(list, index);
}

SB_INLINE void sb_list_replace_any(SbList *list, SbValue index, SbValue item) {
  if (SB_LIKELY(index.d == index.d)) {
    sb_list_replace(list, index.d, item);
    return;
  }
  sb_list_replace_slow(list, index, item);
}

// these are filled in by the compiler
struct SbTarget;
struct SbThread;

typedef void (*SbScriptFn)(struct SbTarget *self);
typedef bool (*SbPredicateFn)(struct SbTarget *self);

enum {
  SB_HAT_FLAG,
  SB_HAT_KEY,
  SB_HAT_CLICKED,
  SB_HAT_BACKDROP,
  SB_HAT_GREATER,
  SB_HAT_BROADCAST,
  SB_HAT_CLONE,
  SB_HAT_TOUCHING,
  SB_HAT_COUNT
};

typedef struct SbScriptInfo {
  uint8_t hat;
  bool restart;
  bool edge;
  // broadcast id, key id or backdrop name depending on the hat
  int32_t match;
  SbString *match_name;
  SbScriptFn fn;
  SbPredicateFn predicate;
  uint32_t stack_hint;
} SbScriptInfo;

enum {
  SB_ASSET_NONE,
  SB_ASSET_BITMAP,
  SB_ASSET_VECTOR,
  SB_ASSET_SOUND
};

typedef struct SbCostumeInfo {
  SbString *name;
  int32_t asset;
  int32_t kind;
  // rotation center and size in stage units
  double center_x;
  double center_y;
  // image pixels per stage unit
  double resolution;
  double width;
  double height;
} SbCostumeInfo;

typedef struct SbSoundInfo {
  SbString *name;
  int32_t asset;
  int32_t kind;
} SbSoundInfo;

typedef struct SbConst {
  double num;
  SbString *str;
} SbConst;

extern SbString sb_const_true;
extern SbString sb_const_false;

typedef struct SbVarInfo {
  SbString *name;
  SbConst initial;
  bool cloud;
} SbVarInfo;

typedef struct SbListInfo {
  SbString *name;

  const SbConst *initial;
  const double *initial_nums;
  uint32_t initial_len;
} SbListInfo;

typedef struct SbSpriteInfo {
  SbString *name;
  bool is_stage;
  int32_t index;
  int32_t costume_count;
  const SbCostumeInfo *costumes;
  int32_t sound_count;
  const SbSoundInfo *sounds;
  int32_t var_count;
  const SbVarInfo *vars;
  int32_t list_count;
  const SbListInfo *lists;
  int32_t script_count;
  const SbScriptInfo *scripts;

  SbValue *static_vars;
  struct SbList *static_lists;
  // starting state directly from the project file
  double x;
  double y;
  double direction;
  double size;
  double volume;
  int32_t current_costume;
  int32_t rotation_style;
  int32_t layer_order;
  bool visible;
  bool draggable;
  double tempo;
  double video_transparency;
} SbSpriteInfo;

typedef struct SbMonitorInfo {
  int32_t kind;
  int32_t sprite;
  int32_t index;
  int32_t mode;
  SbString *label;
  SbString *param;
  SbString *opcode;
  double x;
  double y;
  double width;
  double height;
  double slider_min;
  double slider_max;
  bool visible;
  bool discrete;
} SbMonitorInfo;

typedef struct SbAssetInfo {
  uint32_t offset;
  uint32_t size;
} SbAssetInfo;

typedef struct SbProjectInfo {
  int32_t sprite_count;
  const SbSpriteInfo *const *sprites;
  int32_t broadcast_count;
  SbString *const *broadcast_names;
  const int32_t *broadcast_ids;
  const int32_t *backdrop_ids;
  bool has_edge_hats;
  int32_t monitor_count;
  const SbMonitorInfo *monitors;
  int32_t asset_count;
  const SbAssetInfo *assets;
  const uint8_t *asset_data;
  int32_t font_asset;
  // these are configured from the CLI
  double framerate;
  int32_t stage_width;
  int32_t stage_height;
  bool turbo;
  bool fencing;
  bool warp_timer;
  bool misc_limits;
  int32_t max_clones;
  int64_t list_limit;
  SbString *title;
  SbString *username;
  uint32_t extensions;
} SbProjectInfo;

extern const SbProjectInfo sb_project;

enum {
  SB_FX_COLOR,
  SB_FX_FISHEYE,
  SB_FX_WHIRL,
  SB_FX_PIXELATE,
  SB_FX_MOSAIC,
  SB_FX_BRIGHTNESS,
  SB_FX_GHOST,
  SB_FX_COUNT
};

enum {
  SB_ROT_ALL_AROUND,
  SB_ROT_LEFT_RIGHT,
  SB_ROT_DONT_ROTATE
};

typedef struct SbPenState {
  bool down;
  double color;
  double saturation;
  double brightness;
  double transparency;
  double shade;
  double diameter;
  float rgba[4];
} SbPenState;

typedef struct SbTarget {
  const SbSpriteInfo *sprite;
  struct SbTarget *original;
  SbValue *vars;
  SbList *lists;
  uint32_t id;
  bool is_stage;
  bool is_original;
  bool visible;
  bool draggable;
  bool disposed;
  bool dragging;
  bool transform_dirty;
  uint8_t rotation_style;
  int32_t current_costume;
  int32_t draw_index;
  double x;
  double y;
  double direction;
  double size;
  double volume;
  double effects[SB_FX_COUNT];
  uint32_t effect_mask;
  SbPenState pen;
  void *bubble;
  void *render;
  void *script_threads;
  uint8_t *edge_state;
  uint32_t thread_refs;
  double tempo;
  double video_transparency;
  double sound_pitch;
  double sound_pan;
  int32_t fence_costume;
  uint8_t fence_style;
  double fence_direction;
  double fence_size;
  double fence_x;
  double fence_y;
  double fence_half_x;
  double fence_half_y;
  int32_t reach_costume;
  double reach_size;
  double reach;
  double turn_direction;
  double turn_cos;
  double turn_sin;
  double move_direction;
  double move_cos;
  double move_sin;
} SbTarget;

extern SbTarget *sb_stage;

#define SB_YIELD_MULTI 0x000000FFu
#define SB_YIELD_REDRAW 0x0000FF00u
#define SB_YIELD_DEADLINE 0x00FF0000u
#define SB_YIELD_SWEEP 0xFF000000u

typedef union SbYieldFlags {
  volatile uint32_t all;
  struct {
    volatile uint8_t multi;
    volatile uint8_t redraw;
    volatile uint8_t deadline;
    volatile uint8_t sweep;
  } part;
} SbYieldFlags;

extern SbYieldFlags sb_yield_flags;
// flips on when a warp script has been hogging the cpu for too long
extern volatile uint8_t sb_stuck;
extern uint32_t sb_switch_count;

#if defined(SB_SOLO)
extern uint32_t sb_lap_mask;
extern uint32_t sb_lap_start;
void sb_peek_clock(void);

SB_INLINE uint32_t sb_first_lap(void) {
  sb_lap_start += 61;
  return sb_lap_start;
}

#define SB_LAPS(laps) uint32_t laps = sb_first_lap()
#define SB_LIFTED __attribute__((noinline, used))
#define sb_lap_due(laps) SB_UNLIKELY((++laps & sb_lap_mask) == 0)
#define sb_loop_busy(laps) ((sb_lap_due(laps) ? sb_peek_clock() : (void)0), SB_UNLIKELY(sb_yield_flags.all))
#define sb_warp_busy(laps) (sb_lap_due(laps) && (sb_peek_clock(), sb_stuck))
#else
#define SB_LAPS(laps)
#define sb_loop_busy(laps) SB_UNLIKELY(sb_yield_flags.all)
#define sb_warp_busy(laps) SB_UNLIKELY(sb_stuck)
#endif

void sb_yield(void);
void sb_yield_tick(void);
void sb_warp_stuck(void);
void sb_warp_wait(void);
void sb_warp_begin_slow(void);
SB_NORETURN void sb_thread_exit(void);
void sb_request_redraw(void);

extern uint32_t sb_warp_armed;

SB_INLINE void sb_warp_begin(void) {
  if (!sb_warp_armed) {
    sb_warp_begin_slow();
  }
}

SB_INLINE void sb_quick_yield(void) {
  sb_warp_armed = 0;
}

// block functions (code is somewhere else for them).
void sb_wait(double seconds, bool warp);
void sb_wait_begin(double seconds);
bool sb_wait_done(void);
void sb_stop_all(void);
void sb_stop_other_scripts(SbTarget *self);
void sb_create_clone(SbTarget *self, SbValue of);
void sb_create_clone_of_self(SbTarget *self);
void sb_delete_this_clone(SbTarget *self);
void sb_clear_counter(void);
void sb_incr_counter(void);
double sb_get_counter(void);

void sb_broadcast(SbValue message);
void sb_broadcast_and_wait(SbValue message, bool warp);
void sb_broadcast_id(int32_t id);
void sb_broadcast_id_and_wait(int32_t id, bool warp);
int32_t sb_backdrop_hat_id(int32_t costume);

void sb_set_xy(SbTarget *self, double x, double y);
void sb_move_steps(SbTarget *self, double steps);
void sb_set_direction(SbTarget *self, double direction);
void sb_turn(SbTarget *self, double degrees);
void sb_turn_left(SbTarget *self, double degrees);
void sb_set_x(SbTarget *self, double x);
void sb_set_y(SbTarget *self, double y);
void sb_change_x(SbTarget *self, double dx);
void sb_change_y(SbTarget *self, double dy);
double sb_get_direction(SbTarget *self);
void sb_goto(SbTarget *self, SbValue to);
void sb_point_towards(SbTarget *self, SbValue towards);
void sb_glide(SbTarget *self, double seconds, double x, double y, bool warp);
void sb_glide_to(SbTarget *self, double seconds, SbValue to, bool warp);
void sb_bounce_on_edge(SbTarget *self);
void sb_set_rotation_style(SbTarget *self, int style);
double sb_get_x(SbTarget *self);
double sb_get_y(SbTarget *self);

void sb_say(SbTarget *self, SbValue message, bool think);
void sb_say_for(SbTarget *self, SbValue message, double seconds, bool think, bool warp);
void sb_set_visible(SbTarget *self, bool visible);
void sb_set_costume(SbTarget *self, SbValue costume);
void sb_set_costume_index(SbTarget *self, double index);
void sb_next_costume(SbTarget *self);
void sb_set_backdrop(SbValue backdrop, bool wait, bool warp);
void sb_next_backdrop(void);
void sb_set_size(SbTarget *self, double size);
void sb_change_size(SbTarget *self, double change);
double sb_costume_number(SbTarget *self);
double sb_backdrop_number(void);
SbString *sb_backdrop_name(void);
void sb_set_effect(SbTarget *self, int effect, double value);
void sb_change_effect(SbTarget *self, int effect, double value);
void sb_clear_effects(SbTarget *self);
void sb_go_to_front(SbTarget *self);
void sb_go_to_back(SbTarget *self);
void sb_go_layers(SbTarget *self, double layers);
SbString *sb_costume_name(SbTarget *self);
double sb_get_size(SbTarget *self);

void sb_play_sound(SbTarget *self, SbValue sound, bool wait, bool warp);
void sb_stop_all_sounds(void);
void sb_set_sound_effect(SbTarget *self, int effect, double value, bool change, bool warp);
void sb_clear_sound_effects(SbTarget *self);
void sb_set_volume(SbTarget *self, double volume, bool warp);
void sb_change_volume(SbTarget *self, double change, bool warp);
double sb_get_volume(SbTarget *self);

enum {
  SB_OF_X,
  SB_OF_Y,
  SB_OF_DIRECTION,
  SB_OF_COSTUME_NUMBER,
  SB_OF_COSTUME_NAME,
  SB_OF_SIZE,
  SB_OF_VOLUME,
  SB_OF_BACKDROP_NUMBER,
  SB_OF_BACKDROP_NAME,
  SB_OF_VARIABLE
};

enum {
  SB_CURRENT_YEAR,
  SB_CURRENT_MONTH,
  SB_CURRENT_DATE,
  SB_CURRENT_DAY_OF_WEEK,
  SB_CURRENT_HOUR,
  SB_CURRENT_MINUTE,
  SB_CURRENT_SECOND
};

bool sb_touching(SbTarget *self, SbValue what);
bool sb_touching_color(SbTarget *self, SbValue color);
bool sb_color_touching_color(SbTarget *self, SbValue color, SbValue other);
double sb_distance_to(SbTarget *self, SbValue what);
void sb_ask(SbTarget *self, SbValue question, bool warp);
SbString *sb_answer(void);
bool sb_key_pressed(SbValue key);
bool sb_mouse_down(void);
double sb_mouse_x(void);
double sb_mouse_y(void);
void sb_set_drag_mode(SbTarget *self, bool draggable);
double sb_loudness(void);
bool sb_loud(void);
double sb_timer(void);
void sb_reset_timer(void);
SbValue sb_sensing_of(SbValue object, int property, SbString *name);
double sb_current(int what);
double sb_days_since_2000(void);
SbString *sb_username(void);

void sb_show_variable(SbTarget *self, int32_t sprite, int32_t index, bool is_list, bool visible);

void sb_pen_clear(void);
void sb_pen_stamp(SbTarget *self);
void sb_pen_down(SbTarget *self);
void sb_pen_up(SbTarget *self);
void sb_pen_set_color(SbTarget *self, SbValue color);
void sb_pen_set_param(SbTarget *self, SbValue param, double value, bool change);
void sb_pen_set_size(SbTarget *self, double size);
void sb_pen_change_size(SbTarget *self, double size);
void sb_pen_set_shade(SbTarget *self, double shade);
void sb_pen_change_shade(SbTarget *self, double shade);
void sb_pen_set_hue(SbTarget *self, double hue);
void sb_pen_change_hue(SbTarget *self, double hue);

void sb_music_play_drum(SbTarget *self, SbValue drum, double beats, bool warp);
void sb_music_rest(double beats, bool warp);
void sb_music_play_note(SbTarget *self, SbValue note, double beats, bool warp);
void sb_music_set_instrument(SbTarget *self, SbValue instrument);
void sb_music_set_tempo(double tempo);
double sb_music_tempo(void);
void sb_music_change_tempo(double change);
void sb_music_play_drum_midi(SbTarget *self, SbValue drum, double beats, bool warp);
void sb_music_set_instrument_midi(SbTarget *self, SbValue instrument);

void sb_gc_add_roots(const SbValue *values, size_t count);

int sb_main(int argc, char **argv);

#endif
