#include "render.h"

#include <stdio.h>
#include <stdlib.h>

SbRenderState sb_render;

#define SB_PI 3.141592653589793
#define SB_FENCE_WIDTH 15.0

static void rgb_to_hsv(double r, double g, double b, double *hsv) {
  double k = 0.0;
  r /= 255.0;
  g /= 255.0;
  b /= 255.0;
  if (g < b) {
    double swap = g;
    g = b;
    b = swap;
    k = -1.0;
  }
  if (r < g) {
    double swap = r;
    r = g;
    g = swap;
    k = (-2.0 / 6.0) - k;
  }
  double chroma = r - (g < b ? g : b);
  hsv[0] = fabs(k + ((g - b) / ((6.0 * chroma) + 2.220446049250313e-16)));
  hsv[1] = chroma / (r + 2.220446049250313e-16);
  hsv[2] = r;
}

static void hsv_to_rgb(const double *hsv, double *rgb) {
  double h = hsv[0];
  double s = hsv[1];
  double v = hsv[2];
  if (s == 0) {
    rgb[0] = (v * 255.0) + 0.5;
    rgb[1] = rgb[0];
    rgb[2] = rgb[0];
    return;
  }
  h = fmod(h, 1.0);
  int i = (int)(h * 6.0);
  double f = (h * 6.0) - i;
  double p = v * (1.0 - s);
  double q = v * (1.0 - (s * f));
  double t = v * (1.0 - (s * (1.0 - f)));
  double r = 0;
  double g = 0;
  double b = 0;
  switch (i) {
    case 0:
      r = v;
      g = t;
      b = p;
      break;
    case 1:
      r = q;
      g = v;
      b = p;
      break;
    case 2:
      r = p;
      g = v;
      b = t;
      break;
    case 3:
      r = p;
      g = q;
      b = v;
      break;
    case 4:
      r = t;
      g = p;
      b = v;
      break;
    default:
      r = v;
      g = p;
      b = q;
      break;
  }
  rgb[0] = (r * 255.0) + 0.5;
  rgb[1] = (g * 255.0) + 0.5;
  rgb[2] = (b * 255.0) + 0.5;
}

static inline double clamp_byte(double value) {
  return value < 0 ? 0 : (value > 255 ? 255 : value);
}

static uint32_t effect_color(const SbQuad *quad, uint32_t pixel, bool with_ghost) {
  uint32_t alpha = pixel >> 24;
  if (alpha == 0) {
    return pixel;
  }
  double a = (double)alpha;
  double r = (double)((pixel >> 16) & 0xFF);
  double g = (double)((pixel >> 8) & 0xFF);
  double b = (double)(pixel & 0xFF);
  if (quad->effects & SB_FX_COLOR_MASK) {
    double unit = a / 255.0;
    r = floor(clamp_byte(r / unit) + 0.5);
    g = floor(clamp_byte(g / unit) + 0.5);
    b = floor(clamp_byte(b / unit) + 0.5);
    if (quad->effects & (1u << SB_FX_COLOR)) {
      double hsv[3];
      double rgb[3];
      rgb_to_hsv(r, g, b, hsv);
      if (hsv[2] < 0.055) {
        hsv[0] = 0;
        hsv[1] = 1;
        hsv[2] = 0.055;
      } else if (hsv[1] < 0.09) {
        hsv[0] = 0;
        hsv[1] = 0.09;
      }
      hsv[0] = quad->fx_color + hsv[0] + 1.0;
      hsv_to_rgb(hsv, rgb);
      r = floor(clamp_byte(rgb[0]));
      g = floor(clamp_byte(rgb[1]));
      b = floor(clamp_byte(rgb[2]));
    }
    if (quad->effects & (1u << SB_FX_BRIGHTNESS)) {
      double brightness = quad->fx_brightness * 255.0;
      r = clamp_byte(r + brightness);
      g = clamp_byte(g + brightness);
      b = clamp_byte(b + brightness);
    }
    r *= unit;
    g *= unit;
    b *= unit;
  }
  if (with_ghost && (quad->effects & (1u << SB_FX_GHOST))) {
    r *= quad->fx_ghost;
    g *= quad->fx_ghost;
    b *= quad->fx_ghost;
    a *= quad->fx_ghost;
  }
  uint32_t out_a = (uint32_t)(a + 0.5);
  uint32_t out_r = (uint32_t)(r + 0.5);
  uint32_t out_g = (uint32_t)(g + 0.5);
  uint32_t out_b = (uint32_t)(b + 0.5);
  return (out_a << 24) | (out_r << 16) | (out_g << 8) | out_b;
}

static void quad_turn(double direction, double *c_out, double *s_out) {
  double rotation = ((270.0 - direction) * SB_PI) / 180.0;
  double c = cos(rotation);
  double s = sin(rotation);
  if (fabs(c) < 1e-12) {
    c = 0;
    s = s < 0 ? -1 : 1;
  } else if (fabs(s) < 1e-12) {
    s = 0;
    c = c < 0 ? -1 : 1;
  }
  *c_out = c;
  *s_out = s;
}

static void quad_finish(SbQuad *quad, double direction, double c, double s, double scale_x, double scale_y, double center_x, double center_y, double x, double y) {
  double size_x = (quad->skin_width * scale_x) / 100.0;
  double size_y = (quad->skin_height * scale_y) / 100.0;
  double adjusted_x = ((center_x - (quad->skin_width / 2.0)) * scale_x) / 100.0;
  double adjusted_y = (((center_y - (quad->skin_height / 2.0)) * scale_y) / 100.0) * -1.0;

  quad->scale_x = scale_x;
  quad->scale_y = scale_y;
  quad->direction = direction;
  quad->m00 = size_x * c;
  quad->m01 = size_x * s;
  quad->m10 = size_y * -s;
  quad->m11 = size_y * c;
  quad->tx = (c * adjusted_x) + (-s * adjusted_y) + x;
  quad->ty = (s * adjusted_x) + (c * adjusted_y) + y;

  double half_x = fabs(0.5 * quad->m00) + fabs(0.5 * quad->m10);
  double half_y = fabs(0.5 * quad->m01) + fabs(0.5 * quad->m11);
  quad->aabb.left = quad->tx - half_x;
  quad->aabb.right = quad->tx + half_x;
  quad->aabb.top = quad->ty + half_y;
  quad->aabb.bottom = quad->ty - half_y;

  // flipped on purpose, the picture's left edge sits at the far end of the quad
  if (size_x != 0 && size_y != 0) {
    quad->ux = -c / size_x;
    quad->uy = -s / size_x;
    quad->u0 = 0.5 - ((quad->ux * quad->tx) + (quad->uy * quad->ty));
    quad->vx = -s / size_y;
    quad->vy = c / size_y;
    quad->v0 = 0.5 - ((quad->vx * quad->tx) + (quad->vy * quad->ty));
  } else {
    quad->image = NULL;
  }
}

