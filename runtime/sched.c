#include "sb_internal.h"

#include <stdio.h>
#include <stdlib.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#endif

#define WARP_TIME_MS 500.0

SbRuntime sb_rt;
SbYieldFlags sb_yield_flags;
volatile uint8_t sb_stuck;
uint32_t sb_switch_count;
uint32_t sb_warp_armed;
static double counter;

void sb_clear_counter(void) {
  counter = 0;
}

void sb_incr_counter(void) {
  counter++;
}

double sb_get_counter(void) {
  return counter;
}

static SbThread *thread_free_list;

// threads that left the list but may still be mid step
static SbThreadList graveyard;

static double real_clock_ms(void) {
#if defined(_WIN32)
  static LARGE_INTEGER frequency;
  LARGE_INTEGER now;
  if (!frequency.QuadPart) {
    QueryPerformanceFrequency(&frequency);
  }
  QueryPerformanceCounter(&now);
  return (double)now.QuadPart * 1000.0 / (double)frequency.QuadPart;
#else
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
#endif
}

double sb_clock_ms(void) {
  return real_clock_ms() + sb_rt.clock_skew;
}

double sb_wall_clock_ms(void) {
#if defined(_WIN32)
  FILETIME ft;
  GetSystemTimeAsFileTime(&ft);
  uint64_t ticks = ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
  return (double)(ticks - 116444736000000000ull) / 10000.0 + sb_rt.clock_skew;
#else
  struct timespec ts;
  clock_gettime(CLOCK_REALTIME, &ts);
  return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6 + sb_rt.clock_skew;
#endif
}

void sb_sleep_ms(double ms) {
  if (ms <= 0) {
    return;
  }
  if (sb_rt.fast_forward) {
    sb_rt.clock_skew += ms;
    return;
  }
#if defined(_WIN32)
  Sleep((DWORD)(ms + 0.5));
#else
  struct timespec ts;
  ts.tv_sec = (time_t)(ms / 1000.0);
  ts.tv_nsec = (long)((ms - (double)ts.tv_sec * 1000.0) * 1e6);
  nanosleep(&ts, NULL);
#endif
}

static volatile int wd_active;
static volatile double wd_deadline;

static void watchdog_tick(void) {
  double now = sb_clock_ms();
  if (now >= wd_deadline) {
    sb_yield_flags.part.deadline = 1;
  }
  if (sb_warp_armed && now - sb_rt.warp_start > WARP_TIME_MS) {
    sb_stuck = 1;
  }
}

#if defined(SB_SOLO)
static bool hop_wanted;

#define HOP_TIME_MS 2.0

#define MAX_LAP_MASK 4095u

uint32_t sb_lap_mask = 63;
uint32_t sb_lap_start;
static uint32_t lap_mask = 63;
static double last_peek;
static double next_hop;

void sb_peek_clock(void) {
  double now = sb_clock_ms();
  double gap = now - last_peek;
  if (gap > 1.0) {
    lap_mask >>= 1;
  } else if (gap < 0.25 && lap_mask < MAX_LAP_MASK) {
    lap_mask = (lap_mask << 1) | 1u;
  }
  sb_lap_mask = lap_mask;
  last_peek = now;
  if (wd_active) {
    watchdog_tick();
    if (now >= next_hop) {
      next_hop = now + HOP_TIME_MS;
      hop_wanted = true;
      sb_yield_flags.part.sweep = 1;
      sb_stuck = 1;
    }
  }
}

void sb_watchdog_start(void) {
}

void sb_watchdog_step_begin(double deadline_ms) {
  wd_deadline = deadline_ms;
  wd_active = 1;
  last_peek = sb_clock_ms();
  next_hop = last_peek + HOP_TIME_MS;
  lap_mask = 63;
  sb_lap_mask = lap_mask;
}

void sb_watchdog_step_end(void) {
  wd_active = 0;
}

#elif defined(_WIN32)

static HANDLE wd_event;

static DWORD WINAPI watchdog_main(LPVOID arg) {
  (void)arg;
  for (;;) {
    WaitForSingleObject(wd_event, INFINITE);
    while (wd_active) {
      Sleep(1);
      watchdog_tick();
    }
  }
  return 0;
}

