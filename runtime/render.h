#ifndef SB_RENDER_H
#define SB_RENDER_H

#include "sb_internal.h"

// premultiplied pixels, packed as 0xAARRGGBB
typedef struct SbImage {
  int32_t width;
  int32_t height;
  uint32_t *pixels;
} SbImage;

#define SB_MAX_MIPS 12

// a decoded costume image (and its smaller copies)
typedef struct SbSkin {
  SbImage levels[SB_MAX_MIPS];
  int level_count;
  bool loaded;
  bool opaque;
  // outline points in stage units
  float *hull;
  int hull_count;
  bool hull_ready;
} SbSkin;

// stage coordinates, top is the bigger number
typedef struct SbRect {
  double left;
  double right;
  double top;
  double bottom;
} SbRect;

#define SB_FX_SHAPE_MASK ((1u << SB_FX_FISHEYE) | (1u << SB_FX_WHIRL) | (1u << SB_FX_PIXELATE) | (1u << SB_FX_MOSAIC))
#define SB_FX_COLOR_MASK ((1u << SB_FX_COLOR) | (1u << SB_FX_BRIGHTNESS))

typedef struct SbQuad {
  const SbImage *image;
  SbSkin *skin;
  double skin_width;
  double skin_height;
  // quad space to stage space
  double m00;
  double m01;
  double m10;
  double m11;
  double tx;
  double ty;
  // stage space to texture space
  double ux;
  double uy;
  double u0;
  double vx;
  double vy;
  double v0;
  SbRect aabb;
  uint32_t effects;
  double fx_color;
  double fx_fisheye;
  double fx_whirl;
  double fx_pixelate;
  double fx_mosaic;
  double fx_brightness;
  double fx_ghost;
  // size in percent
  double scale_x;
  double scale_y;
  // the direction after the rotation style
  double direction;
  bool touch_nearest;
  bool is_bitmap;
} SbQuad;

typedef struct SbSurface {
  SbImage image;
  // pixels per stage unit
  double scale;
} SbSurface;

// renderer info for a sprite or clone
typedef struct SbDrawable {
  bool hull_valid;
  int32_t hull_costume;
  bool hull_visible;
  double hull_fx[4];
  float *hull;
  int hull_count;
  bool hull_owned;
} SbDrawable;

typedef struct SbRenderState {
  SbSurface screen;
  SbSurface pen;
  bool pen_used;
  uint64_t pen_version;

  int32_t pen_row_first;
  int32_t pen_row_last;
  int32_t scale;
  SbSkin *skins;
  uint64_t last_hash;
  bool has_frame;
  uint64_t overlay_version;
} SbRenderState;

extern SbRenderState sb_render;

SbSkin *sb_skin_for_costume(const SbCostumeInfo *costume);
const SbImage *sb_skin_level(SbSkin *skin, int level);
void sb_skin_hull(SbSkin *skin, const SbCostumeInfo *costume);
bool sb_image_touching_nearest(const SbImage *image, double u, double v);
bool sb_image_touching_linear(const SbImage *image, double u, double v);
bool sb_write_png(const char *path, const SbImage *image);

bool sb_quad_for_target(SbTarget *target, SbQuad *quad);
void sb_quad_for_pen(SbQuad *quad);
void sb_quad_effect_point(const SbQuad *quad, double *u, double *v);
void sb_quad_local(const SbQuad *quad, double x, double y, double *u, double *v);
bool sb_quad_touching(const SbQuad *quad, double x, double y);
uint32_t sb_quad_sample(const SbQuad *quad, double x, double y, bool with_ghost);
void sb_draw_quad(SbSurface *surface, const SbQuad *quad, const SbRect *clip);
bool sb_fast_bounds(SbTarget *target, const SbQuad *quad, SbRect *out);
bool sb_tight_bounds(SbTarget *target, SbRect *out, double slice);

void sb_render_draw(void);
bool sb_render_screenshot(const char *path);
void sb_render_pen_surface(void);
void sb_pen_flush(void);

typedef void (*SbBandFn)(void *context, int band, int bands);
int sb_pool_size(void);
void sb_pool_run(SbBandFn fn, void *context);
SbTarget *sb_render_pick(double client_x, double client_y);
bool sb_touching_bounds(SbTarget *target, const SbQuad *quad, SbRect *out);
void sb_color_from_value(SbValue value, int *rgb, int *alpha);

static inline uint32_t sb_px_scale(uint32_t color, uint32_t amount) {
  // amount goes from 0 to 256
  uint32_t rb = ((color & 0x00FF00FFu) * amount) >> 8;
  uint32_t ag = ((color >> 8) & 0x00FF00FFu) * amount;
  return (rb & 0x00FF00FFu) | (ag & 0xFF00FF00u);
}

static inline uint32_t sb_px_over(uint32_t dst, uint32_t src) {
  uint32_t alpha = src >> 24;
  if (alpha == 255) {
    return src;
  }
  if (alpha == 0 && src == 0) {
    return dst;
  }
  uint32_t keep = 255 - alpha;
  keep += keep >> 7;
  return src + sb_px_scale(dst, keep);
}

static inline uint32_t sb_px_lerp(uint32_t a, uint32_t b, uint32_t t) {
  // t goes from 0 to 256
  uint32_t rb = (((a & 0x00FF00FFu) * (256 - t)) + ((b & 0x00FF00FFu) * t)) >> 8;
  uint32_t ag = (((a >> 8) & 0x00FF00FFu) * (256 - t)) + (((b >> 8) & 0x00FF00FFu) * t);
  return (rb & 0x00FF00FFu) | (ag & 0xFF00FF00u);
}

void sb_text_init(void);
double sb_text_width(const uint16_t *chars, size_t len, double size);
void sb_text_draw(SbImage *dst, double x, double baseline, const uint16_t *chars, size_t len, double size, uint32_t color);
void sb_fill_round_rect(SbImage *dst, double x, double y, double width, double height, double radius, uint32_t color);
void sb_overlay_draw(SbSurface *surface);
uint64_t sb_overlay_hash(void);
void sb_bubbles_draw(SbSurface *surface);
bool sb_overlay_mouse(double x, double y, int button_change);
bool sb_overlay_key(uint32_t key, uint32_t codepoint);

bool sb_window_open(int width, int height, const char *title);
void sb_window_present(const SbImage *image);
void sb_window_poll(void);
void sb_window_close(void);
#if defined(__EMSCRIPTEN__)
void sb_web_boot(void);
#endif

void sb_input_text(uint32_t codepoint);
void sb_input_pointer(double x, double y, int button_change);
void sb_input_key_event(uint32_t key, bool down);
void sb_input_release_all(void);

#endif