static bool quad_for_target_at(SbTarget *target, SbQuad *quad, double x, double y) {
  const SbCostumeInfo *costume = &target->sprite->costumes[target->current_costume];
  SbSkin *skin = sb_skin_for_costume(costume);
  memset(quad, 0, sizeof(*quad));
  quad->skin = skin;
  quad->image = skin ? &skin->levels[0] : NULL;
  quad->skin_width = skin ? costume->width : 0;
  quad->skin_height = skin ? costume->height : 0;
  quad->is_bitmap = costume->kind == SB_ASSET_BITMAP;

  double direction = 90;
  double scale_x = 100;
  double scale_y = 100;
  if (target->is_stage) {
    x = 0;
    y = 0;
  } else {
    direction = target->direction;
    scale_x = target->size;
    scale_y = target->size;
    if (target->rotation_style == SB_ROT_DONT_ROTATE) {
      direction = 90;
    } else if (target->rotation_style == SB_ROT_LEFT_RIGHT) {
      direction = 90;
      if (target->direction < 0) {
        scale_x = -scale_x;
      }
    }
  }

  quad->effects = target->effect_mask;
  if (quad->effects) {
    const double *fx = target->effects;
    quad->fx_color = fmod(fx[SB_FX_COLOR] / 200.0, 1.0);
    quad->fx_fisheye = fmax(0, (fx[SB_FX_FISHEYE] + 100.0) / 100.0);
    quad->fx_whirl = (-fx[SB_FX_WHIRL] * SB_PI) / 180.0;
    quad->fx_pixelate = fabs(fx[SB_FX_PIXELATE]) / 10.0;
    quad->fx_mosaic = fmax(1, fmin(sb_round((fabs(fx[SB_FX_MOSAIC]) + 10.0) / 10.0), 512));
    quad->fx_brightness = fmax(-100, fmin(fx[SB_FX_BRIGHTNESS], 100)) / 100.0;
    quad->fx_ghost = 1.0 - (fmax(0, fmin(fx[SB_FX_GHOST], 100)) / 100.0);
  }
  if (target->turn_direction != direction) {
    quad_turn(direction, &target->turn_cos, &target->turn_sin);
    target->turn_direction = direction;
  }
  quad_finish(quad, direction, target->turn_cos, target->turn_sin, scale_x, scale_y, costume->center_x, costume->center_y, x, y);

  bool straight = direction == 90.0 || fmod(direction, 90.0) == 0;
  bool full_size = fabs(scale_x) > 99 && fabs(scale_x) < 101 && fabs(scale_y) > 99 && fabs(scale_y) < 101;
  quad->touch_nearest = !(quad->effects & SB_FX_SHAPE_MASK) && straight && full_size;
  return quad->image != NULL;
}

bool sb_quad_for_target(SbTarget *target, SbQuad *quad) {
  return quad_for_target_at(target, quad, sb_round(target->x), sb_round(target->y));
}

void sb_quad_for_pen(SbQuad *quad) {
  sb_pen_flush();
  memset(quad, 0, sizeof(*quad));
  quad->image = sb_render.pen_used ? &sb_render.pen.image : NULL;
  quad->skin_width = (double)sb_project.stage_width;
  quad->skin_height = (double)sb_project.stage_height;
  double c;
  double s;
  quad_turn(90, &c, &s);
  quad_finish(quad, 90, c, s, 100, 100, quad->skin_width / 2.0, quad->skin_height / 2.0, 0, 0);
  quad->touch_nearest = true;
}

// mosaic, pixelate, whirl and fisheye all bend where a point lands in the picture
void sb_quad_effect_point(const SbQuad *quad, double *u, double *v) {
  uint32_t effects = quad->effects;
  double x = *u;
  double y = *v;
  if (effects & (1u << SB_FX_MOSAIC)) {
    x = fmod(quad->fx_mosaic * x, 1.0);
    y = fmod(quad->fx_mosaic * y, 1.0);
  }
  if (effects & (1u << SB_FX_PIXELATE)) {
    double texel_x = quad->skin_width / quad->fx_pixelate;
    double texel_y = quad->skin_height / quad->fx_pixelate;
    x = (floor(x * texel_x) + 0.5) / texel_x;
    y = (floor(y * texel_y) + 0.5) / texel_y;
  }
  if (effects & (1u << SB_FX_WHIRL)) {
    double offset_x = x - 0.5;
    double offset_y = y - 0.5;
    double magnitude = sqrt((offset_x * offset_x) + (offset_y * offset_y));
    double factor = fmax(1.0 - (magnitude / 0.5), 0.0);
    double actual = quad->fx_whirl * factor * factor;
    double sin_whirl = sin(actual);
    double cos_whirl = cos(actual);
    x = (cos_whirl * offset_x) + (sin_whirl * offset_y) + 0.5;
    y = (-sin_whirl * offset_x) + (cos_whirl * offset_y) + 0.5;
  }
  if (effects & (1u << SB_FX_FISHEYE)) {
    double vec_x = (x - 0.5) / 0.5;
    double vec_y = (y - 0.5) / 0.5;
    double length = sqrt((vec_x * vec_x) + (vec_y * vec_y));
    double r = pow(fmin(length, 1), quad->fx_fisheye) * fmax(1, length);
    double unit_x = vec_x / length;
    double unit_y = vec_y / length;
    x = 0.5 + (r * unit_x * 0.5);
    y = 0.5 + (r * unit_y * 0.5);
  }
  *u = x;
  *v = y;
}

void sb_quad_local(const SbQuad *quad, double x, double y, double *u, double *v) {
  double local_u = (quad->ux * x) + (quad->uy * y) + quad->u0;
  double local_v = (quad->vx * x) + (quad->vy * y) + quad->v0;
  // tiny rounding errors near the edge would poke holes in things
  if (fabs(local_u) < 1e-6) {
    local_u = 0;
  }
  if (fabs(local_v) < 1e-6) {
    local_v = 0;
  }
  if (quad->effects != 0 && local_u >= 0 && local_u < 1 && local_v >= 0 && local_v < 1) {
    sb_quad_effect_point(quad, &local_u, &local_v);
  }
  *u = local_u;
  *v = local_v;
}

bool sb_quad_touching(const SbQuad *quad, double x, double y) {
  if (!quad->image) {
    return false;
  }
  double u;
  double v;
  sb_quad_local(quad, x, y, &u, &v);
  if (quad->touch_nearest) {
    return sb_image_touching_nearest(quad->image, u, v);
  }
  return sb_image_touching_linear(quad->image, u, v);
}

uint32_t sb_quad_sample(const SbQuad *quad, double x, double y, bool with_ghost) {
  if (!quad->image) {
    return 0;
  }
  double u;
  double v;
  sb_quad_local(quad, x, y, &u, &v);
  if (u < 0 || v < 0 || u > 1 || v > 1 || u != u || v != v) {
    return 0;
  }
  const SbImage *image = quad->image;
  int64_t px = (int64_t)floor(u * (double)(image->width - 1));
  int64_t py = (int64_t)floor(v * (double)(image->height - 1));
  px = px < 0 ? 0 : (px > image->width - 1 ? image->width - 1 : px);
  py = py < 0 ? 0 : (py > image->height - 1 ? image->height - 1 : py);
  uint32_t pixel = image->pixels[((size_t)py * (size_t)image->width) + (size_t)px];
  if (quad->effects == 0) {
    return pixel;
  }
  return effect_color(quad, pixel, with_ghost);
}

SB_INLINE uint32_t texel(const SbImage *image, int64_t x, int64_t y) {
  x = x < 0 ? 0 : (x >= image->width ? image->width - 1 : x);
  y = y < 0 ? 0 : (y >= image->height ? image->height - 1 : y);
  return image->pixels[((size_t)y * (size_t)image->width) + (size_t)x];
}

// all four channels of a pixel side by side with room to multiply, so one multiply does the work of four
SB_INLINE uint64_t px_spread(uint32_t pixel) {
  return (((uint64_t)pixel & 0xFF00FF00u) << 24) | ((uint64_t)pixel & 0x00FF00FFu);
}

SB_INLINE uint32_t px_squash(uint64_t wide) {
  wide = (wide >> 8) & 0x00FF00FF00FF00FFull;
  return (uint32_t)(wide >> 24) | (uint32_t)wide;
}

SB_INLINE uint32_t blend_four(uint32_t p00, uint32_t p01, uint32_t p10, uint32_t p11, uint32_t wx, uint32_t wy) {
  uint32_t w11 = (wx * wy) >> 8;
  uint32_t w01 = wx - w11;
  uint32_t w10 = wy - w11;
  uint32_t w00 = 256 - w01 - w10 - w11;
  return px_squash((px_spread(p00) * w00) + (px_spread(p01) * w01) + (px_spread(p10) * w10) + (px_spread(p11) * w11));
}

