#include "sb_internal.h"

#include <stdio.h>
#include <stdlib.h>

#if defined(__EMSCRIPTEN__)
#define SB_CORO_WEB 1
#include <emscripten/stack.h>
#elif defined(_WIN32)
#define SB_CORO_FIBER 1
#include <windows.h>
#elif defined(__aarch64__) || defined(__x86_64__)
#define SB_CORO_ASM 1
#include <sys/mman.h>
#include <unistd.h>
#else
#define SB_CORO_UCONTEXT 1
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#endif

#if defined(SB_CORO_WEB)
size_t sb_coro_stack_size = (size_t)256 << 10;
#elif UINTPTR_MAX > 0xFFFFFFFFu
size_t sb_coro_stack_size = (size_t)32 << 20;
#else
size_t sb_coro_stack_size = (size_t)1 << 20;
#endif

#if !defined(SB_CORO_FIBER) && !defined(SB_CORO_WEB)

static void **stack_pool;
static size_t stack_pool_count;
static size_t stack_pool_cap;

#include <signal.h>

static void **stack_list;
static size_t stack_list_count;
static size_t stack_list_cap;
static char crash_stack[65536];

static size_t page_size(void);

static void crash_report(int signal_number, siginfo_t *info, void *context) {
  (void)context;
  char *address = (char *)info->si_addr;
  size_t guard = page_size();
  for (size_t i = 0; i < stack_list_count; i++) {
    char *base = (char *)stack_list[i];
    if (address >= base && address < base + guard) {
      static const char message[] = "sb3c: a script called itself too many times and ran out of stack\n";
      ssize_t written = write(2, message, sizeof(message) - 1);
      (void)written;
      _exit(1);
    }
  }
  // not ours, let the system handle it the usual way
  signal(signal_number, SIG_DFL);
  raise(signal_number);
}

static void crash_watch(void) {
  stack_t alt;
  memset(&alt, 0, sizeof(alt));
  alt.ss_sp = crash_stack;
  alt.ss_size = sizeof(crash_stack);
  sigaltstack(&alt, NULL);
  struct sigaction action;
  memset(&action, 0, sizeof(action));
  action.sa_sigaction = crash_report;
  action.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER;
  sigemptyset(&action.sa_mask);
  sigaction(SIGSEGV, &action, NULL);
  sigaction(SIGBUS, &action, NULL);
}

static size_t page_size(void) {
  static size_t cached;
  if (!cached) {
    cached = (size_t)sysconf(_SC_PAGESIZE);
  }
  return cached;
}

static void *stack_alloc(void) {
  if (stack_pool_count) {
    return stack_pool[--stack_pool_count];
  }
  size_t guard = page_size();
  size_t total = sb_coro_stack_size + guard;
  int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#if defined(MAP_NORESERVE)
  flags |= MAP_NORESERVE;
#endif
#if defined(MAP_STACK)
  flags |= MAP_STACK;
#endif
  void *base = mmap(NULL, total, PROT_READ | PROT_WRITE, flags, -1, 0);
  if (base == MAP_FAILED) {
    fprintf(stderr, "sb3c: out of memory for script stacks\n");
    exit(1);
  }
  mprotect(base, guard, PROT_NONE);
#if defined(MADV_NOHUGEPAGE)
  madvise(base, total, MADV_NOHUGEPAGE);
#endif
  if (stack_list_count == stack_list_cap) {
    if (!stack_list_cap) {
      crash_watch();
    }
    stack_list_cap = stack_list_cap ? stack_list_cap * 2 : 64;
    stack_list = realloc(stack_list, stack_list_cap * sizeof(void *));
  }
  stack_list[stack_list_count++] = base;
  return base;
}

static void stack_free(void *base) {
  if (stack_pool_count == stack_pool_cap) {
    stack_pool_cap = stack_pool_cap ? stack_pool_cap * 2 : 32;
    stack_pool = realloc(stack_pool, stack_pool_cap * sizeof(void *));
  }
  stack_pool[stack_pool_count++] = base;
}

#endif

#if !defined(SB_CORO_WEB)

void sb_coro_mark(const SbCoro *coro) {
  if (coro->sp && coro->stack_hi) {
    sb_gc_mark_range(coro->sp, coro->stack_hi);
  }
}