void sb_watchdog_start(void) {
  wd_event = CreateEventA(NULL, TRUE, FALSE, NULL);
  CreateThread(NULL, 0, watchdog_main, NULL, 0, NULL);
}

void sb_watchdog_step_begin(double deadline_ms) {
  wd_deadline = deadline_ms;
  wd_active = 1;
  SetEvent(wd_event);
}

void sb_watchdog_step_end(void) {
  wd_active = 0;
  ResetEvent(wd_event);
}

#else

static pthread_mutex_t wd_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t wd_cond = PTHREAD_COND_INITIALIZER;

static void *watchdog_main(void *arg) {
  (void)arg;
  for (;;) {
    pthread_mutex_lock(&wd_mutex);
    while (!wd_active) {
      pthread_cond_wait(&wd_cond, &wd_mutex);
    }
    pthread_mutex_unlock(&wd_mutex);
    while (wd_active) {
      struct timespec ts = {0, 1000000};
      nanosleep(&ts, NULL);
      watchdog_tick();
    }
  }
  return NULL;
}

void sb_watchdog_start(void) {
  pthread_t thread;
  pthread_create(&thread, NULL, watchdog_main, NULL);
  pthread_detach(thread);
}

void sb_watchdog_step_begin(double deadline_ms) {
  pthread_mutex_lock(&wd_mutex);
  wd_deadline = deadline_ms;
  wd_active = 1;
  pthread_cond_signal(&wd_cond);
  pthread_mutex_unlock(&wd_mutex);
}

void sb_watchdog_step_end(void) {
  wd_active = 0;
}

#endif

static void list_push(SbThreadList *list, SbThread *thread) {
  if (list->len == list->cap) {
    list->cap = list->cap ? list->cap * 2 : 16;
    list->items = realloc(list->items, list->cap * sizeof(SbThread *));
  }
  list->items[list->len++] = thread;
}

static SbThreadRef *script_slot(SbTarget *target, const SbScriptInfo *script) {
  SbThreadRef *slots = target->script_threads;
  return &slots[script - target->sprite->scripts];
}

static SbThread *thread_new(SbTarget *target, const SbScriptInfo *script) {
  SbThread *thread = thread_free_list;
  if (thread) {
    thread_free_list = thread->next_free;
  } else {
    thread = calloc(1, sizeof(SbThread));
  }
  thread->target = target;
  target->thread_refs++;
  thread->script = script;
  thread->serial = ++sb_rt.next_serial;
  thread->status = SB_STATUS_RUNNING;
  thread->killed = false;
  thread->listed = true;
  thread->has_coro = false;
  thread->idle = false;
  thread->wait_kind = SB_WAIT_NONE;
  thread->refs.len = 0;
  return thread;
}

static void thread_release(SbThread *thread) {
  if (thread->has_coro) {
    sb_coro_destroy(&thread->coro);
    thread->has_coro = false;
  }
  thread->target->thread_refs--;
  thread->serial = 0;
  thread->listed = false;
  thread->next_free = thread_free_list;
  thread_free_list = thread;
}

// the thread is out of the list for good, free it once nothing is running on it
static void thread_unlist(SbThread *thread) {
  thread->listed = false;
  if (!thread->target->disposed) {
    SbThreadRef *slot = script_slot(thread->target, thread->script);
    if (slot->thread == thread && slot->serial == thread->serial) {
      slot->thread = NULL;
    }
  }
  list_push(&graveyard, thread);
}

static void graveyard_flush(void) {
  for (size_t i = 0; i < graveyard.len; i++) {
    thread_release(graveyard.items[i]);
  }
  graveyard.len = 0;
  sb_targets_free_dead();
}

static SbThread *push_thread(SbTarget *target, const SbScriptInfo *script) {
  SbThread *thread = thread_new(target, script);
  list_push(sb_rt.threads, thread);
  SbThreadRef *slot = script_slot(target, script);
  slot->thread = thread;
  slot->serial = thread->serial;
  sb_yield_flags.part.multi = 1;
  return thread;
}

static void stop_thread(SbThread *thread) {
  thread->killed = true;
  thread->status = SB_STATUS_DONE;
}