SB_INLINE uint32_t sample_linear_fixed(const SbImage *image, int64_t fx, int64_t fy) {
  int64_t x = fx >> 16;
  int64_t y = fy >> 16;
  uint32_t wx = (uint32_t)((fx >> 8) & 0xFF);
  uint32_t wy = (uint32_t)((fy >> 8) & 0xFF);
  if (SB_LIKELY(x >= 0 && y >= 0 && x + 1 < image->width && y + 1 < image->height)) {
    const uint32_t *row = image->pixels + ((size_t)y * (size_t)image->width) + (size_t)x;
    uint32_t p00 = row[0];
    uint32_t p01 = row[1];
    uint32_t p10 = row[image->width];
    uint32_t p11 = row[image->width + 1];
    // flat patches of color and empty space need no blending at all
    if (p00 == p01 && p10 == p11 && p00 == p10) {
      return p00;
    }
    return blend_four(p00, p01, p10, p11, wx, wy);
  }
  return blend_four(texel(image, x, y), texel(image, x + 1, y), texel(image, x, y + 1), texel(image, x + 1, y + 1), wx, wy);
}

// narrows a run of pixels down to the part where start + step * i stays inside [0, 1)
static void clip_span(double start, double step, int64_t *first, int64_t *last) {
  if (step == 0) {
    if (start < 0 || start >= 1) {
      *last = *first - 1;
    }
    return;
  }
  double enter = (0.0 - start) / step;
  double leave = (1.0 - start) / step;
  if (enter > leave) {
    double swap = enter;
    enter = leave;
    leave = swap;
  }
  int64_t lo = (int64_t)ceil(enter - 1e-9);
  int64_t hi = (int64_t)floor(leave + 1e-9);
  if (lo > *first) {
    *first = lo;
  }
  if (hi < *last) {
    *last = hi;
  }
}

// how many times the picture can be halved before it gets blurry at this size
static int quad_level(const SbQuad *quad, double scale) {
  const SbImage *image = quad->image;
  double across = hypot((quad->ux / scale) * image->width, (quad->vx / scale) * image->height);
  double down = hypot((quad->uy / scale) * image->width, (quad->vy / scale) * image->height);
  double density = across > down ? across : down;
  int level = 0;
  while (density >= 2.0 && level + 1 < SB_MAX_MIPS) {
    density /= 2.0;
    level++;
  }
  return level;
}

static void draw_quad_rows(SbSurface *surface, const SbQuad *quad, const SbRect *clip, int64_t band_first, int64_t band_last) {
  if (!quad->image) {
    return;
  }
  bool ghosted = (quad->effects & (1u << SB_FX_GHOST)) != 0;
  if (ghosted && quad->fx_ghost <= 0) {
    return;
  }
  double scale = surface->scale;
  double half_width = (double)sb_project.stage_width / 2.0;
  double half_height = (double)sb_project.stage_height / 2.0;
  SbRect area = quad->aabb;
  if (clip) {
    area.left = fmax(area.left, clip->left);
    area.right = fmin(area.right, clip->right);
    area.top = fmin(area.top, clip->top);
    area.bottom = fmax(area.bottom, clip->bottom);
  }
  if (!(area.left <= area.right) || !(area.bottom <= area.top)) {
    return;
  }
  int64_t col_first = (int64_t)floor((area.left + half_width) * scale);
  int64_t col_last = (int64_t)ceil((area.right + half_width) * scale);
  int64_t row_first = (int64_t)floor((half_height - area.top) * scale);
  int64_t row_last = (int64_t)ceil((half_height - area.bottom) * scale);
  if (clip) {
    // a clip is a hard wall, pixels whose middle sits outside stay untouched
    col_first = (int64_t)ceil(((area.left + half_width) * scale) - 0.5);
    col_last = (int64_t)floor(((area.right + half_width) * scale) - 0.5);
    row_first = (int64_t)ceil(((half_height - area.top) * scale) - 0.5);
    row_last = (int64_t)floor(((half_height - area.bottom) * scale) - 0.5);
  }
  col_first = col_first < 0 ? 0 : col_first;
  row_first = row_first < 0 ? 0 : row_first;
  col_last = col_last >= surface->image.width ? surface->image.width - 1 : col_last;
  row_last = row_last >= surface->image.height ? surface->image.height - 1 : row_last;
  row_first = row_first < band_first ? band_first : row_first;
  row_last = row_last > band_last ? band_last : row_last;
  if (col_first > col_last || row_first > row_last) {
    return;
  }

  // texture coordinates as a function of the pixel column and row
  double du_col = quad->ux / scale;
  double du_row = -quad->uy / scale;
  double dv_col = quad->vx / scale;
  double dv_row = -quad->vy / scale;
  double origin_x = (0.5 / scale) - half_width;
  double origin_y = half_height - (0.5 / scale);
  double u_base = (quad->ux * origin_x) + (quad->uy * origin_y) + quad->u0;
  double v_base = (quad->vx * origin_x) + (quad->vy * origin_y) + quad->v0;

  bool shape = (quad->effects & SB_FX_SHAPE_MASK) != 0;
  bool tint = (quad->effects & SB_FX_COLOR_MASK) != 0;
  uint32_t ghost = ghosted ? (uint32_t)((quad->fx_ghost * 256.0) + 0.5) : 256;
  bool straight = quad->direction == 90.0 || fmod(quad->direction, 90.0) == 0;
  bool nearest = quad->is_bitmap && !shape && straight &&
    fabs(quad->scale_x * scale) > 99 && fabs(quad->scale_x * scale) < 101 &&
    fabs(quad->scale_y * scale) > 99 && fabs(quad->scale_y * scale) < 101;

  // pick a smaller copy when the picture is being squeezed
  const SbImage *image = quad->image;
  if (quad->skin && !nearest) {
    int level = quad_level(quad, scale);
    if (level > 0) {
      image = sb_skin_level(quad->skin, level);
    }
  }
  double tex_w = (double)image->width;
  double tex_h = (double)image->height;
  bool opaque = quad->skin ? quad->skin->opaque : false;

  // pixel perfect copies skip all the sampling math
  int64_t step_x = (int64_t)llround(du_col * tex_w * 65536.0);
  int64_t step_y = (int64_t)llround(dv_row * tex_h * 65536.0);
  bool exact = !shape && du_row == 0 && dv_col == 0 && step_x == 65536 && step_y == 65536;
  if (exact) {
    double start_x = (u_base * tex_w) - 0.5;
    double start_y = (v_base * tex_h) - 0.5;
    if (fabs(start_x - sb_round(start_x)) > 1e-6 || fabs(start_y - sb_round(start_y)) > 1e-6) {
      exact = false;
    }
  }

  uint32_t tint_in = 0;
  uint32_t tint_out = 0;
  for (int64_t row = row_first; row <= row_last; row++) {
    double u_row = u_base + (du_row * (double)row);
    double v_row = v_base + (dv_row * (double)row);
    int64_t first = col_first;
    int64_t last = col_last;
    clip_span(u_row, du_col, &first, &last);
    clip_span(v_row, dv_col, &first, &last);
    if (first > last) {
      continue;
    }
    uint32_t *out = surface->image.pixels + ((size_t)row * (size_t)surface->image.width);

    if (exact) {
      int64_t src_y = (int64_t)sb_round((v_row * tex_h) - 0.5);
      int64_t src_x = (int64_t)sb_round(((u_row + (du_col * (double)first)) * tex_w) - 0.5);
      if (src_y < 0 || src_y >= image->height) {
        continue;
      }
      while (src_x < 0) {
        src_x++;
        first++;
      }
      if (last - first >= image->width - src_x) {
        last = first + (image->width - src_x) - 1;
      }
      if (first > last) {
        continue;
      }
      const uint32_t *src = image->pixels + ((size_t)src_y * (size_t)image->width) + (size_t)src_x;
      size_t count = (size_t)(last - first + 1);
      if (opaque && !tint && ghost == 256) {
        memcpy(out + first, src, count * sizeof(uint32_t));
        continue;
      }
      uint32_t *dst = out + first;
      if (!tint && ghost == 256) {
        for (size_t i = 0; i < count; i++) {
          dst[i] = sb_px_over(dst[i], src[i]);
        }
        continue;
      }
      for (size_t i = 0; i < count; i++) {
        uint32_t pixel = src[i];
        if (!pixel) {
          continue;
        }
        if (tint) {
          if (pixel != tint_in) {
            tint_in = pixel;
            tint_out = effect_color(quad, pixel, false);
          }
          pixel = tint_out;
        }
        if (ghost != 256) {
          pixel = sb_px_scale(pixel, ghost);
        }
        dst[i] = sb_px_over(dst[i], pixel);
      }
      continue;
    }

    if (shape) {
      for (int64_t col = first; col <= last; col++) {
        double u = u_row + (du_col * (double)col);
        double v = v_row + (dv_col * (double)col);
        if (u < 0 || u >= 1 || v < 0 || v >= 1) {
          continue;
        }
        sb_quad_effect_point(quad, &u, &v);
        if (u != u || v != v) {
          continue;
        }
        u = u < 0 ? 0 : (u > 1 ? 1 : u);
        v = v < 0 ? 0 : (v > 1 ? 1 : v);
        int64_t fx = (int64_t)(((u * tex_w) - 0.5) * 65536.0);
        int64_t fy = (int64_t)(((v * tex_h) - 0.5) * 65536.0);
        uint32_t pixel = sample_linear_fixed(image, fx, fy);
        if (!pixel) {
          continue;
        }
        if (tint) {
          if (pixel != tint_in) {
            tint_in = pixel;
            tint_out = effect_color(quad, pixel, false);
          }
          pixel = tint_out;
        }
        if (ghost != 256) {
          pixel = sb_px_scale(pixel, ghost);
        }
        out[col] = sb_px_over(out[col], pixel);
      }
      continue;
    }

    double u_first = u_row + (du_col * (double)first);
    double v_first = v_row + (dv_col * (double)first);
    int64_t dfx = (int64_t)llround(du_col * tex_w * 65536.0);
    int64_t dfy = (int64_t)llround(dv_col * tex_h * 65536.0);
    if (nearest) {
      int64_t fx = (int64_t)(u_first * tex_w * 65536.0);
      int64_t fy = (int64_t)(v_first * tex_h * 65536.0);
      for (int64_t col = first; col <= last; col++) {
        uint32_t pixel = texel(image, fx >> 16, fy >> 16);
        fx += dfx;
        fy += dfy;
        if (!pixel) {
          continue;
        }
        if (tint) {
          if (pixel != tint_in) {
            tint_in = pixel;
            tint_out = effect_color(quad, pixel, false);
          }
          pixel = tint_out;
        }
        if (ghost != 256) {
          pixel = sb_px_scale(pixel, ghost);
        }
        out[col] = sb_px_over(out[col], pixel);
      }
      continue;
    }

    int64_t fx = (int64_t)(((u_first * tex_w) - 0.5) * 65536.0);
    int64_t fy = (int64_t)(((v_first * tex_h) - 0.5) * 65536.0);
    if (!tint && ghost == 256) {
      for (int64_t col = first; col <= last; col++) {
        uint32_t pixel = sample_linear_fixed(image, fx, fy);
        fx += dfx;
        fy += dfy;
        if (pixel >= 0xFF000000u) {
          out[col] = pixel;
        } else if (pixel) {
          out[col] = sb_px_over(out[col], pixel);
        }
      }
      continue;
    }
    for (int64_t col = first; col <= last; col++) {
      uint32_t pixel = sample_linear_fixed(image, fx, fy);
      fx += dfx;
      fy += dfy;
      if (!pixel) {
        continue;
      }
      if (tint) {
        if (pixel != tint_in) {
          tint_in = pixel;
          tint_out = effect_color(quad, pixel, false);
        }
        pixel = tint_out;
      }
      if (ghost != 256) {
        pixel = sb_px_scale(pixel, ghost);
      }
      out[col] = sb_px_over(out[col], pixel);
    }
  }
}