void sb_coro_enter(SbCoro *main, SbCoro *coro) {
  sb_coro_switch(main, coro);
}

void sb_coro_leave(SbCoro *coro, SbCoro *main) {
  sb_coro_switch(coro, main);
}

#endif

#if defined(SB_CORO_WEB)

// these are not real imports, the asyncify pass swaps them for its own code
#define ASYNCIFY(name) __attribute__((import_module("asyncify"), import_name(#name)))
ASYNCIFY(start_unwind) void asyncify_start_unwind(void *bundle);
ASYNCIFY(stop_unwind) void asyncify_stop_unwind(void);
ASYNCIFY(start_rewind) void asyncify_start_rewind(void *bundle);
ASYNCIFY(stop_rewind) void asyncify_stop_rewind(void);

#define UNWIND_SIZE ((size_t)512 << 10)

typedef struct WebCoro {
  // asyncify expects these two up front, in this order
  char *cursor;
  char *limit;
  char *unwind;
  void (*entry)(void *);
  void *arg;
  bool parked;
  struct WebCoro *next_free;
} WebCoro;

static WebCoro *free_coros;

SB_INLINE void set_stack_pointer(void *to) {
  __asm__ volatile(
    ".globaltype __stack_pointer, i32\n"
    "local.get %0\n"
    "global.set __stack_pointer\n"
    : : "r"(to) : "memory");
}

void sb_coro_main_init(SbCoro *coro) {
  memset(coro, 0, sizeof(*coro));
}

void sb_coro_create(SbCoro *coro, void (*entry)(void *), void *arg) {
  WebCoro *web = free_coros;
  if (web) {
    free_coros = web->next_free;
  } else {
    web = sb_aligned_alloc(16, 32 + UNWIND_SIZE + sb_coro_stack_size);
    if (!web) {
      fprintf(stderr, "sb3c: out of memory for script stacks\n");
      abort();
    }
    web->unwind = (char *)web + 32;
    web->limit = web->unwind + UNWIND_SIZE;
  }
  web->cursor = web->unwind;
  web->entry = entry;
  web->arg = arg;
  web->parked = false;
  coro->handle = web;
  coro->stack_lo = web->limit;
  coro->stack_hi = web->limit + sb_coro_stack_size;
  coro->sp = coro->stack_hi;
}

void sb_coro_destroy(SbCoro *coro) {
  WebCoro *web = coro->handle;
  if (web) {
    web->next_free = free_coros;
    free_coros = web;
    coro->handle = NULL;
    coro->stack_lo = NULL;
  }
}

#define SB_PINNED __attribute__((noinline, used))

SB_PINNED void sb_coro_enter(SbCoro *main, SbCoro *coro) {
  (void)main;
  WebCoro *web = coro->handle;
  void *home = (void *)emscripten_stack_get_current();
  set_stack_pointer(coro->sp);
  if (web->parked) {
    asyncify_start_rewind(web);
  }
  web->entry(web->arg);
  asyncify_stop_unwind();
  set_stack_pointer(home);
}

SB_PINNED void sb_coro_leave(SbCoro *coro, SbCoro *main) {
  (void)main;
  WebCoro *web = coro->handle;
  if (web->parked) {
    asyncify_stop_rewind();
    web->parked = false;
    return;
  }
  web->parked = true;
  coro->sp = (void *)emscripten_stack_get_current();
  asyncify_start_unwind(web);
}

void sb_coro_mark(const SbCoro *coro) {
  const WebCoro *web = coro->handle;
  if (web) {
    sb_gc_mark_range(coro->sp, coro->stack_hi);
    sb_gc_mark_range(web->unwind, web->cursor);
  }
}

#elif defined(SB_CORO_ASM)

#define SB_STR2(x) #x
#define SB_STR1(x) SB_STR2(x)
#define SB_ASM_NAME(name) SB_STR1(__USER_LABEL_PREFIX__) #name

void sb_coro_switch_asm(void **from_sp, void **to_sp);
void sb_coro_boot_asm(void);

#if defined(__aarch64__)

