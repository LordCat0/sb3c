#include "render.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void *sb_aligned_alloc(size_t align, size_t size) {
#if defined(_WIN32)
  return _aligned_malloc(size, align);
#else
  void *out = NULL;
  if (posix_memalign(&out, align, size) != 0) {
    return NULL;
  }
  return out;
#endif
}

static void print_usage(const char *name) {
  printf("usage: %s [options]\n", name);
  printf("  --headless          run without opening a window\n");
  printf("  --exit-when-done    quit once every script has finished\n");
  printf("  --frames <n>        quit after n frames\n");
  printf("  --fast-forward      skip idle time instead of sleeping\n");
  printf("  --no-frame-limit    run frames back to back on the real clock\n");
  printf("  --print-say         print say and think bubbles to stdout\n");
  printf("  --turbo             start in turbo mode\n");
  printf("  --fps <n>           override the frame rate\n");
  printf("  --seed <n>          seed for pick random\n");
  printf("  --scale <n>         pixels per stage unit, 2 unless told otherwise\n");
  printf("  --screenshot <file> save a png of the stage when the program ends\n");
  printf("  --draw              draw every frame even when headless\n");
}

static struct {
  uint64_t max_frames;
  uint64_t seed;
  double framerate;
  const char *screenshot;
  bool draw_always;
  bool unlimited;
  double frame_gap;
  double next_frame;
} loop;

// false means the options only asked for help
static bool parse_options(int argc, char **argv) {
  loop.seed = (uint64_t)time(NULL) ^ ((uint64_t)clock() << 32);
  loop.framerate = sb_project.framerate;
  sb_rt.turbo = sb_project.turbo;

  for (int i = 1; i < argc; i++) {
    const char *arg = argv[i];
    if (strcmp(arg, "--headless") == 0) {
      sb_rt.headless = true;
    } else if (strcmp(arg, "--exit-when-done") == 0) {
      sb_rt.exit_when_done = true;
    } else if (strcmp(arg, "--fast-forward") == 0) {
      sb_rt.fast_forward = true;
    } else if (strcmp(arg, "--no-frame-limit") == 0) {
      loop.unlimited = true;
    } else if (strcmp(arg, "--print-say") == 0) {
      sb_rt.print_say = true;
      // whoever is listening wants each line right away
      setvbuf(stdout, NULL, _IOLBF, 0);
    } else if (strcmp(arg, "--turbo") == 0) {
      sb_rt.turbo = true;
    } else if (strcmp(arg, "--frames") == 0 && i + 1 < argc) {
      loop.max_frames = strtoull(argv[++i], NULL, 10);
    } else if (strcmp(arg, "--fps") == 0 && i + 1 < argc) {
      loop.framerate = strtod(argv[++i], NULL);
    } else if (strcmp(arg, "--seed") == 0 && i + 1 < argc) {
      loop.seed = strtoull(argv[++i], NULL, 10);
    } else if (strcmp(arg, "--scale") == 0 && i + 1 < argc) {
      sb_render.scale = (int32_t)strtol(argv[++i], NULL, 10);
    } else if (strcmp(arg, "--screenshot") == 0 && i + 1 < argc) {
      loop.screenshot = argv[++i];
    } else if (strcmp(arg, "--draw") == 0) {
      loop.draw_always = true;
    } else if (strcmp(arg, "--no-renderer") == 0) {
      sb_rt.no_renderer = true;
    } else if (strcmp(arg, "--help") == 0) {
      print_usage(argv[0]);
      return false;
    }
  }
  return true;
}

void sb_loop_begin(void) {
  double framerate = loop.framerate > 0 ? loop.framerate : 30;
  sb_rt.step_time = 1000.0 / framerate;
  loop.frame_gap = floor(sb_rt.step_time);
  if (loop.frame_gap < 1) {
    loop.frame_gap = sb_rt.step_time;
  }
  sb_rt.threads = calloc(1, sizeof(SbThreadList));
  sb_random_seed(loop.seed);
  sb_list_limit = sb_project.list_limit > 0 ? (size_t)sb_project.list_limit : (size_t)-1;
  sb_coro_main_init(&sb_rt.main_coro);
  sb_watchdog_start();
  sb_targets_init();
  sb_render_init();
  sb_audio_init();

  sb_green_flag();
  loop.next_frame = sb_clock_ms();
}

bool sb_loop_frame(void) {
  sb_runtime_step();
  sb_render_frame();
  if (loop.draw_always && sb_rt.headless) {
    // handy for timing the renderer on machines with no screen
    sb_render_draw();
  }
  if (sb_rt.exit_when_done && sb_rt.threads->len == 0) {
    return false;
  }
  if (loop.max_frames && sb_rt.frame >= loop.max_frames) {
    return false;
  }
  return !sb_rt.quit;
}

double sb_loop_rest(void) {
  loop.next_frame += loop.frame_gap;
  double now = sb_clock_ms();
  if (loop.unlimited) {
    loop.next_frame = now;
  } else if (loop.next_frame > now) {
    return loop.next_frame - now;
  } else if (now - loop.next_frame > loop.frame_gap) {
    // way behind, no point trying to catch up
    loop.next_frame = now;
  }
  return 0;
}

int sb_main(int argc, char **argv) {
  if (!parse_options(argc, argv)) {
    return 0;
  }
#if defined(__EMSCRIPTEN__)
  // the page takes it from here, it calls back once the assets are in
  sb_web_boot();
  return 0;
#else
  volatile char stack_marker = 0;
  sb_stack_bottom = (void *)&stack_marker;
  sb_loop_begin();
  while (sb_loop_frame()) {
    sb_sleep_ms(sb_loop_rest());
  }
  if (loop.screenshot && !sb_render_screenshot(loop.screenshot)) {
    fprintf(stderr, "could not write %s\n", loop.screenshot);
    return 1;
  }
  sb_window_close();
  return 0;
#endif
}