void sb_draw_quad(SbSurface *surface, const SbQuad *quad, const SbRect *clip) {
  draw_quad_rows(surface, quad, clip, 0, surface->image.height - 1);
}

static SbDrawable *drawable_of(SbTarget *target) {
  if (!target->render) {
    target->render = calloc(1, sizeof(SbDrawable));
  }
  return (SbDrawable *)target->render;
}

static double hull_turn(const float *a, const float *b, const float *c) {
  return ((double)(b[0] - a[0]) * (double)(c[1] - a[1])) - ((double)(b[1] - a[1]) * (double)(c[0] - a[0]));
}

// walks every row of the picture and keeps the outermost solid pixels
static float *hull_build(const SbQuad *quad, int *count_out) {
  double width = quad->skin_width;
  double height = quad->skin_height;
  int rows = (int)ceil(height);
  float *left = malloc(sizeof(float) * 2 * (size_t)(rows + 1));
  float *right = malloc(sizeof(float) * 2 * (size_t)(rows + 1));
  int left_end = -1;
  int right_end = -1;
  for (int y = 0; (double)y < height; y++) {
    double v = (double)y / height;
    float point[2];
    int x = 0;
    for (; (double)x < width; x++) {
      double u = (double)x / width;
      double eu = u;
      double ev = v;
      sb_quad_effect_point(quad, &eu, &ev);
      if (sb_image_touching_linear(quad->image, eu, ev)) {
        break;
      }
    }
    if ((double)x >= width) {
      continue;
    }
    point[0] = (float)x;
    point[1] = (float)y;
    while (left_end > 0) {
      if (hull_turn(&left[left_end * 2], &left[(left_end - 1) * 2], point) > 0) {
        break;
      }
      left_end--;
    }
    left_end++;
    left[left_end * 2] = point[0];
    left[(left_end * 2) + 1] = point[1];

    // scratch starts this scan at width - 1, fractions and all
    double from_right = width - 1;
    for (; from_right >= 0; from_right--) {
      double eu = from_right / width;
      double ev = v;
      sb_quad_effect_point(quad, &eu, &ev);
      if (sb_image_touching_linear(quad->image, eu, ev)) {
        break;
      }
    }
    point[0] = (float)from_right;
    while (right_end > 0) {
      if (hull_turn(&right[right_end * 2], &right[(right_end - 1) * 2], point) < 0) {
        break;
      }
      right_end--;
    }
    right_end++;
    right[right_end * 2] = point[0];
    right[(right_end * 2) + 1] = point[1];
  }

  int count = (left_end + 1) + (right_end + 1);
  float *points = malloc(sizeof(float) * 2 * (size_t)(count + 1));
  memcpy(points, left, sizeof(float) * 2 * (size_t)(left_end + 1));
  for (int j = right_end; j >= 0; j--) {
    int at = (left_end + 1) + (right_end - j);
    points[at * 2] = right[j * 2];
    points[(at * 2) + 1] = right[(j * 2) + 1];
  }
  free(left);
  free(right);
  *count_out = count;
  return points;
}

static bool hull_current(const SbTarget *target, const SbDrawable *drawable) {
  if (!drawable->hull_valid || drawable->hull_costume != target->current_costume) {
    return false;
  }
  if (drawable->hull_visible != target->visible) {
    return false;
  }
  return drawable->hull_fx[0] == target->effects[SB_FX_FISHEYE] &&
    drawable->hull_fx[1] == target->effects[SB_FX_WHIRL] &&
    drawable->hull_fx[2] == target->effects[SB_FX_PIXELATE] &&
    drawable->hull_fx[3] == target->effects[SB_FX_MOSAIC];
}