bool sb_thread_ref_listed(SbThreadRef ref) {
  return ref.thread && ref.thread->serial == ref.serial && ref.thread->listed;
}

static bool thread_ref_active(SbThreadRef ref) {
  return sb_thread_ref_listed(ref) && ref.thread->status != SB_STATUS_DONE;
}

static void refs_push(SbThreadRefs *refs, SbThread *thread) {
  if (refs->len == refs->cap) {
    refs->cap = refs->cap ? refs->cap * 2 : 8;
    refs->items = realloc(refs->items, refs->cap * sizeof(SbThreadRef));
  }
  refs->items[refs->len].thread = thread;
  refs->items[refs->len].serial = thread->serial;
  refs->len++;
}

void sb_stop_for_target(SbTarget *target, SbThread *except) {
  sb_ask_cancel_target(target);
  SbThreadList *threads = sb_rt.threads;
  for (size_t i = 0; i < threads->len; i++) {
    SbThread *thread = threads->items[i];
    if (thread == except) {
      continue;
    }
    if (thread->target == target) {
      stop_thread(thread);
    }
  }
}

static bool hat_matches(const SbScriptInfo *script, int hat, int32_t match) {
  if (script->hat != hat) {
    return false;
  }
  switch (hat) {
  case SB_HAT_BROADCAST:
  case SB_HAT_KEY:
  case SB_HAT_BACKDROP:
    return script->match == match;
  default:
    return true;
  }
}

static bool edge_activated(SbTarget *target, const SbScriptInfo *script) {
  bool value = script->predicate(target);
  uint8_t *state = &target->edge_state[script - target->sprite->scripts];
  uint8_t old = *state;
  *state = value ? 2 : 1;
  if (old == 0) {
    return value;
  }
  return old == 1 && value;
}

static void start_hats_on(SbTarget *target, int hat, int32_t match, SbThreadRefs *out) {
  const SbSpriteInfo *sprite = target->sprite;
  for (int32_t j = 0; j < sprite->script_count; j++) {
    const SbScriptInfo *script = &sprite->scripts[j];
    if (!hat_matches(script, hat, match)) {
      continue;
    }
    SbThreadRef *slot = script_slot(target, script);
    SbThread *thread;
    if (script->restart) {
      if (sb_thread_ref_listed(*slot)) {
        // swap the old thread out in place so execution order holds still
        SbThread *old = slot->thread;
        SbThreadList *threads = sb_rt.threads;
        thread = thread_new(target, script);
        for (size_t i = 0; i < threads->len; i++) {
          if (threads->items[i] == old) {
            threads->items[i] = thread;
            break;
          }
        }
        thread_unlist(old);
        slot->thread = thread;
        slot->serial = thread->serial;
        sb_yield_flags.part.multi = 1;
        if (out) {
          refs_push(out, thread);
        }
        continue;
      }
    } else if (thread_ref_active(*slot)) {
      continue;
    }
    if (script->edge && !edge_activated(target, script)) {
      continue;
    }
    thread = push_thread(target, script);
    if (out) {
      refs_push(out, thread);
    }
  }
}

void sb_start_hats(int hat, int32_t match, SbTarget *only, SbThreadRefs *out) {
  if (out) {
    out->len = 0;
  }
  if (only) {
    start_hats_on(only, hat, match, out);
    return;
  }
  // walk a snapshot, starting hats can never reorder sprites but better safe
  SbTargetList *targets = &sb_rt.executable;
  for (size_t t = targets->len; t > 0; t--) {
    start_hats_on(targets->items[t - 1], hat, match, out);
  }
}

void sb_request_redraw(void) {
  sb_rt.redraw_requested = true;
  sb_rt.screen_dirty = true;
  if (!sb_rt.turbo) {
    sb_yield_flags.part.redraw = 1;
  }
}

void sb_yield(void) {
  SbThread *thread = sb_rt.active;
  if (!thread) {
    return;
  }
  sb_switch_count++;
  sb_coro_leave(&thread->coro, &sb_rt.main_coro);
}

void sb_yield_tick(void) {
  SbThread *thread = sb_rt.active;
  if (!thread) {
    return;
  }
  thread->status = SB_STATUS_YIELD_TICK;
  sb_switch_count++;
  sb_coro_leave(&thread->coro, &sb_rt.main_coro);
}

