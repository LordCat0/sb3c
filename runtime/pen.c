#include "render.h"

#include <stdlib.h>

#define PEN_SIZE_MIN 1.0
#define PEN_SIZE_MAX 1200.0

typedef struct PenRgb {
  double r;
  double g;
  double b;
} PenRgb;

static void rgb_to_hsv(PenRgb rgb, double *h, double *s, double *v) {
  double r = rgb.r / 255.0;
  double g = rgb.g / 255.0;
  double b = rgb.b / 255.0;
  double low = fmin(fmin(r, g), b);
  double high = fmax(fmax(r, g), b);
  *h = 0;
  *s = 0;
  *v = high;
  if (low != high) {
    double f = (r == low) ? g - b : ((g == low) ? b - r : r - g);
    double i = (r == low) ? 3 : ((g == low) ? 5 : 1);
    *h = fmod((i - (f / (high - low))) * 60.0, 360.0);
    *s = (high - low) / high;
  }
}

static PenRgb hsv_to_rgb(double h, double s, double v) {
  h = fmod(h, 360.0);
  if (h < 0) {
    h += 360.0;
  }
  s = fmax(0, fmin(s, 1));
  v = fmax(0, fmin(v, 1));
  int i = (int)floor(h / 60.0);
  double f = (h / 60.0) - i;
  double p = v * (1 - s);
  double q = v * (1 - (s * f));
  double t = v * (1 - (s * (1 - f)));
  double r = v;
  double g = t;
  double b = p;
  if (i == 1) {
    r = q;
    g = v;
    b = p;
  } else if (i == 2) {
    r = p;
    g = v;
    b = t;
  } else if (i == 3) {
    r = p;
    g = q;
    b = v;
  } else if (i == 4) {
    r = t;
    g = p;
    b = v;
  } else if (i == 5) {
    r = v;
    g = p;
    b = q;
  }
  PenRgb out = {floor(r * 255.0), floor(g * 255.0), floor(b * 255.0)};
  return out;
}

static PenRgb mix_rgb(PenRgb from, PenRgb to, double fraction) {
  if (fraction <= 0) {
    return from;
  }
  if (fraction >= 1) {
    return to;
  }
  double keep = 1 - fraction;
  PenRgb out = {
    (keep * from.r) + (fraction * to.r),
    (keep * from.g) + (fraction * to.g),
    (keep * from.b) + (fraction * to.b)
  };
  return out;
}

static void update_color(SbPenState *pen) {
  PenRgb rgb = hsv_to_rgb((pen->color * 360.0) / 100.0, pen->saturation / 100.0, pen->brightness / 100.0);
  pen->rgba[0] = (float)(rgb.r / 255.0);
  pen->rgba[1] = (float)(rgb.g / 255.0);
  pen->rgba[2] = (float)(rgb.b / 255.0);
  pen->rgba[3] = (float)(1.0 - (pen->transparency / 100.0));
}

// scratch 2 had shades instead of brightness
static void update_color_legacy(SbPenState *pen) {
  PenRgb rgb = hsv_to_rgb((pen->color * 360.0) / 100.0, 1, 1);
  double shade = pen->shade > 100 ? 200 - pen->shade : pen->shade;
  PenRgb black = {0, 0, 0};
  PenRgb white = {255, 255, 255};
  if (shade < 50) {
    rgb = mix_rgb(black, rgb, (10 + shade) / 60);
  } else {
    rgb = mix_rgb(rgb, white, (shade - 50) / 60);
  }
  double h;
  double s;
  double v;
  rgb_to_hsv(rgb, &h, &s, &v);
  pen->color = (100 * h) / 360;
  pen->saturation = 100 * s;
  pen->brightness = 100 * v;
  update_color(pen);
}

static double clamp_param(double value) {
  // written so NaN falls through the same way it does in javascript
  return value < 0 ? 0 : (value > 100 ? 100 : value);
}

static double wrap_color(double value) {
  return value - (floor(value / 101.0) * 101.0);
}

void sb_pen_set_color(SbTarget *self, SbValue color) {
  SbPenState *pen = &self->pen;
  int rgb[3];
  int alpha;
  sb_color_from_value(color, rgb, &alpha);
  PenRgb parsed = {rgb[0], rgb[1], rgb[2]};
  double h;
  double s;
  double v;
  rgb_to_hsv(parsed, &h, &s, &v);
  pen->color = (h / 360.0) * 100.0;
  pen->saturation = s * 100.0;
  pen->brightness = v * 100.0;
  pen->transparency = alpha >= 0 ? 100.0 * (1.0 - ((double)alpha / 255.0)) : 0;
  pen->shade = pen->brightness / 2.0;
  update_color(pen);
}