static void hull_refresh(SbTarget *target, const SbQuad *quad) {
  SbDrawable *drawable = drawable_of(target);
  if (hull_current(target, drawable)) {
    return;
  }
  if (drawable->hull_owned) {
    free(drawable->hull);
  }
  drawable->hull = NULL;
  drawable->hull_count = 0;
  drawable->hull_owned = false;
  drawable->hull_valid = true;
  drawable->hull_costume = target->current_costume;
  drawable->hull_visible = target->visible;
  drawable->hull_fx[0] = target->effects[SB_FX_FISHEYE];
  drawable->hull_fx[1] = target->effects[SB_FX_WHIRL];
  drawable->hull_fx[2] = target->effects[SB_FX_PIXELATE];
  drawable->hull_fx[3] = target->effects[SB_FX_MOSAIC];
  // hidden sprites and empty costumes have no outline at all
  if (!target->visible || !quad->image || quad->skin_width == 0 || quad->skin_height == 0) {
    return;
  }
  if (quad->effects & SB_FX_SHAPE_MASK) {
    drawable->hull = hull_build(quad, &drawable->hull_count);
    drawable->hull_owned = true;
    return;
  }
  SbSkin *skin = quad->skin;
  if (!skin->hull_ready) {
    skin->hull = hull_build(quad, &skin->hull_count);
    skin->hull_ready = true;
  }
  drawable->hull = skin->hull;
  drawable->hull_count = skin->hull_count;
}

static bool hull_bounds(const SbDrawable *drawable, const SbQuad *quad, SbRect *out, double slice) {
  if (drawable->hull_count == 0) {
    return false;
  }
  double half_x = 1.0 / quad->skin_width / 2.0;
  double half_y = 1.0 / quad->skin_height / 2.0;
  double max_y = -INFINITY;
  if (slice > 0) {
    for (int i = 0; i < drawable->hull_count; i++) {
      double qx = 0.5 - ((double)drawable->hull[i * 2] / quad->skin_width) - half_x;
      double qy = ((double)drawable->hull[(i * 2) + 1] / quad->skin_height) - 0.5 + half_y;
      double y = (quad->m01 * qx) + (quad->m11 * qy) + quad->ty;
      if (y > max_y) {
        max_y = y;
      }
    }
  }
  out->left = INFINITY;
  out->right = -INFINITY;
  out->top = -INFINITY;
  out->bottom = INFINITY;
  for (int i = 0; i < drawable->hull_count; i++) {
    double qx = 0.5 - ((double)drawable->hull[i * 2] / quad->skin_width) - half_x;
    double qy = ((double)drawable->hull[(i * 2) + 1] / quad->skin_height) - 0.5 + half_y;
    double x = (quad->m00 * qx) + (quad->m10 * qy) + quad->tx;
    double y = (quad->m01 * qx) + (quad->m11 * qy) + quad->ty;
    if (slice > 0 && !(y > max_y - slice)) {
      continue;
    }
    out->left = fmin(out->left, x);
    out->right = fmax(out->right, x);
    out->top = fmax(out->top, y);
    out->bottom = fmin(out->bottom, y);
  }
  return true;
}

// tight when the outline is fresh, the plain box otherwise, same as scratch
bool sb_fast_bounds(SbTarget *target, const SbQuad *quad, SbRect *out) {
  SbDrawable *drawable = drawable_of(target);
  if (hull_current(target, drawable) && hull_bounds(drawable, quad, out, 0)) {
    return true;
  }
  *out = quad->aabb;
  return true;
}

bool sb_tight_bounds(SbTarget *target, SbRect *out, double slice) {
  SbQuad quad;
  sb_quad_for_target(target, &quad);
  hull_refresh(target, &quad);
  SbDrawable *drawable = drawable_of(target);
  if (!hull_bounds(drawable, &quad, out, slice)) {
    if (slice > 0) {
      return false;
    }
    *out = quad.aabb;
  }
  return true;
}

void sb_render_target_created(SbTarget *target) {
  (void)target;
}

void sb_render_target_disposed(SbTarget *target) {
  SbDrawable *drawable = (SbDrawable *)target->render;
  if (drawable) {
    if (drawable->hull_owned) {
      free(drawable->hull);
    }
    free(drawable);
    target->render = NULL;
  }
}

void sb_render_skin_size(SbTarget *target, double *width, double *height) {
  const SbCostumeInfo *costume = &target->sprite->costumes[target->current_costume];
  *width = costume->width;
  *height = costume->height;
}

bool sb_render_bounds(SbTarget *target, double *left, double *right, double *top, double *bottom) {
  if (sb_rt.no_renderer) {
    return false;
  }
  SbRect bounds;
  sb_tight_bounds(target, &bounds, 0);
  *left = bounds.left;
  *right = bounds.right;
  *top = bounds.top;
  *bottom = bounds.bottom;
  return true;
}

// measures the sprite sitting at the middle of the stage, moving it only slides the box around
static SB_COLD void fence_refresh(SbTarget *target) {
  SbQuad quad;
  quad_for_target_at(target, &quad, 0, 0);
  target->fence_x = quad.tx;
  target->fence_y = quad.ty;
  target->fence_half_x = fabs(0.5 * quad.m00) + fabs(0.5 * quad.m10);
  target->fence_half_y = fabs(0.5 * quad.m01) + fabs(0.5 * quad.m11);
  target->fence_costume = target->current_costume;
  target->fence_style = target->rotation_style;
  target->fence_direction = target->direction;
  target->fence_size = target->size;
}

static SB_COLD void reach_refresh(SbTarget *target) {
  const SbCostumeInfo *costume = &target->sprite->costumes[target->current_costume];
  bool has_skin = sb_skin_for_costume(costume) != NULL;
  double width = has_skin ? costume->width : 0;
  double height = has_skin ? costume->height : 0;
  double scale = fabs(target->size) / 100.0;
  double offset = hypot(costume->center_x - (width / 2.0), costume->center_y - (height / 2.0));
  target->reach = ((offset + (hypot(width, height) / 2.0)) * scale) + 1.0;
  target->reach_costume = target->current_costume;
  target->reach_size = target->size;
}

// stops the sprites from going outside the stage..
void sb_render_fence(SbTarget *target, double *x, double *y) {
  if (sb_rt.no_renderer) {
    return;
  }
  if (SB_UNLIKELY(target->reach_costume != target->current_costume || target->reach_size != target->size)) {
    reach_refresh(target);
  }
  double room_x = ((double)sb_project.stage_width / 2.0) - SB_FENCE_WIDTH;
  double room_y = ((double)sb_project.stage_height / 2.0) - SB_FENCE_WIDTH;
  if (fabs(*x) + target->reach <= room_x && fabs(*y) + target->reach <= room_y) {
    return;
  }
  if (SB_UNLIKELY(target->fence_costume != target->current_costume || target->fence_style != target->rotation_style ||
    target->fence_direction != target->direction || target->fence_size != target->size)) {
    fence_refresh(target);
  }
  double position_x = sb_round(target->x);
  double position_y = sb_round(target->y);
  double dx = *x - position_x;
  double dy = *y - position_y;
  double center_x = target->fence_x + position_x;
  double center_y = target->fence_y + position_y;
  double left = center_x - target->fence_half_x;
  double right = center_x + target->fence_half_x;
  double top = center_y + target->fence_half_y;
  double bottom = center_y - target->fence_half_y;
  double width = fabs(left - right);
  double height = fabs(top - bottom);
  double inset = floor(fmin(width, height) / 2.0);

  double sx = ((double)sb_project.stage_width / 2.0) - fmin(SB_FENCE_WIDTH, inset);
  if (right + dx < -sx) {
    *x = ceil(position_x - (sx + right));
  } else if (left + dx > sx) {
    *x = floor(position_x + (sx - left));
  }
  double sy = ((double)sb_project.stage_height / 2.0) - fmin(SB_FENCE_WIDTH, inset);
  if (top + dy < -sy) {
    *y = ceil(position_y - (sy + top));
  } else if (bottom + dy > sy) {
    *y = floor(position_y + (sy - bottom));
  }
}