SB_NORETURN void sb_thread_exit(void) {
  SbThread *thread = sb_rt.active;
  thread->status = SB_STATUS_DONE;
  sb_switch_count++;
  sb_coro_leave(&thread->coro, &sb_rt.main_coro);
  __builtin_unreachable();
}

void sb_warp_begin_slow(void) {
  sb_rt.warp_start = sb_clock_ms();
  sb_warp_armed = 1;
}

#if defined(SB_SOLO)

// set while a script is stopped in the middle of its turn
static bool mid_turn;

static bool sweep_between_turns(void) {
  if (sb_gc_wanted) {
    sb_gc_collect();
  }
  hop_wanted = false;
  sb_yield_flags.part.sweep = 0;
  bool again = mid_turn;
  mid_turn = false;
  return again;
}

#endif

// a warp loop noticed the stuck flag, double check before giving up
void sb_warp_stuck(void) {
  sb_stuck = 0;
  if (!sb_rt.active) {
    return;
  }
#if defined(SB_SOLO)
  if (sb_gc_wanted || hop_wanted) {
    mid_turn = true;
    sb_coro_leave(&sb_rt.active->coro, &sb_rt.main_coro);
  }
#endif
  if (!sb_warp_armed) {
    sb_warp_begin_slow();
    return;
  }
  if (sb_clock_ms() - sb_rt.warp_start <= WARP_TIME_MS) {
    return;
  }
  sb_yield();
  sb_warp_begin_slow();
}

void sb_warp_wait(void) {
  if (!sb_rt.active) {
    return;
  }
  if (!sb_warp_armed) {
    sb_warp_begin_slow();
  }
  double left = WARP_TIME_MS - (sb_clock_ms() - sb_rt.warp_start);
  if (left > 0) {
    sb_sleep_ms(left < 1.0 ? left : 1.0);
    return;
  }
  sb_stuck = 0;
  sb_yield();
  sb_warp_begin_slow();
}

void sb_promise_wait(int kind, double until, int64_t handle, bool warp) {
  SbThread *thread = sb_rt.active;
  if (!thread) {
    return;
  }
  thread->status = SB_STATUS_PROMISE_WAIT;
  thread->wait_kind = (uint8_t)kind;
  thread->wait_until = until;
  thread->wait_handle = handle;
  sb_switch_count++;
  sb_coro_leave(&thread->coro, &sb_rt.main_coro);
  thread->wait_kind = SB_WAIT_NONE;
  if (warp) {
    sb_warp_begin_slow();
  }
}

static void resolve_promises(void) {
  SbThreadList *threads = sb_rt.threads;
  double now = sb_clock_ms();
  for (size_t i = 0; i < threads->len; i++) {
    SbThread *thread = threads->items[i];
    if (thread->status != SB_STATUS_PROMISE_WAIT) {
      continue;
    }
    bool ready = false;
    switch (thread->wait_kind) {
    case SB_WAIT_TIME:
      ready = now >= thread->wait_until;
      break;
    case SB_WAIT_SOUND:
      ready = !sb_audio_handle_playing(thread->wait_handle);
      break;
    case SB_WAIT_ASK:
      ready = sb_ask_answered(thread->wait_handle);
      break;
    default:
      ready = true;
      break;
    }
    if (ready) {
      thread->status = SB_STATUS_RUNNING;
    }
  }
}

void sb_wait(double seconds, bool warp) {
  SbThread *thread = sb_rt.active;
  if (!thread) {
    return;
  }
  double start = sb_rt.current_msecs;
  double duration = 1000.0 * seconds;
  if (!(duration > 0)) {
    duration = 0;
  }
  sb_request_redraw();
  if (warp) {
    while (sb_rt.current_msecs - start < duration) {
      sb_warp_wait();
    }
    return;
  }
  sb_yield();
  while (sb_rt.current_msecs - start < duration) {
    thread->idle = true;
    sb_yield();
  }
}