static void set_or_change(SbPenState *pen, int param, double value, bool change) {
  if (param == 0) {
    pen->color = wrap_color(value + (change ? pen->color : 0));
  } else if (param == 1) {
    pen->saturation = clamp_param(value + (change ? pen->saturation : 0));
  } else if (param == 2) {
    pen->brightness = clamp_param(value + (change ? pen->brightness : 0));
  } else if (param == 3) {
    pen->transparency = clamp_param(value + (change ? pen->transparency : 0));
  }
  update_color(pen);
}

void sb_pen_set_param(SbTarget *self, SbValue param, double value, bool change) {
  SbString *name = sb_to_str(param);
  int which = -1;
  if (sb_str_equals_ascii(name, "color")) {
    which = 0;
  } else if (sb_str_equals_ascii(name, "saturation")) {
    which = 1;
  } else if (sb_str_equals_ascii(name, "brightness")) {
    which = 2;
  } else if (sb_str_equals_ascii(name, "transparency")) {
    which = 3;
  }
  set_or_change(&self->pen, which, value, change);
}

static double clamp_size(double size) {
  return size < PEN_SIZE_MIN ? PEN_SIZE_MIN : (size > PEN_SIZE_MAX ? PEN_SIZE_MAX : size);
}

void sb_pen_set_size(SbTarget *self, double size) {
  self->pen.diameter = clamp_size(size);
}

void sb_pen_change_size(SbTarget *self, double size) {
  self->pen.diameter = clamp_size(self->pen.diameter + size);
}

void sb_pen_set_hue(SbTarget *self, double hue) {
  set_or_change(&self->pen, 0, hue / 2.0, false);
  set_or_change(&self->pen, 3, 0, false);
  update_color_legacy(&self->pen);
}

void sb_pen_change_hue(SbTarget *self, double hue) {
  set_or_change(&self->pen, 0, hue / 2.0, true);
  update_color_legacy(&self->pen);
}

void sb_pen_set_shade(SbTarget *self, double shade) {
  double wrapped = fmod(shade, 200.0);
  if (wrapped < 0) {
    wrapped += 200.0;
  }
  self->pen.shade = wrapped;
  update_color_legacy(&self->pen);
}

void sb_pen_change_shade(SbTarget *self, double shade) {
  sb_pen_set_shade(self, self->pen.shade + shade);
}

static void pen_touched(void) {
  sb_render.pen_used = true;
  sb_render.pen_version++;
  sb_request_redraw();
}

void sb_pen_clear(void) {
  if (sb_render.pen.image.pixels) {
    size_t count = (size_t)sb_render.pen.image.width * (size_t)sb_render.pen.image.height;
    memset(sb_render.pen.image.pixels, 0, count * sizeof(uint32_t));
  }
  sb_render.pen_version++;
  sb_request_redraw();
}

// widens [lo, hi] so it also covers where a box edge crosses this row
static void edge_cross(double ax, double ay, double bx, double by, double y, double *lo, double *hi) {
  if ((ay < y && by < y) || (ay > y && by > y)) {
    return;
  }
  if (ay == by) {
    *lo = fmin(*lo, fmin(ax, bx));
    *hi = fmax(*hi, fmax(ax, bx));
    return;
  }
  double x = ax + (((y - ay) * (bx - ax)) / (by - ay));
  *lo = fmin(*lo, x);
  *hi = fmax(*hi, x);
}

