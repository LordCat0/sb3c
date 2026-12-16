#if defined(__EMSCRIPTEN__)

#include "render.h"

#include <emscripten.h>
#include <emscripten/stack.h>
#include <stdlib.h>

EM_JS_DEPS(sb_web, "$UTF8ToString");

EM_JS(void, web_boot, (const uint8_t *assets), {
  sbHost.boot(assets >>> 0);
});

EM_JS(void, web_open, (int width, int height, const char *title), {
  sbHost.open(width, height, UTF8ToString(title));
});

EM_JS(void, web_present, (const uint32_t *pixels, int width, int height), {
  sbHost.present(HEAPU8.buffer, pixels >>> 0, width, height);
});

static uint32_t *canvas_pixels;
static size_t canvas_size;

void sb_web_boot(void) {
  web_boot(sb_project.asset_data);
}

bool sb_window_open(int width, int height, const char *title) {
  web_open(width, height, title);
  return true;
}

void sb_window_close(void) {
}

// there is nothing to poll
void sb_window_poll(void) {
}

void sb_window_present(const SbImage *image) {
  size_t count = (size_t)image->width * (size_t)image->height;
  if (count > canvas_size) {
    free(canvas_pixels);
    canvas_pixels = malloc(count * sizeof(uint32_t));
    canvas_size = count;
  }
  // red and blue are the other way around
  for (size_t i = 0; i < count; i++) {
    uint32_t pixel = image->pixels[i];
    canvas_pixels[i] = 0xFF000000u | (pixel & 0xFF00u) | ((pixel >> 16) & 0xFFu) | ((pixel & 0xFFu) << 16);
  }
  web_present(canvas_pixels, image->width, image->height);
}

EMSCRIPTEN_KEEPALIVE void sb_web_start(void) {
  sb_stack_bottom = (void *)emscripten_stack_get_base();
  sb_loop_begin();
}

EMSCRIPTEN_KEEPALIVE double sb_web_frame(void) {
  if (!sb_loop_frame()) {
    return -1;
  }
  double rest = sb_loop_rest();
  if (sb_rt.fast_forward) {
    sb_sleep_ms(rest);
    return 0;
  }
  return rest;
}

// x and y run from 0 to 1
EMSCRIPTEN_KEEPALIVE void sb_web_pointer(double x, double y, int change) {
  sb_input_pointer(
    x * (double)sb_project.stage_width,
    y * (double)sb_project.stage_height,
    change
);
}

EMSCRIPTEN_KEEPALIVE void sb_web_key(uint32_t key, bool down) {
  sb_input_key_event(key > 32 ? sb_key_upper(key) : key, down);
}

EMSCRIPTEN_KEEPALIVE void sb_web_text(uint32_t codepoint) {
  sb_input_text(codepoint);
}

EMSCRIPTEN_KEEPALIVE void sb_web_blur(void) {
  sb_input_release_all();
}

#endif
