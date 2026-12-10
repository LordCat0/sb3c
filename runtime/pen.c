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
    double turn = (i - (f / (high - low))) * 60.0;
    *h = turn < 360.0 ? turn : fmod(turn, 360.0);
    *s = (high - low) / high;
  }
}

static PenRgb hsv_to_rgb(double h, double s, double v) {
  // skip the slow remainder when we can
  if (!(h >= 0 && h < 360.0)) {
    h = fmod(h, 360.0);
    if (h < 0) {
      h += 360.0;
    }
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

typedef struct PenLine {
  double ax;
  double ay;
  double bx;
  double by;
  double thickness;
  uint32_t color;
  int32_t row_first;
  int32_t row_last;
} PenLine;

typedef struct PenShape {
  double ax;
  double ay;
  double bx;
  double by;
  double length;
  double ux;
  double uy;
  double inv_ux;
  double inv_uy;
  double reach;
  double solid;
  uint32_t color;
} PenShape;

typedef struct PenJob {
  const PenLine *lines;
  size_t count;
  SbImage *image;
  int bands;
  int next;

  struct PenDot *dot;
} PenJob;

#define PEN_QUEUE_MAX 16384
#define PEN_HEAVY_WORK 150000.0

static PenLine *pen_queue;
static size_t pen_queue_len;
static double pen_queue_work;

static bool row_span(const PenShape *shape, double radius, double y, double *lo_out, double *hi_out) {
  double lo = INFINITY;
  double hi = -INFINITY;
  double radius_sq = radius * radius;
  double from_a = y - shape->ay;
  if (fabs(from_a) <= radius) {
    double half = sqrt(radius_sq - (from_a * from_a));
    lo = shape->ax - half;
    hi = shape->ax + half;
  }
  double from_b = y - shape->by;
  if (fabs(from_b) <= radius) {
    double half = sqrt(radius_sq - (from_b * from_b));
    lo = fmin(lo, shape->bx - half);
    hi = fmax(hi, shape->bx + half);
  }
  if (shape->length > 0) {
    double body_lo = -INFINITY;
    double body_hi = INFINITY;
    bool body = true;
    double across = from_a * shape->ux;
    double along = from_a * shape->uy;
    if (shape->uy != 0) {
      double x1 = shape->ax + ((across - radius) * shape->inv_uy);
      double x2 = shape->ax + ((across + radius) * shape->inv_uy);
      body_lo = fmin(x1, x2);
      body_hi = fmax(x1, x2);
    } else if (fabs(across) > radius) {
      body = false;
    }
    if (shape->ux != 0) {
      double x1 = shape->ax - (along * shape->inv_ux);
      double x2 = shape->ax + ((shape->length - along) * shape->inv_ux);
      body_lo = fmax(body_lo, fmin(x1, x2));
      body_hi = fmin(body_hi, fmax(x1, x2));
    } else if (along < 0 || along > shape->length) {
      body = false;
    }
    if (body && body_lo <= body_hi) {
      lo = fmin(lo, body_lo);
      hi = fmax(hi, body_hi);
    }
  }
  *lo_out = lo;
  *hi_out = hi;
  return lo <= hi;
}

static void soft_pixels(uint32_t *out, const PenShape *shape, double y, int64_t first, int64_t last) {
  uint32_t color = shape->color;
  double from_x = ((double)first + 0.5) - shape->ax;
  double from_y = y - shape->ay;
  double along = (from_x * shape->ux) + (from_y * shape->uy);
  double across = (from_y * shape->ux) - (from_x * shape->uy);
  double length = shape->length;
  double reach = shape->reach;
  double solid = shape->solid;
  for (int64_t col = first; col <= last; col++) {
    double step = (double)(col - first);
    double t = along + (step * shape->ux);
    double dist = fabs(across - (step * shape->uy));
    double past = t < 0 ? t : (t > length ? t - length : 0);
    if (past != 0) {
      dist = sqrt((past * past) + (dist * dist));
    }
    if (dist >= reach) {
      continue;
    }
    if (dist <= solid) {
      out[col] = sb_px_over(out[col], color);
      continue;
    }
    double cover = reach - dist;
    cover = cover > 1 ? 1 : cover;
    uint32_t amount = (uint32_t)((cover * 256.0) + 0.5);
    out[col] = sb_px_over(out[col], sb_px_scale(color, amount));
  }
}

static void solid_pixels(uint32_t *out, uint32_t color, int64_t count) {
  uint32_t alpha = color >> 24;
  if (alpha == 255) {
    for (int64_t i = 0; i < count; i++) {
      out[i] = color;
    }
    return;
  }
  uint32_t keep = 255 - alpha;
  keep += keep >> 7;
  for (int64_t i = 0; i < count; i++) {
    out[i] = color + sb_px_scale(out[i], keep);
  }
}

static int64_t clamp_col(double value, int64_t low, int64_t high) {
  if (!(value > (double)low)) {
    return low;
  }
  return value >= (double)high ? high : (int64_t)value;
}

static void line_rows(SbImage *image, const PenLine *line, int64_t band_first, int64_t band_last) {
  int64_t row_first = line->row_first > band_first ? line->row_first : band_first;
  int64_t row_last = line->row_last < band_last ? line->row_last : band_last;
  if (row_first > row_last) {
    return;
  }
  PenShape shape;
  shape.ax = line->ax;
  shape.ay = line->ay;
  shape.bx = line->bx;
  shape.by = line->by;
  double dx = line->bx - line->ax;
  double dy = line->by - line->ay;
  shape.length = sqrt((dx * dx) + (dy * dy));
  shape.ux = 1;
  shape.uy = 0;
  if (shape.length > 0) {
    shape.ux = dx / shape.length;
    shape.uy = dy / shape.length;
  }
  shape.inv_ux = shape.ux != 0 ? 1.0 / shape.ux : 0;
  shape.inv_uy = shape.uy != 0 ? 1.0 / shape.uy : 0;
  shape.reach = (line->thickness / 2.0) + 0.5;
  shape.solid = (line->thickness / 2.0) - 0.5;
  if (!(shape.solid > 0)) {
    shape.solid = -1;
  }
  shape.color = line->color;

  int64_t width = image->width;
  for (int64_t row = row_first; row <= row_last; row++) {
    double y = (double)row + 0.5;
    double lo;
    double hi;
    if (!row_span(&shape, shape.reach, y, &lo, &hi)) {
      continue;
    }
    int64_t first = clamp_col(floor(lo - 0.5), 0, width);
    int64_t last = clamp_col(ceil(hi - 0.5), -1, width - 1);
    uint32_t *out = image->pixels + ((size_t)row * (size_t)width);
    if (shape.solid > 0 && row_span(&shape, shape.solid, y, &lo, &hi)) {
      int64_t solid_first = clamp_col(ceil(lo - 0.5), first, width);
      int64_t solid_last = clamp_col(floor(hi - 0.5), -1, last);
      if (solid_first <= solid_last) {
        soft_pixels(out, &shape, y, first, solid_first - 1);
        solid_pixels(out + solid_first, shape.color, (solid_last - solid_first) + 1);
        soft_pixels(out, &shape, y, solid_last + 1, last);
        continue;
      }
    }
    soft_pixels(out, &shape, y, first, last);
  }
}

#define DOT_THICKNESS_MAX 12.0
#define DOT_SIDE_MAX 17

// how much of each pixel a small dot covers
typedef struct PenDot {
  double thickness;
  double fx;
  double fy;
  bool ready;
  int reach;
  int side;

  int row_first;
  int row_last;
  int col_first;
  int col_last;
  uint16_t cover[DOT_SIDE_MAX * DOT_SIDE_MAX];
} PenDot;

static void dot_measure(PenDot *dot) {
  double reach = (dot->thickness / 2.0) + 0.5;
  double fx = dot->fx;
  double fy = dot->fy;
  dot->ready = true;
  dot->reach = (int)ceil(reach + 0.5);
  dot->side = (dot->reach * 2) + 1;
  dot->row_first = dot->side;
  dot->row_last = -1;
  dot->col_first = dot->side;
  dot->col_last = -1;
  uint16_t *cover = dot->cover;
  for (int row = 0; row < dot->side; row++) {
    double from_y = ((double)(row - dot->reach) + 0.5) - fy;
    for (int col = 0; col < dot->side; col++) {
      double from_x = ((double)(col - dot->reach) + 0.5) - fx;
      double dist = sqrt((from_x * from_x) + (from_y * from_y));
      double part = reach - dist;
      part = part > 1 ? 1 : part;
      uint16_t amount = part > 0 ? (uint16_t)((part * 256.0) + 0.5) : 0;
      *cover++ = amount;
      if (amount != 0) {
        dot->row_first = row < dot->row_first ? row : dot->row_first;
        dot->row_last = row > dot->row_last ? row : dot->row_last;
        dot->col_first = col < dot->col_first ? col : dot->col_first;
        dot->col_last = col > dot->col_last ? col : dot->col_last;
      }
    }
  }
}

// pen down with no movement
static bool dot_rows(SbImage *image, const PenLine *line, PenDot *dot, int64_t band_first, int64_t band_last) {
  double base_x = floor(line->ax);
  double base_y = floor(line->ay);
  double fx = line->ax - base_x;
  double fy = line->ay - base_y;
  if (dot->thickness != line->thickness || dot->fx != fx || dot->fy != fy) {
    dot->thickness = line->thickness;
    dot->fx = fx;
    dot->fy = fy;
    dot->ready = false;
    return false;
  }
  if (!dot->ready) {
    dot_measure(dot);
  }
  int64_t left = (int64_t)base_x - dot->reach;
  int64_t top = (int64_t)base_y - dot->reach;
  int64_t width = image->width;
  int64_t row_first = top + dot->row_first > band_first ? top + dot->row_first : band_first;
  int64_t row_last = top + dot->row_last < band_last ? top + dot->row_last : band_last;
  int64_t col_first = left + dot->col_first > 0 ? left + dot->col_first : 0;
  int64_t col_last = left + dot->col_last < width - 1 ? left + dot->col_last : width - 1;
  uint32_t color = line->color;
  for (int64_t row = row_first; row <= row_last; row++) {
    const uint16_t *cover = dot->cover + ((row - top) * dot->side);
    uint32_t *out = image->pixels + ((size_t)row * (size_t)width);
    for (int64_t col = col_first; col <= col_last; col++) {
      uint32_t amount = cover[col - left];
      if (amount == 256) {
        out[col] = sb_px_over(out[col], color);
      } else if (amount != 0) {
        out[col] = sb_px_over(out[col], sb_px_scale(color, amount));
      }
    }
  }
  return true;
}

static void pen_band(void *context, int band, int bands) {
  (void)band;
  (void)bands;
  PenJob *job = context;
  int64_t height = job->image->height;
  PenDot local;
  local.thickness = -1;
  PenDot *dot = job->dot ? job->dot : &local;
  for (;;) {
    int mine = __atomic_fetch_add(&job->next, 1, __ATOMIC_RELAXED);
    if (mine >= job->bands) {
      return;
    }
    int64_t first = (height * mine) / job->bands;
    int64_t last = ((height * (mine + 1)) / job->bands) - 1;
    for (size_t i = 0; i < job->count; i++) {
      const PenLine *line = &job->lines[i];
      bool small_dot = line->ax == line->bx && line->ay == line->by && line->thickness <= DOT_THICKNESS_MAX;
      if (!small_dot || !dot_rows(job->image, line, dot, first, last)) {
        line_rows(job->image, line, first, last);
      }
    }
  }
}

static PenDot flush_dot = {.thickness = -1};

void sb_pen_flush(void) {
  if (pen_queue_len == 0) {
    return;
  }
  PenJob job;
  job.lines = pen_queue;
  job.count = pen_queue_len;
  job.image = &sb_render.pen.image;
  job.bands = 1;
  job.next = 0;
  job.dot = &flush_dot;
  bool heavy = pen_queue_work > PEN_HEAVY_WORK && sb_pool_size() > 0;
  pen_queue_len = 0;
  pen_queue_work = 0;
  if (!heavy) {
    pen_band(&job, 0, 1);
    return;
  }
  job.dot = NULL;
  job.bands = (sb_pool_size() + 1) * 4;
  if (job.bands > job.image->height) {
    job.bands = job.image->height;
  }
  sb_pool_run(pen_band, &job);
}

static void pen_inked(int64_t row_first, int64_t row_last) {
  if (sb_render.pen_row_first > sb_render.pen_row_last) {
    sb_render.pen_row_first = (int32_t)row_first;
    sb_render.pen_row_last = (int32_t)row_last;
    return;
  }
  if (row_first < sb_render.pen_row_first) {
    sb_render.pen_row_first = (int32_t)row_first;
  }
  if (row_last > sb_render.pen_row_last) {
    sb_render.pen_row_last = (int32_t)row_last;
  }
}

void sb_pen_clear(void) {
  pen_queue_len = 0;
  pen_queue_work = 0;
  if (sb_render.pen.image.pixels && sb_render.pen_row_first <= sb_render.pen_row_last) {
    size_t width = (size_t)sb_render.pen.image.width;
    size_t rows = (size_t)(sb_render.pen_row_last - sb_render.pen_row_first) + 1;
    memset(sb_render.pen.image.pixels + ((size_t)sb_render.pen_row_first * width), 0, rows * width * sizeof(uint32_t));
  }
  sb_render.pen_row_first = 0;
  sb_render.pen_row_last = -1;
  sb_render.pen_version++;
  sb_request_redraw();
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

  if (!(ax == ax && ay == ay && bx == bx && by == by) || fabs(ax) > 1e9 || fabs(ay) > 1e9 || fabs(bx) > 1e9 || fabs(by) > 1e9) {
    return;
  }

  double alpha = pen->rgba[3];
  alpha = alpha < 0 ? 0 : (alpha > 1 ? 1 : alpha);
  uint32_t ca = (uint32_t)((alpha * 255.0) + 0.5);
  uint32_t cr = (uint32_t)((pen->rgba[0] * alpha * 255.0) + 0.5);
  uint32_t cg = (uint32_t)((pen->rgba[1] * alpha * 255.0) + 0.5);
  uint32_t cb = (uint32_t)((pen->rgba[2] * alpha * 255.0) + 0.5);
  if (ca == 0) {
    return;
  }

  int64_t row_first = (int64_t)floor(fmin(ay, by) - reach);
  int64_t row_last = (int64_t)ceil(fmax(ay, by) + reach);
  row_first = row_first < 0 ? 0 : row_first;
  row_last = row_last >= image->height ? image->height - 1 : row_last;
  pen_touched();
  if (row_first > row_last) {
    return;
  }

  pen_inked(row_first, row_last);
  if (!pen_queue) {
    pen_queue = malloc(PEN_QUEUE_MAX * sizeof(PenLine));
  }
  PenLine *line = &pen_queue[pen_queue_len++];
  line->ax = ax;
  line->ay = ay;
  line->bx = bx;
  line->by = by;
  line->thickness = thickness;
  line->color = (ca << 24) | (cr << 16) | (cg << 8) | cb;
  line->row_first = (int32_t)row_first;
  line->row_last = (int32_t)row_last;
  double span = fabs(bx - ax) + fabs(by - ay) + thickness;
  pen_queue_work += span * (thickness + 1.0);
  if (pen_queue_len == PEN_QUEUE_MAX) {
    sb_pen_flush();
  }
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
  sb_pen_flush();
  pen_inked(0, sb_render.pen.image.height - 1);
  sb_draw_quad(&sb_render.pen, &quad, &bounds);
  pen_touched();
}