void sb_wait_threads(SbThreadRefs *refs, bool warp) {
  SbThread *self = sb_rt.active;
  if (!self) {
    return;
  }
  for (;;) {
    bool waiting = false;
    bool all_waiting = true;
    for (size_t i = 0; i < refs->len; i++) {
      SbThreadRef ref = refs->items[i];
      // finished threads still count probably
      if (sb_thread_ref_listed(ref)) {
        waiting = true;
        uint8_t status = ref.thread->status;
        if (status != SB_STATUS_PROMISE_WAIT && status != SB_STATUS_YIELD_TICK && status != SB_STATUS_DONE) {
          all_waiting = false;
        }
      }
    }
    if (!waiting) {
      return;
    }
    if (all_waiting) {
      sb_yield_tick();
      if (warp) {
        sb_warp_begin_slow();
      }
    } else if (warp) {
      sb_warp_wait();
    } else {
      sb_yield();
    }
  }
}

static int32_t broadcast_lookup(SbValue message) {
  SbString *name = sb_to_str(message);
  for (int32_t i = 0; i < sb_project.broadcast_count; i++) {
    if (sb_str_eq_ci(sb_project.broadcast_names[i], name)) {
      return sb_project.broadcast_ids[i];
    }
  }
  return -1;
}

void sb_broadcast_id(int32_t id) {
  sb_start_hats(SB_HAT_BROADCAST, id, NULL, NULL);
}

void sb_broadcast(SbValue message) {
  int32_t id = broadcast_lookup(message);
  if (id >= 0) {
    sb_broadcast_id(id);
  }
}

void sb_broadcast_id_and_wait(int32_t id, bool warp) {
  SbThread *self = sb_rt.active;
  if (!self) {
    sb_broadcast_id(id);
    return;
  }
  sb_start_hats(SB_HAT_BROADCAST, id, NULL, &self->refs);
  sb_wait_threads(&self->refs, warp);
}

void sb_broadcast_and_wait(SbValue message, bool warp) {
  int32_t id = broadcast_lookup(message);
  if (id >= 0) {
    sb_broadcast_id_and_wait(id, warp);
  }
}

void sb_runtime_stop_all(void) {
  sb_targets_on_stop_all();
  if (sb_rt.active) {
    stop_thread(sb_rt.active);
  }

  SbThreadList *old = sb_rt.threads;
  for (size_t i = 0; i < old->len; i++) {
    thread_unlist(old->items[i]);
  }
  sb_rt.threads = calloc(1, sizeof(SbThreadList));
  if (!sb_rt.stepping) {
    free(old->items);
    free(old);
    graveyard_flush();
  }
  sb_yield_flags.part.multi = 1;
}

void sb_stop_all(void) {
  sb_runtime_stop_all();
  if (sb_rt.active) {
    sb_thread_exit();
  }
}

void sb_stop_other_scripts(SbTarget *self) {
  sb_stop_for_target(self, sb_rt.active);
}

void sb_green_flag(void) {
  sb_runtime_stop_all();
  // scratch only checks the clock once a frame
  sb_rt.current_msecs = floor(sb_clock_ms() - sb_rt.step_time);
  sb_reset_timer();
  sb_targets_on_green_flag();
  sb_start_hats(SB_HAT_FLAG, 0, NULL, NULL);
}

static void sb_thread_main(void *arg) {
  SbThread *thread = arg;
  thread->script->fn(thread->target);
  sb_thread_exit();
}

static void step_thread(SbThread *thread) {
  if (!thread->has_coro) {
    sb_coro_create(&thread->coro, sb_thread_main, thread);
    thread->has_coro = true;
  }
  SbThreadList *threads = sb_rt.threads;
  sb_rt.active = thread;
  sb_warp_armed = 0;
  sb_stuck = 0;
  thread->idle = false;

  sb_yield_flags.part.multi = !(threads->len == 1 && threads->items[0] == thread);
#if defined(SB_SOLO)
  do {
    sb_rt.in_thread = true;
    sb_coro_enter(&sb_rt.main_coro, &thread->coro);
    sb_rt.in_thread = false;
  } while (sweep_between_turns());
#else
  sb_rt.in_thread = true;
  sb_coro_enter(&sb_rt.main_coro, &thread->coro);
  sb_rt.in_thread = false;
#endif
  sb_warp_armed = 0;
}