static void draw_line(const SbPenState *pen, double x0, double y0, double x1, double y1) {
  sb_render_pen_surface();
  SbImage *image = &sb_render.pen.image;
  double scale = sb_render.pen.scale;
  double diameter = pen->diameter;
  double offset = (diameter == 1 || diameter == 3) ? 0.5 : 0;
  double half_width = (double)sb_project.stage_width / 2.0;
  double half_height = (double)sb_project.stage_height / 2.0;
  double ax = (half_width + x0 + offset) * scale;
  double ay = (half_height - y0 - offset) * scale;
  double bx = (half_width + x1 + offset) * scale;
  double by = (half_height - y1 - offset) * scale;
  double thickness = diameter * scale;
  double reach = (thickness / 2.0) + 0.5;
  double solid = (thickness / 2.0) - 0.5;
  double solid_sq = solid > 0 ? solid * solid : -1;
  double reach_sq = reach * reach;
  double dx = bx - ax;
  double dy = by - ay;
  double length_sq = (dx * dx) + (dy * dy);
  double length = sqrt(length_sq);

  if (!(ax == ax && ay == ay && bx == bx && by == by) || fabs(ax) > 1e9 || fabs(ay) > 1e9 || fabs(bx) > 1e9 || fabs(by) > 1e9) {
    return;
  }

  double alpha = pen->rgba[3];
  alpha = alpha < 0 ? 0 : (alpha > 1 ? 1 : alpha);
  uint32_t ca = (uint32_t)((alpha * 255.0) + 0.5);
  uint32_t cr = (uint32_t)((pen->rgba[0] * alpha * 255.0) + 0.5);
  uint32_t cg = (uint32_t)((pen->rgba[1] * alpha * 255.0) + 0.5);
  uint32_t cb = (uint32_t)((pen->rgba[2] * alpha * 255.0) + 0.5);
  uint32_t color = (ca << 24) | (cr << 16) | (cg << 8) | cb;
  if (ca == 0) {
    return;
  }

  // the four corners of the fat part of the line
  double nx = 0;
  double ny = 0;
  if (length > 0) {
    nx = (-dy / length) * reach;
    ny = (dx / length) * reach;
  }

  int64_t row_first = (int64_t)floor(fmin(ay, by) - reach);
  int64_t row_last = (int64_t)ceil(fmax(ay, by) + reach);
  row_first = row_first < 0 ? 0 : row_first;
  row_last = row_last >= image->height ? image->height - 1 : row_last;
  for (int64_t row = row_first; row <= row_last; row++) {
    double y = (double)row + 0.5;
    double lo = INFINITY;
    double hi = -INFINITY;
    double from_a = y - ay;
    if (fabs(from_a) <= reach) {
      double half = sqrt(reach_sq - (from_a * from_a));
      lo = fmin(lo, ax - half);
      hi = fmax(hi, ax + half);
    }
    double from_b = y - by;
    if (fabs(from_b) <= reach) {
      double half = sqrt(reach_sq - (from_b * from_b));
      lo = fmin(lo, bx - half);
      hi = fmax(hi, bx + half);
    }
    if (length > 0) {
      edge_cross(ax + nx, ay + ny, bx + nx, by + ny, y, &lo, &hi);
      edge_cross(bx + nx, by + ny, bx - nx, by - ny, y, &lo, &hi);
      edge_cross(bx - nx, by - ny, ax - nx, ay - ny, y, &lo, &hi);
      edge_cross(ax - nx, ay - ny, ax + nx, ay + ny, y, &lo, &hi);
    }
    if (!(lo <= hi)) {
      continue;
    }
    int64_t first = (int64_t)floor(lo - 0.5);
    int64_t last = (int64_t)ceil(hi - 0.5);
    first = first < 0 ? 0 : first;
    last = last >= image->width ? image->width - 1 : last;
    uint32_t *out = image->pixels + ((size_t)row * (size_t)image->width);
    for (int64_t col = first; col <= last; col++) {
      double px = (double)col + 0.5;
      double along = 0;
      if (length_sq > 0) {
        along = (((px - ax) * dx) + ((y - ay) * dy)) / length_sq;
        along = along < 0 ? 0 : (along > 1 ? 1 : along);
      }
      double off_x = px - (ax + (along * dx));
      double off_y = y - (ay + (along * dy));
      double dist_sq = (off_x * off_x) + (off_y * off_y);
      if (dist_sq >= reach_sq) {
        continue;
      }
      if (dist_sq <= solid_sq) {
        out[col] = sb_px_over(out[col], color);
        continue;
      }
      double cover = reach - sqrt(dist_sq);
      cover = cover > 1 ? 1 : cover;
      uint32_t amount = (uint32_t)((cover * 256.0) + 0.5);
      out[col] = sb_px_over(out[col], sb_px_scale(color, amount));
    }
  }
  pen_touched();
}

void sb_pen_line(SbTarget *target, double x0, double y0, double x1, double y1) {
  draw_line(&target->pen, x0, y0, x1, y1);
}

void sb_pen_down(SbTarget *self) {
  self->pen.down = true;
  draw_line(&self->pen, self->x, self->y, self->x, self->y);
}

void sb_pen_up(SbTarget *self) {
  self->pen.down = false;
}

void sb_pen_stamp(SbTarget *self) {
  SbQuad quad;
  SbRect bounds;
  if (!sb_quad_for_target(self, &quad) || !sb_touching_bounds(self, &quad, &bounds)) {
    return;
  }
  sb_render_pen_surface();
  sb_draw_quad(&sb_render.pen, &quad, &bounds);
  pen_touched();
}