void sb_render_keep_in_fence(SbTarget *target, double *x, double *y) {
  if (sb_rt.no_renderer) {
    return;
  }
  SbRect bounds;
  sb_tight_bounds(target, &bounds, 0);
  double half_width = (double)sb_project.stage_width / 2.0;
  double half_height = (double)sb_project.stage_height / 2.0;
  double dx = 0;
  double dy = 0;
  if (bounds.left < -half_width) {
    dx += -half_width - bounds.left;
  }
  if (bounds.right > half_width) {
    dx += half_width - bounds.right;
  }
  if (bounds.top > half_height) {
    dy += half_height - bounds.top;
  }
  if (bounds.bottom < -half_height) {
    dy += -half_height - bounds.bottom;
  }
  *x += dx;
  *y += dy;
}

typedef struct Candidate {
  SbQuad quad;
  SbRect overlap;
} Candidate;

typedef struct CandidateList {
  Candidate *items;
  size_t len;
  size_t cap;
} CandidateList;

static CandidateList candidates;

static void rect_snap(SbRect *rect) {
  rect->left = floor(rect->left);
  rect->right = ceil(rect->right);
  rect->bottom = floor(rect->bottom);
  rect->top = ceil(rect->top);
}

static bool rect_intersects(const SbRect *a, const SbRect *b) {
  return a->left <= b->right && b->left <= a->right && a->top >= b->bottom && b->top >= a->bottom;
}

// the part of a sprite's box that is on the stage, or false if there is none
bool sb_touching_bounds(SbTarget *target, const SbQuad *quad, SbRect *out) {
  if (!quad->image) {
    return false;
  }
  sb_fast_bounds(target, quad, out);
  double half_width = (double)sb_project.stage_width / 2.0;
  double half_height = (double)sb_project.stage_height / 2.0;
  out->left = fmax(out->left, -half_width);
  out->right = fmin(out->right, half_width);
  out->bottom = fmax(out->bottom, -half_height);
  out->top = fmin(out->top, half_height);
  out->left = fmin(out->left, half_width);
  out->right = fmax(out->right, -half_width);
  out->bottom = fmin(out->bottom, half_height);
  out->top = fmax(out->top, -half_height);
  rect_snap(out);
  if (fabs(out->left - out->right) == 0 || fabs(out->top - out->bottom) == 0) {
    return false;
  }
  return true;
}

static void candidate_add(const SbQuad *quad, const SbRect *box, const SbRect *bounds) {
  SbRect snapped = *box;
  rect_snap(&snapped);
  if (!rect_intersects(bounds, &snapped)) {
    return;
  }
  if (candidates.len == candidates.cap) {
    candidates.cap = candidates.cap ? candidates.cap * 2 : 16;
    candidates.items = realloc(candidates.items, candidates.cap * sizeof(Candidate));
  }
  Candidate *candidate = &candidates.items[candidates.len++];
  candidate->quad = *quad;
  candidate->overlap.left = fmax(bounds->left, snapped.left);
  candidate->overlap.right = fmin(bounds->right, snapped.right);
  candidate->overlap.top = fmin(bounds->top, snapped.top);
  candidate->overlap.bottom = fmax(bounds->bottom, snapped.bottom);
}

static void candidate_add_target(SbTarget *other, const SbRect *bounds) {
  SbQuad quad;
  if (!other->visible || !sb_quad_for_target(other, &quad)) {
    return;
  }
  SbRect box;
  sb_fast_bounds(other, &quad, &box);
  candidate_add(&quad, &box, bounds);
}

static bool candidates_union(SbRect *out) {
  if (candidates.len == 0) {
    return false;
  }
  *out = candidates.items[0].overlap;
  for (size_t i = 1; i < candidates.len; i++) {
    const SbRect *other = &candidates.items[i].overlap;
    out->left = fmin(out->left, other->left);
    out->right = fmax(out->right, other->right);
    out->top = fmax(out->top, other->top);
    out->bottom = fmin(out->bottom, other->bottom);
  }
  return true;
}

static bool touching_sprite(SbTarget *self, const SbString *name) {
  SbTarget *first = sb_target_by_name(name);
  if (!first || first->is_stage || !self->visible) {
    return false;
  }
  SbQuad mine;
  SbRect bounds;
  sb_quad_for_target(self, &mine);
  if (!sb_touching_bounds(self, &mine, &bounds)) {
    return false;
  }
  candidates.len = 0;
  // topmost first, since that is the order scratch checks them in
  for (size_t i = sb_rt.draw_order.len; i > 0; i--) {
    SbTarget *other = sb_rt.draw_order.items[i - 1];
    if (other == self || other->sprite != first->sprite || other->dragging) {
      continue;
    }
    candidate_add_target(other, &bounds);
  }
  SbRect area;
  if (!candidates_union(&area)) {
    return false;
  }
  for (double x = area.left; x <= area.right; x++) {
    for (double y = area.bottom; y <= area.top; y++) {
      if (!sb_quad_touching(&mine, x, y)) {
        continue;
      }
      for (size_t i = 0; i < candidates.len; i++) {
        if (sb_quad_touching(&candidates.items[i].quad, x, y)) {
          return true;
        }
      }
    }
  }
  return false;
}

static bool touching_edge(SbTarget *self) {
  SbRect bounds;
  sb_tight_bounds(self, &bounds, 0);
  double half_width = (double)sb_project.stage_width / 2.0;
  double half_height = (double)sb_project.stage_height / 2.0;
  return bounds.left < -half_width || bounds.right > half_width || bounds.top > half_height || bounds.bottom < -half_height;
}

static bool touching_mouse(SbTarget *self) {
  SbQuad quad;
  if (!sb_quad_for_target(self, &quad)) {
    return false;
  }
  double x = floor((-(double)sb_project.stage_width / 2.0) + sb_input.client_x);
  double y = ceil(((double)sb_project.stage_height / 2.0) - sb_input.client_y);
  return sb_quad_touching(&quad, x, y);
}

bool sb_touching(SbTarget *self, SbValue what) {
  if (sb_rt.no_renderer) {
    return false;
  }
  if (sb_value_is_mouse(what)) {
    return touching_mouse(self);
  }
  if (sb_value_is_edge(what)) {
    return touching_edge(self);
  }
  return touching_sprite(self, sb_to_str(what));
}

static int hex_digit(uint16_t c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }
  if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  }
  return -1;
}

// same rules scratch uses for a color in a block slot, alpha comes back as -1 when it was not given
void sb_color_from_value(SbValue value, int *rgb, int *alpha) {
  *alpha = -1;
  if (sb_is_str(value) && sb_as_str(value)->len > 0 && sb_as_str(value)->chars[0] == '#') {
    const SbString *text = sb_as_str(value);
    rgb[0] = 0;
    rgb[1] = 0;
    rgb[2] = 0;
    int digits[6];
    if (text->len == 4) {
      for (int i = 0; i < 3; i++) {
        int digit = hex_digit(text->chars[i + 1]);
        if (digit < 0) {
          *alpha = 255;
          return;
        }
        digits[i * 2] = digit;
        digits[(i * 2) + 1] = digit;
      }
    } else if (text->len == 7) {
      for (int i = 0; i < 6; i++) {
        digits[i] = hex_digit(text->chars[i + 1]);
        if (digits[i] < 0) {
          *alpha = 255;
          return;
        }
      }
    } else {
      *alpha = 255;
      return;
    }
    rgb[0] = (digits[0] * 16) + digits[1];
    rgb[1] = (digits[2] * 16) + digits[3];
    rgb[2] = (digits[4] * 16) + digits[5];
    return;
  }
  double number = sb_to_num(value);
  uint32_t decimal = 0;
  if (number == number && fabs(number) < 1e300) {
    // javascript's wrap around integer conversion
    double wrapped = fmod(trunc(number), 4294967296.0);
    if (wrapped < 0) {
      wrapped += 4294967296.0;
    }
    decimal = (uint32_t)wrapped;
  }
  int top = (int)((decimal >> 24) & 0xFF);
  rgb[0] = (int)((decimal >> 16) & 0xFF);
  rgb[1] = (int)((decimal >> 8) & 0xFF);
  rgb[2] = (int)(decimal & 0xFF);
  *alpha = top > 0 ? top : 255;
}