__asm__(
  ".text\n"
  ".globl " SB_ASM_NAME(sb_coro_switch_asm) "\n"
  ".p2align 4\n"
  SB_ASM_NAME(sb_coro_switch_asm) ":\n"
  "  hint #34\n"
  "  sub sp, sp, #176\n"
  "  stp x19, x20, [sp, #0]\n"
  "  stp x21, x22, [sp, #16]\n"
  "  stp x23, x24, [sp, #32]\n"
  "  stp x25, x26, [sp, #48]\n"
  "  stp x27, x28, [sp, #64]\n"
  "  stp x29, x30, [sp, #80]\n"
  "  stp d8, d9, [sp, #96]\n"
  "  stp d10, d11, [sp, #112]\n"
  "  stp d12, d13, [sp, #128]\n"
  "  stp d14, d15, [sp, #144]\n"
  "  mov x9, sp\n"
  "  str x9, [x0]\n"
  "  ldr x9, [x1]\n"
  "  mov sp, x9\n"
  "  ldp x19, x20, [sp, #0]\n"
  "  ldp x21, x22, [sp, #16]\n"
  "  ldp x23, x24, [sp, #32]\n"
  "  ldp x25, x26, [sp, #48]\n"
  "  ldp x27, x28, [sp, #64]\n"
  "  ldp x29, x30, [sp, #80]\n"
  "  ldp d8, d9, [sp, #96]\n"
  "  ldp d10, d11, [sp, #112]\n"
  "  ldp d12, d13, [sp, #128]\n"
  "  ldp d14, d15, [sp, #144]\n"
  "  add sp, sp, #176\n"
  "  ret\n"
  ".globl " SB_ASM_NAME(sb_coro_boot_asm) "\n"
  ".p2align 4\n"
  SB_ASM_NAME(sb_coro_boot_asm) ":\n"
  "  hint #34\n"
  "  mov x0, x19\n"
  "  mov x29, #0\n"
  "  mov x30, #0\n"
  "  blr x20\n"
  "  brk #1\n"
);

static void coro_prepare(SbCoro *coro, void (*entry)(void *), void *arg) {
  uint64_t *sp = (uint64_t *)coro->stack_hi;
  sp -= 22;
  memset(sp, 0, 22 * sizeof(uint64_t));
  sp[0] = (uint64_t)(uintptr_t)arg;
  sp[1] = (uint64_t)(uintptr_t)entry;
  sp[11] = (uint64_t)(uintptr_t)sb_coro_boot_asm;
  coro->sp = sp;
}

#else

__asm__(
  ".text\n"
  ".globl " SB_ASM_NAME(sb_coro_switch_asm) "\n"
  ".p2align 4\n"
  SB_ASM_NAME(sb_coro_switch_asm) ":\n"
  "  endbr64\n"
  "  pushq %rbp\n"
  "  pushq %rbx\n"
  "  pushq %r12\n"
  "  pushq %r13\n"
  "  pushq %r14\n"
  "  pushq %r15\n"
  "  movq %rsp, (%rdi)\n"
  "  movq (%rsi), %rsp\n"
  "  popq %r15\n"
  "  popq %r14\n"
  "  popq %r13\n"
  "  popq %r12\n"
  "  popq %rbx\n"
  "  popq %rbp\n"
  "  ret\n"
  ".globl " SB_ASM_NAME(sb_coro_boot_asm) "\n"
  ".p2align 4\n"
  SB_ASM_NAME(sb_coro_boot_asm) ":\n"
  "  endbr64\n"
  "  movq %r12, %rdi\n"
  "  xorl %ebp, %ebp\n"
  "  callq *%r13\n"
  "  ud2\n"
);

static void coro_prepare(SbCoro *coro, void (*entry)(void *), void *arg) {
  uint64_t *sp = (uint64_t *)coro->stack_hi;
  sp -= 9;
  memset(sp, 0, 9 * sizeof(uint64_t));
  sp[2] = (uint64_t)(uintptr_t)entry;
  sp[3] = (uint64_t)(uintptr_t)arg;
  sp[6] = (uint64_t)(uintptr_t)sb_coro_boot_asm;
  coro->sp = sp;
}

#endif

void sb_coro_main_init(SbCoro *coro) {
  memset(coro, 0, sizeof(*coro));
}

