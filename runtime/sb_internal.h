#ifndef SB_INTERNAL_H
#define SB_INTERNAL_H

#include "sb.h"

void *sb_gc_alloc(size_t size);
void sb_gc_collect(void);
#if defined(SB_SOLO)
extern bool sb_gc_wanted;
#endif
void sb_gc_mark_range(const void *start, const void *end);
void sb_gc_mark_value(SbValue value);
void sb_runtime_mark_roots(void);
void *sb_aligned_alloc(size_t align, size_t size);
extern void *sb_stack_bottom;

size_t sb_format_number(double d, char *out);
void sb_random_seed(uint64_t seed);
double sb_random_dd(double from, double to);

typedef struct SbCoro {
  void *sp;
  void *stack_lo;
  void *stack_hi;
  void *handle;
} SbCoro;

extern size_t sb_coro_stack_size;

void sb_coro_main_init(SbCoro *coro);
void sb_coro_create(SbCoro *coro, void (*entry)(void *), void *arg);
void sb_coro_destroy(SbCoro *coro);
void sb_coro_switch(SbCoro *from, SbCoro *to);
void sb_coro_enter(SbCoro *main, SbCoro *coro);
void sb_coro_leave(SbCoro *coro, SbCoro *main);
void sb_coro_mark(const SbCoro *coro);

enum {
  SB_STATUS_RUNNING,
  SB_STATUS_PROMISE_WAIT,
  SB_STATUS_YIELD,
  SB_STATUS_YIELD_TICK,
  SB_STATUS_DONE
};

enum {
  SB_WAIT_NONE,
  SB_WAIT_TIME,
  SB_WAIT_SOUND,
  SB_WAIT_ASK
};

typedef struct SbThreadRef {
  struct SbThread *thread;
  uint64_t serial;
} SbThreadRef;

typedef struct SbThreadRefs {
  SbThreadRef *items;
  size_t len;
  size_t cap;
} SbThreadRefs;

typedef struct SbThread {
  SbCoro coro;
  SbTarget *target;
  const SbScriptInfo *script;
  uint64_t serial;
  uint8_t status;
  bool killed;
  bool listed;
  bool has_coro;
  bool idle;
  // what a sleeped thread is waiting for
  uint8_t wait_kind;
  double wait_until;
  int64_t wait_handle;
  // threads started by a broadcast we are waiting on
  SbThreadRefs refs;
  struct SbThread *next_free;
} SbThread;

typedef struct SbThreadList {
  SbThread **items;
  size_t len;
  size_t cap;
} SbThreadList;

typedef struct SbTargetList {
  SbTarget **items;
  size_t len;
  size_t cap;
} SbTargetList;

typedef struct SbRuntime {
  SbThreadList *threads;
  SbThread *active;
  SbCoro main_coro;
  uint64_t next_serial;

  SbTargetList targets;
  SbTargetList executable;
  SbTargetList draw_order;
  SbTargetList dead_targets;
  SbTarget **originals;
  uint32_t next_target_id;
  int32_t clone_count;

  double step_time;
  double current_msecs;
  double timer_start;
  double clock_skew;
  bool redraw_requested;
  bool turbo;
  bool headless;
  bool fast_forward;
  bool print_say;
  bool no_renderer;
  bool exit_when_done;
  bool quit;
  bool screen_dirty;
  bool stepping;
  bool in_thread;
  uint64_t frame;

  double warp_start;
  double step_start;
} SbRuntime;

extern SbRuntime sb_rt;

double sb_clock_ms(void);
double sb_wall_clock_ms(void);
void sb_sleep_ms(double ms);

void sb_runtime_init(void);
void sb_runtime_step(void);
void sb_green_flag(void);

void sb_start_hats(int hat, int32_t match, SbTarget *only, SbThreadRefs *out);
bool sb_thread_ref_listed(SbThreadRef ref);
void sb_wait_threads(SbThreadRefs *refs, bool warp);
void sb_stop_for_target(SbTarget *target, SbThread *except);
void sb_promise_wait(int kind, double until, int64_t handle, bool warp);
void sb_runtime_stop_all(void);
void sb_monitors_update(void);
void sb_extra_mark_roots(void);
void sb_warp_wait(void);
void sb_watchdog_start(void);
void sb_watchdog_step_begin(double deadline_ms);
void sb_watchdog_step_end(void);

void sb_targets_init(void);
SbTarget *sb_target_by_name(const SbString *name);
void sb_target_dispose(SbTarget *target);
void sb_target_list_push(SbTargetList *list, SbTarget *target);
void sb_target_list_remove(SbTargetList *list, SbTarget *target);
int64_t sb_target_list_index(const SbTargetList *list, const SbTarget *target);
void sb_targets_on_stop_all(void);
void sb_targets_on_green_flag(void);
void sb_targets_free_dead(void);
void sb_move_executable(SbTarget *target, double delta);
bool sb_str_is_blank(const SbString *s);
bool sb_value_is_edge(SbValue value);
bool sb_value_is_mouse(SbValue value);
uint32_t sb_key_upper(uint32_t c);
void sb_set_answer(SbString *text);
SbString *sb_bubble_text(SbValue message);

void sb_bubble_clear(SbTarget *target);
void sb_bubble_set(SbTarget *target, SbString *text, bool think);
void sb_bubble_refresh(SbTarget *target);
uint32_t sb_bubble_id(SbTarget *target);

enum {
  SB_KEY_ANY = 0,
  SB_KEY_SPACE = 1,
  SB_KEY_LEFT = 2,
  SB_KEY_UP = 3,
  SB_KEY_RIGHT = 4,
  SB_KEY_DOWN = 5,
  SB_KEY_ENTER = 6,
  SB_KEY_BACKSPACE = 8
};

#define SB_MAX_KEYS_DOWN 32

typedef struct SbInput {
  double mouse_x;
  double mouse_y;
  bool mouse_down;
  // mouse X and Y
  double client_x;
  double client_y;
  // special keys use the small codes above, everything else is its uppercase letter
  uint32_t keys_down[SB_MAX_KEYS_DOWN];
  int key_count;
} SbInput;

extern SbInput sb_input;

void sb_render_init(void);
void sb_render_frame(void);
void sb_render_target_created(SbTarget *target);
void sb_render_target_disposed(SbTarget *target);
void sb_render_skin_size(SbTarget *target, double *width, double *height);
void sb_render_fence(SbTarget *target, double *x, double *y);
void sb_render_keep_in_fence(SbTarget *target, double *x, double *y);
bool sb_render_bounds(SbTarget *target, double *left, double *right, double *top, double *bottom);
void sb_loop_begin(void);
bool sb_loop_frame(void);
double sb_loop_rest(void);
void sb_audio_volume_changed(SbTarget *target);
void sb_audio_init(void);
void sb_audio_stop_target(SbTarget *target);
bool sb_audio_handle_playing(int64_t handle);
void sb_ask_cancel_all(void);
void sb_ask_cancel_target(SbTarget *target);
bool sb_str_equals_ascii(const SbString *s, const char *text);
bool sb_ask_answered(int64_t handle);
uint32_t sb_key_from_value(SbValue key);
void sb_input_key(uint32_t key, bool down);
void sb_input_forget(SbTarget *target);
void sb_set_xy_forced(SbTarget *self, double x, double y);
void sb_pen_line(SbTarget *target, double x0, double y0, double x1, double y1);

#endif