static void step_threads(void) {
  double work_time = 0.75 * sb_rt.step_time;
  double start = sb_clock_ms();
  sb_rt.current_msecs = floor(start);
  sb_yield_flags.part.deadline = 0;
  sb_watchdog_step_begin(start + work_time);
  sb_rt.stepping = true;
  graveyard_flush();

  bool any_active = true;
  bool ran_first_tick = false;
  while (sb_rt.threads->len > 0 && any_active && sb_clock_ms() - start < work_time &&
    (sb_rt.turbo || !sb_rt.redraw_requested)) {
    any_active = false;
    bool stopped_thread = false;
    bool all_idle = true;
    SbThreadList *threads = sb_rt.threads;
    for (size_t i = 0; i < threads->len; i++) {
      SbThread *thread = threads->items[i];
      sb_rt.active = thread;
      if (thread->status == SB_STATUS_DONE) {
        stopped_thread = true;
        continue;
      }
      if (thread->status == SB_STATUS_YIELD_TICK && !ran_first_tick) {
        thread->status = SB_STATUS_RUNNING;
      }
      if (thread->status == SB_STATUS_RUNNING || thread->status == SB_STATUS_YIELD) {
        step_thread(thread);
        if (!thread->idle) {
          all_idle = false;
        }
      }
      if (thread->status == SB_STATUS_RUNNING) {
        any_active = true;
      }
      if (thread->status == SB_STATUS_DONE) {
        stopped_thread = true;
      }
    }
    sb_rt.active = NULL;
    ran_first_tick = true;

    if (threads != sb_rt.threads) {
      // a stop all happened mid pass
      free(threads->items);
      free(threads);
    } else if (stopped_thread) {
      size_t kept = 0;
      for (size_t i = 0; i < threads->len; i++) {
        SbThread *thread = threads->items[i];
        if (thread->status != SB_STATUS_DONE) {
          threads->items[kept++] = thread;
        } else {
          thread_unlist(thread);
        }
      }
      threads->len = kept;
    }
    graveyard_flush();

    if (any_active && all_idle) {
      // everyone is only watching the clock, which will not move until next frame
      break;
    }
  }

  sb_rt.active = NULL;
  sb_rt.stepping = false;
  sb_watchdog_step_end();
}

void sb_runtime_step(void) {
#if defined(SB_SOLO)
  sweep_between_turns();
#endif
  resolve_promises();
  if (sb_project.has_edge_hats) {
    sb_start_hats(SB_HAT_TOUCHING, 0, NULL, NULL);
    sb_start_hats(SB_HAT_GREATER, 0, NULL, NULL);
  }
  sb_rt.redraw_requested = false;
  sb_yield_flags.part.redraw = 0;
  sb_monitors_update();
  step_threads();
  sb_rt.frame++;
}

__attribute__((noinline)) void sb_runtime_mark_roots(void) {
  volatile char marker = 0;
  void *here = (void *)&marker;
  SbThread *active = sb_rt.active;
  bool in_coro = sb_rt.in_thread && active && active->coro.stack_hi;

  if (in_coro) {
    sb_gc_mark_range(here, active->coro.stack_hi);
    sb_gc_mark_range(sb_rt.main_coro.sp, sb_stack_bottom);
  } else {
    sb_gc_mark_range(here, sb_stack_bottom);
  }

  SbThreadList *lists[2] = {sb_rt.threads, &graveyard};
  for (int l = 0; l < 2; l++) {
    for (size_t i = 0; i < lists[l]->len; i++) {
      SbThread *thread = lists[l]->items[i];
      if (!thread->has_coro || (in_coro && thread == active)) {
        continue;
      }
      sb_coro_mark(&thread->coro);
    }
  }

  for (size_t i = 0; i < sb_rt.targets.len; i++) {
    SbTarget *target = sb_rt.targets.items[i];
    const SbSpriteInfo *sprite = target->sprite;
    sb_gc_mark_range(target->vars, target->vars + sprite->var_count);
    for (int32_t j = 0; j < sprite->list_count; j++) {
      SbList *list = &target->lists[j];
      sb_gc_mark_range(list->items, list->items + list->len);
    }
  }
  sb_extra_mark_roots();
}