void sb_coro_create(SbCoro *coro, void (*entry)(void *), void *arg) {
  void *base = stack_alloc();
  coro->stack_lo = base;
  coro->stack_hi = (char *)base + page_size() + sb_coro_stack_size;
  coro_prepare(coro, entry, arg);
}

void sb_coro_destroy(SbCoro *coro) {
  if (coro->stack_lo) {
    stack_free(coro->stack_lo);
    coro->stack_lo = NULL;
  }
}

void sb_coro_switch(SbCoro *from, SbCoro *to) {
  sb_coro_switch_asm(&from->sp, &to->sp);
}

#elif defined(SB_CORO_UCONTEXT)

typedef struct CoroContext {
  ucontext_t context;
  void (*entry)(void *);
  void *arg;
} CoroContext;

static void coro_trampoline(unsigned int lo, unsigned int hi) {
  CoroContext *ctx = (CoroContext *)(((uintptr_t)hi << 32) | (uintptr_t)lo);
  ctx->entry(ctx->arg);
  abort();
}

void sb_coro_main_init(SbCoro *coro) {
  memset(coro, 0, sizeof(*coro));
  coro->handle = calloc(1, sizeof(CoroContext));
}

void sb_coro_create(SbCoro *coro, void (*entry)(void *), void *arg) {
  void *base = stack_alloc();
  CoroContext *ctx = calloc(1, sizeof(CoroContext));
  coro->stack_lo = base;
  coro->stack_hi = (char *)base + page_size() + sb_coro_stack_size;
  coro->handle = ctx;
  coro->sp = coro->stack_hi;
  ctx->entry = entry;
  ctx->arg = arg;
  getcontext(&ctx->context);
  ctx->context.uc_stack.ss_sp = (char *)base + page_size();
  ctx->context.uc_stack.ss_size = sb_coro_stack_size;
  ctx->context.uc_link = NULL;
  uintptr_t bits = (uintptr_t)ctx;
  makecontext(&ctx->context, (void (*)(void))coro_trampoline, 2,
    (unsigned int)(bits & 0xFFFFFFFFu), (unsigned int)((uint64_t)bits >> 32));
}

void sb_coro_destroy(SbCoro *coro) {
  if (coro->stack_lo) {
    stack_free(coro->stack_lo);
    free(coro->handle);
    coro->stack_lo = NULL;
    coro->handle = NULL;
  }
}

void sb_coro_switch(SbCoro *from, SbCoro *to) {
  __builtin_unwind_init();
  volatile char marker = 0;
  from->sp = (void *)&marker;
  swapcontext(&((CoroContext *)from->handle)->context, &((CoroContext *)to->handle)->context);
}

#else

typedef struct FiberStart {
  void (*entry)(void *);
  void *arg;
  SbCoro *coro;
} FiberStart;

static VOID CALLBACK fiber_main(LPVOID param) {
  FiberStart start = *(FiberStart *)param;
  free(param);
  // remember where this stack begins for the collector
  ULONG_PTR low = 0;
  ULONG_PTR high = 0;
  GetCurrentThreadStackLimits(&low, &high);
  start.coro->stack_hi = (void *)high;
  start.entry(start.arg);
  abort();
}

void sb_coro_main_init(SbCoro *coro) {
  memset(coro, 0, sizeof(*coro));
  coro->handle = ConvertThreadToFiber(NULL);
}

void sb_coro_create(SbCoro *coro, void (*entry)(void *), void *arg) {
  FiberStart *start = malloc(sizeof(FiberStart));
  start->entry = entry;
  start->arg = arg;
  start->coro = coro;
  coro->handle = CreateFiberEx(16384, sb_coro_stack_size, 0, fiber_main, start);
  if (!coro->handle) {
    fprintf(stderr, "sb3c: out of memory for script stacks\n");
    exit(1);
  }
  coro->stack_lo = coro->handle;
  coro->stack_hi = NULL;
  coro->sp = NULL;
}

void sb_coro_destroy(SbCoro *coro) {
  if (coro->handle) {
    DeleteFiber(coro->handle);
    coro->handle = NULL;
    coro->stack_lo = NULL;
  }
}

void sb_coro_switch(SbCoro *from, SbCoro *to) {
  __builtin_unwind_init();
  volatile char marker = 0;
  from->sp = (void *)&marker;
  SwitchToFiber(to->handle);
}

#endif