static bool color_matches(const int *a, const int *b) {
  return (a[0] & 0xF8) == (b[0] & 0xF8) && (a[1] & 0xF8) == (b[1] & 0xF8) && (a[2] & 0xF0) == (b[2] & 0xF0);
}

static bool mask_matches(uint32_t pixel, const int *mask) {
  if ((pixel >> 24) == 0) {
    return false;
  }
  return (((pixel >> 16) & 0xFC) == (uint32_t)(mask[0] & 0xFC)) &&
    (((pixel >> 8) & 0xFC) == (uint32_t)(mask[1] & 0xFC)) &&
    ((pixel & 0xFC) == (uint32_t)(mask[2] & 0xFC));
}

static void sample_stack(double x, double y, int *rgb) {
  double r = 0;
  double g = 0;
  double b = 0;
  double blend = 1;
  for (size_t i = 0; blend != 0 && i < candidates.len; i++) {
    uint32_t pixel = sb_quad_sample(&candidates.items[i].quad, x, y, true);
    r += (double)((pixel >> 16) & 0xFF) * blend;
    g += (double)((pixel >> 8) & 0xFF) * blend;
    b += (double)(pixel & 0xFF) * blend;
    blend *= 1.0 - ((double)(pixel >> 24) / 255.0);
  }
  // nothing solid there means the white behind everything shows through
  r += blend * 255.0;
  g += blend * 255.0;
  b += blend * 255.0;
  rgb[0] = (int)floor(clamp_byte(r) + 0.5);
  rgb[1] = (int)floor(clamp_byte(g) + 0.5);
  rgb[2] = (int)floor(clamp_byte(b) + 0.5);
}

static bool touching_color(SbTarget *self, const int *color, const int *mask) {
  if (sb_rt.no_renderer) {
    return false;
  }
  SbQuad mine;
  SbRect bounds;
  sb_quad_for_target(self, &mine);
  bool has_bounds = sb_touching_bounds(self, &mine, &bounds);
  candidates.len = 0;
  if (has_bounds) {
    for (size_t i = sb_rt.draw_order.len; i > 0; i--) {
      SbTarget *other = sb_rt.draw_order.items[i - 1];
      if (other != self) {
        candidate_add_target(other, &bounds);
      }
    }
    if (sb_render.pen_used) {
      SbQuad pen;
      sb_quad_for_pen(&pen);
      candidate_add(&pen, &pen.aabb, &bounds);
    }
    if (self != sb_stage) {
      candidate_add_target(sb_stage, &bounds);
    }
  }

  static const int white[3] = {255, 255, 255};
  SbRect area;
  if (color_matches(color, white)) {
    if (!has_bounds) {
      return false;
    }
    area = bounds;
  } else if (!candidates_union(&area)) {
    return false;
  }

  for (double y = area.bottom; y <= area.top; y++) {
    for (double x = area.left; x <= area.right; x++) {
      bool inside = mask ? mask_matches(sb_quad_sample(&mine, x, y, false), mask) : sb_quad_touching(&mine, x, y);
      if (!inside) {
        continue;
      }
      int seen[3];
      sample_stack(x, y, seen);
      if (color_matches(seen, color)) {
        return true;
      }
    }
  }
  return false;
}

bool sb_touching_color(SbTarget *self, SbValue color) {
  int rgb[3];
  int alpha;
  sb_color_from_value(color, rgb, &alpha);
  return touching_color(self, rgb, NULL);
}

bool sb_color_touching_color(SbTarget *self, SbValue color, SbValue other) {
  int mask[3];
  int rgb[3];
  int alpha;
  sb_color_from_value(color, mask, &alpha);
  sb_color_from_value(other, rgb, &alpha);
  return touching_color(self, rgb, mask);
}

// finds whichever sprite is on top at a point (or just the stage)
SbTarget *sb_render_pick(double client_x, double client_y) {
  double x = floor((-(double)sb_project.stage_width / 2.0) + client_x);
  double y = ceil(((double)sb_project.stage_height / 2.0) - client_y);
  for (size_t i = sb_rt.draw_order.len; i > 0; i--) {
    SbTarget *target = sb_rt.draw_order.items[i - 1];
    if (!target->visible || target->effects[SB_FX_GHOST] >= 100) {
      continue;
    }
    SbQuad quad;
    if (sb_quad_for_target(target, &quad) && sb_quad_touching(&quad, x, y)) {
      return target;
    }
  }
  return sb_stage;
}

static uint64_t hash_mix(uint64_t hash, const void *data, size_t len) {
  const uint8_t *bytes = (const uint8_t *)data;
  for (size_t i = 0; i < len; i++) {
    hash = (hash ^ bytes[i]) * 1099511628211ull;
  }
  return hash;
}

static uint64_t hash_target(uint64_t hash, const SbTarget *target) {
  hash = hash_mix(hash, &target->id, sizeof(target->id));
  hash = hash_mix(hash, &target->current_costume, sizeof(target->current_costume));
  if (target->effect_mask) {
    hash = hash_mix(hash, target->effects, sizeof(target->effects));
  }
  if (target->is_stage) {
    return hash;
  }
  double place[4] = {sb_round(target->x), sb_round(target->y), target->direction, target->size};
  hash = hash_mix(hash, place, sizeof(place));
  return hash_mix(hash, &target->rotation_style, sizeof(target->rotation_style));
}

// a fingerprint of everything visible
// prevents re-rendering the same frames over and over
static uint64_t scene_hash(void) {
  uint64_t hash = 14695981039346656037ull;
  hash = hash_target(hash, sb_stage);
  for (size_t i = 0; i < sb_rt.draw_order.len; i++) {
    const SbTarget *target = sb_rt.draw_order.items[i];
    if (target->visible) {
      hash = hash_target(hash, target);
    }
  }
  hash = hash_mix(hash, &sb_render.pen_version, sizeof(sb_render.pen_version));
  uint64_t overlay = sb_overlay_hash();
  return hash_mix(hash, &overlay, sizeof(overlay));
}

static void surface_create(SbSurface *surface, int32_t scale) {
  surface->scale = (double)scale;
  surface->image.width = sb_project.stage_width * scale;
  surface->image.height = sb_project.stage_height * scale;
  surface->image.pixels = calloc((size_t)surface->image.width * (size_t)surface->image.height, sizeof(uint32_t));
}

void sb_render_pen_surface(void) {
  if (!sb_render.pen.image.pixels) {
    surface_create(&sb_render.pen, sb_render.scale);
  }
}

static void draw_pen_rows(SbSurface *surface, int64_t first, int64_t last) {
  const SbImage *pen = &sb_render.pen.image;
  first = first < sb_render.pen_row_first ? sb_render.pen_row_first : first;
  last = last > sb_render.pen_row_last ? sb_render.pen_row_last : last;
  if (first > last) {
    return;
  }
  size_t width = (size_t)pen->width;
  uint32_t *out = surface->image.pixels + ((size_t)first * width);
  const uint32_t *in = pen->pixels + ((size_t)first * width);
  size_t count = (size_t)(last - first + 1) * width;
  size_t i = 0;
  for (; i + 1 < count; i += 2) {
    uint64_t pair;
    memcpy(&pair, in + i, sizeof(pair));
    if (pair == 0) {
      continue;
    }
    if ((pair & 0xFF000000FF000000ull) == 0xFF000000FF000000ull) {
      memcpy(out + i, &pair, sizeof(pair));
      continue;
    }
    out[i] = sb_px_over(out[i], in[i]);
    out[i + 1] = sb_px_over(out[i + 1], in[i + 1]);
  }
  for (; i < count; i++) {
    out[i] = sb_px_over(out[i], in[i]);
  }
}

// a single frame
typedef struct FrameJob {
  SbSurface *surface;
  SbQuad stage;
  bool stage_ready;
  bool wipe;
  bool pen;
  SbQuad *quads;
  size_t count;
} FrameJob;

static void frame_rows(const FrameJob *job, int64_t first, int64_t last) {
  SbSurface *surface = job->surface;
  if (first > last) {
    return;
  }
  if (job->wipe) {
    uint32_t *rows = surface->image.pixels + ((size_t)first * (size_t)surface->image.width);
    memset(rows, 0xFF, (size_t)(last - first + 1) * (size_t)surface->image.width * sizeof(uint32_t));
  }
  if (job->stage_ready) {
    draw_quad_rows(surface, &job->stage, NULL, first, last);
  }
  if (job->pen) {
    draw_pen_rows(surface, first, last);
  }
  for (size_t i = 0; i < job->count; i++) {
    draw_quad_rows(surface, &job->quads[i], NULL, first, last);
  }
}

static void frame_band(void *context, int band, int bands) {
  const FrameJob *job = context;
  int64_t height = job->surface->image.height;
  frame_rows(job, (height * band) / bands, ((height * (band + 1)) / bands) - 1);
}

#if !defined(_WIN32) && !defined(SB_SOLO)

#include <pthread.h>
#include <unistd.h>

#define POOL_MAX 7

static struct {
  pthread_t threads[POOL_MAX];
  int count;
  bool started;
  pthread_mutex_t mutex;
  pthread_cond_t wake;
  pthread_cond_t done;
  uint64_t generation;
  int pending;
  SbBandFn fn;
  void *context;
} pool = {.mutex = PTHREAD_MUTEX_INITIALIZER, .wake = PTHREAD_COND_INITIALIZER, .done = PTHREAD_COND_INITIALIZER};

static void *pool_main(void *arg) {
  int index = (int)(intptr_t)arg;
  uint64_t seen = 0;
  for (;;) {
    pthread_mutex_lock(&pool.mutex);
    while (pool.generation == seen) {
      pthread_cond_wait(&pool.wake, &pool.mutex);
    }
    seen = pool.generation;
    SbBandFn fn = pool.fn;
    void *context = pool.context;
    int bands = pool.count + 1;
    pthread_mutex_unlock(&pool.mutex);
    fn(context, index + 1, bands);
    pthread_mutex_lock(&pool.mutex);
    pool.pending--;
    if (pool.pending == 0) {
      pthread_cond_signal(&pool.done);
    }
    pthread_mutex_unlock(&pool.mutex);
  }
  return NULL;
}

static void pool_start(void) {
  pool.started = true;
  long cores = sysconf(_SC_NPROCESSORS_ONLN);
  int wanted = cores > 1 ? (int)cores - 1 : 0;
  wanted = wanted > POOL_MAX ? POOL_MAX : wanted;
  for (int i = 0; i < wanted; i++) {
    if (pthread_create(&pool.threads[pool.count], NULL, pool_main, (void *)(intptr_t)pool.count) != 0) {
      break;
    }
    pthread_detach(pool.threads[pool.count]);
    pool.count++;
  }
}

int sb_pool_size(void) {
  if (!pool.started) {
    pool_start();
  }
  return pool.count;
}

void sb_pool_run(SbBandFn fn, void *context) {
  if (sb_pool_size() == 0) {
    fn(context, 0, 1);
    return;
  }
  pthread_mutex_lock(&pool.mutex);
  pool.fn = fn;
  pool.context = context;
  pool.pending = pool.count;
  pool.generation++;
  pthread_cond_broadcast(&pool.wake);
  pthread_mutex_unlock(&pool.mutex);
  fn(context, 0, pool.count + 1);
  pthread_mutex_lock(&pool.mutex);
  while (pool.pending > 0) {
    pthread_cond_wait(&pool.done, &pool.mutex);
  }
  pthread_mutex_unlock(&pool.mutex);
}

#else

int sb_pool_size(void) {
  return 0;
}

void sb_pool_run(SbBandFn fn, void *context) {
  fn(context, 0, 1);
}

#endif

static void frame_run(FrameJob *job, bool heavy) {
  if (!heavy) {
    frame_band(job, 0, 1);
    return;
  }
  sb_pool_run(frame_band, job);
}

static SbQuad *frame_quads;
static size_t frame_quads_cap;

void sb_render_draw(void) {
  sb_pen_flush();
  SbSurface *surface = &sb_render.screen;
  if (!surface->image.pixels) {
    surface_create(surface, sb_render.scale);
  }
  FrameJob job;
  memset(&job, 0, sizeof(job));
  job.surface = surface;
  job.stage_ready = sb_quad_for_target(sb_stage, &job.stage);
  // check for a solid backdrop covering everything
  bool covers = job.stage_ready && job.stage.skin->opaque && !job.stage.effects &&
    job.stage.aabb.left <= -(double)sb_project.stage_width / 2.0 && job.stage.aabb.right >= (double)sb_project.stage_width / 2.0 &&
    job.stage.aabb.bottom <= -(double)sb_project.stage_height / 2.0 && job.stage.aabb.top >= (double)sb_project.stage_height / 2.0;
  job.wipe = !covers;
  job.pen = sb_render.pen_used;

  if (frame_quads_cap < sb_rt.draw_order.len + 1) {
    frame_quads_cap = (sb_rt.draw_order.len + 1) * 2;
    frame_quads = realloc(frame_quads, frame_quads_cap * sizeof(SbQuad));
  }
  job.quads = frame_quads;
  double work = 0;
  double screen_area = (double)sb_project.stage_width * (double)sb_project.stage_height;
  for (size_t i = 0; i < sb_rt.draw_order.len; i++) {
    SbTarget *target = sb_rt.draw_order.items[i];
    SbQuad *quad = &frame_quads[job.count];
    if (!target->visible || !sb_quad_for_target(target, quad)) {
      continue;
    }

    sb_skin_level(quad->skin, quad_level(quad, surface->scale));
    work += fmin(screen_area, (quad->aabb.right - quad->aabb.left) * (quad->aabb.top - quad->aabb.bottom));
    job.count++;
  }
  if (job.stage_ready) {
    sb_skin_level(job.stage.skin, quad_level(&job.stage, surface->scale));
  }
  frame_run(&job, work * surface->scale * surface->scale > 200000.0);
  sb_bubbles_draw(surface);
  sb_overlay_draw(surface);
}

void sb_render_init(void) {
  if (sb_render.scale < 1) {
    sb_render.scale = 2;
  }
  sb_render.pen_row_last = -1;
  sb_text_init();
  if (sb_rt.headless) {
    return;
  }
  char *title = sb_str_to_utf8(sb_project.title, NULL);
  bool opened = sb_window_open(sb_project.stage_width * sb_render.scale, sb_project.stage_height * sb_render.scale, title);
  free(title);
  if (!opened) {
    fprintf(stderr, "could not open a window, try --headless to run without one\n");
    exit(1);
  }
}

void sb_render_frame(void) {
  if (sb_rt.headless) {
    return;
  }
  sb_window_poll();
  uint64_t hash = scene_hash();
  if (sb_render.has_frame && hash == sb_render.last_hash) {
    return;
  }
  sb_render.last_hash = hash;
  sb_render.has_frame = true;
  sb_render_draw();
  sb_window_present(&sb_render.screen.image);
}

bool sb_render_screenshot(const char *path) {
  sb_render_draw();
  return sb_write_png(path, &sb_render.screen.image);
}
