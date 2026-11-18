#include "render.h"

#include <stdio.h>
#include <stdlib.h>

#define COLOR_TEXT 0xFF575E75u
#define COLOR_WHITE 0xFFFFFFFFu
#define COLOR_PANEL 0xFFE6F0FFu
#define COLOR_BORDER 0x26000000u
#define COLOR_ASK_BUTTON 0xFF855CD6u

// outlines
typedef struct Path {
  float *points;
  int count;
  int cap;
} Path;

static void path_add(Path *path, double x, double y) {
  if (path->count == path->cap) {
    path->cap = path->cap ? path->cap * 2 : 64;
    path->points = realloc(path->points, sizeof(float) * 2 * (size_t)path->cap);
  }
  path->points[path->count * 2] = (float)x;
  path->points[(path->count * 2) + 1] = (float)y;
  path->count++;
}

// angles in degrees, measured the way a canvas does with y pointing down
static void path_arc(Path *path, double cx, double cy, double radius, double from, double to) {
  int steps = 12;
  for (int i = 0; i <= steps; i++) {
    double angle = ((from + (((to - from) * i) / steps)) * 3.141592653589793) / 180.0;
    path_add(path, cx + (cos(angle) * radius), cy + (sin(angle) * radius));
  }
}

static void path_curve(Path *path, double x1, double y1, double x2, double y2, double x3, double y3) {
  double x0 = path->points[(path->count - 1) * 2];
  double y0 = path->points[((path->count - 1) * 2) + 1];
  int steps = 10;
  for (int i = 1; i <= steps; i++) {
    double t = (double)i / steps;
    double k = 1 - t;
    double x = (k * k * k * x0) + (3 * k * k * t * x1) + (3 * k * t * t * x2) + (t * t * t * x3);
    double y = (k * k * k * y0) + (3 * k * k * t * y1) + (3 * k * t * t * y2) + (t * t * t * y3);
    path_add(path, x, y);
  }
}

static int compare_float(const void *a, const void *b) {
  float left = *(const float *)a;
  float right = *(const float *)b;
  return (left > right) - (left < right);
}

// adds the shape to a coverage map, four slices per pixel row keep the edges smooth
static void path_fill(const Path *path, float *cover, int width, int height) {
  float *row = malloc(sizeof(float) * (size_t)width);
  float *crossings = malloc(sizeof(float) * (size_t)(path->count + 1));
  for (int y = 0; y < height; y++) {
    memset(row, 0, sizeof(float) * (size_t)width);
    bool any = false;
    for (int slice = 0; slice < 4; slice++) {
      float sy = (float)y + (((float)slice + 0.5f) / 4.0f);
      int found = 0;
      for (int i = 0; i < path->count; i++) {
        int j = (i + 1) % path->count;
        float ay = path->points[(i * 2) + 1];
        float by = path->points[(j * 2) + 1];
        if ((ay <= sy) == (by <= sy)) {
          continue;
        }
        float ax = path->points[i * 2];
        float bx = path->points[j * 2];
        crossings[found++] = ax + (((sy - ay) * (bx - ax)) / (by - ay));
      }
      qsort(crossings, (size_t)found, sizeof(float), compare_float);
      for (int i = 0; i + 1 < found; i += 2) {
        float from = crossings[i] < 0 ? 0 : crossings[i];
        float to = crossings[i + 1] > (float)width ? (float)width : crossings[i + 1];
        if (to <= from) {
          continue;
        }
        any = true;
        int first = (int)from;
        int last = (int)to;
        if (first == last) {
          row[first] += (to - from) * 0.25f;
          continue;
        }
        row[first] += ((float)(first + 1) - from) * 0.25f;
        for (int x = first + 1; x < last; x++) {
          row[x] += 0.25f;
        }
        if (last < width) {
          row[last] += (to - (float)last) * 0.25f;
        }
      }
    }
    if (!any) {
      continue;
    }
    float *out = cover + ((size_t)y * (size_t)width);
    for (int x = 0; x < width; x++) {
      float value = row[x] > 1 ? 1 : row[x];
      if (value > out[x]) {
        out[x] = value;
      }
    }
  }
  free(row);
  free(crossings);
}

static void cover_blend(SbImage *dst, const float *cover, int width, int height, int left, int top, uint32_t color) {
  for (int y = 0; y < height; y++) {
    int py = top + y;
    if (py < 0 || py >= dst->height) {
      continue;
    }
    uint32_t *row = dst->pixels + ((size_t)py * (size_t)dst->width);
    for (int x = 0; x < width; x++) {
      int px = left + x;
      float value = cover[((size_t)y * (size_t)width) + (size_t)x];
      if (px < 0 || px >= dst->width || value <= 0) {
        continue;
      }
      row[px] = sb_px_over(row[px], sb_px_scale(color, (uint32_t)((value * 256.0f) + 0.5f)));
    }
  }
}

#define BUBBLE_MAX_LINE 170.0
#define BUBBLE_MIN_WIDTH 50.0
#define BUBBLE_STROKE 4.0
#define BUBBLE_PADDING 10.0
#define BUBBLE_RADIUS 16.0
#define BUBBLE_TAIL 12.0
#define BUBBLE_FONT 14.0
#define BUBBLE_LINE 16.0

typedef struct BubbleLine {
  size_t start;
  size_t len;
} BubbleLine;

typedef struct Bubble {
  uint16_t *text;
  size_t len;
  bool think;
  bool on_right;
  uint32_t id;
  BubbleLine *lines;
  size_t line_count;
  double text_width;
  double text_height;
  double width;
  double height;
  bool laid_out;
  SbImage image;
  bool image_ready;
  bool image_right;
  int32_t image_scale;
} Bubble;

static uint32_t bubble_serial = 1;
static uint64_t bubble_changes;

static Bubble *bubble_of(SbTarget *target, bool create) {
  if (!target->bubble && create) {
    Bubble *bubble = calloc(1, sizeof(Bubble));
    bubble->on_right = true;
    target->bubble = bubble;
  }
  return (Bubble *)target->bubble;
}

static void bubble_drop_layout(Bubble *bubble) {
  free(bubble->lines);
  bubble->lines = NULL;
  bubble->line_count = 0;
  bubble->laid_out = false;
  free(bubble->image.pixels);
  bubble->image.pixels = NULL;
  bubble->image_ready = false;
}

void sb_bubble_set(SbTarget *target, SbString *text, bool think) {
  Bubble *bubble = bubble_of(target, true);
  bubble_drop_layout(bubble);
  free(bubble->text);
  bubble->len = text->len;
  bubble->text = malloc(sizeof(uint16_t) * (text->len + 1));
  memcpy(bubble->text, text->chars, sizeof(uint16_t) * text->len);
  bubble->think = think;
  bubble->id = bubble_serial++;
  bubble_changes++;
  sb_request_redraw();
}

void sb_bubble_clear(SbTarget *target) {
  Bubble *bubble = bubble_of(target, false);
  if (!bubble) {
    return;
  }
  bubble_drop_layout(bubble);
  free(bubble->text);
  if (target->disposed) {
    free(bubble);
    target->bubble = NULL;
  } else {
    bubble->text = NULL;
    bubble->len = 0;
  }
  bubble_changes++;
}

void sb_bubble_refresh(SbTarget *target) {
  (void)target;
  bubble_changes++;
}

uint32_t sb_bubble_id(SbTarget *target) {
  Bubble *bubble = bubble_of(target, false);
  return bubble ? bubble->id : 0;
}

static void bubble_push_line(Bubble *bubble, size_t start, size_t len) {
  bubble->lines = realloc(bubble->lines, sizeof(BubbleLine) * (bubble->line_count + 1));
  bubble->lines[bubble->line_count].start = start;
  bubble->lines[bubble->line_count].len = len;
  bubble->line_count++;
}

// breaks the text at spaces so no line runs wider than the bubble allows
static void bubble_layout(Bubble *bubble) {
  const uint16_t *text = bubble->text;
  size_t len = bubble->len;
  size_t line_start = 0;
  size_t at = 0;
  size_t last_space = (size_t)-1;
  while (at < len) {
    if (text[at] == '\n') {
      bubble_push_line(bubble, line_start, at - line_start);
      at++;
      line_start = at;
      last_space = (size_t)-1;
      continue;
    }
    if (text[at] == ' ') {
      last_space = at;
    }
    double width = sb_text_width(text + line_start, (at + 1) - line_start, BUBBLE_FONT);
    if (width > BUBBLE_MAX_LINE && at > line_start) {
      if (last_space != (size_t)-1 && last_space > line_start) {
        bubble_push_line(bubble, line_start, last_space - line_start);
        line_start = last_space + 1;
      } else {
        bubble_push_line(bubble, line_start, at - line_start);
        line_start = at;
      }
      last_space = (size_t)-1;
      continue;
    }
    at++;
  }
  bubble_push_line(bubble, line_start, len - line_start);

  double longest = 0;
  for (size_t i = 0; i < bubble->line_count; i++) {
    double width = sb_text_width(text + bubble->lines[i].start, bubble->lines[i].len, BUBBLE_FONT);
    longest = fmax(longest, width);
  }
  bubble->text_width = fmax(longest, BUBBLE_MIN_WIDTH) + (BUBBLE_PADDING * 2);
  bubble->text_height = (BUBBLE_LINE * (double)bubble->line_count) + (BUBBLE_PADDING * 2);
  bubble->width = bubble->text_width + BUBBLE_STROKE;
  bubble->height = bubble->text_height + BUBBLE_STROKE + BUBBLE_TAIL;
  bubble->laid_out = true;
}

static void bubble_point(Path *path, const Bubble *bubble, double scale, bool mirror, double x, double y) {
  if (mirror) {
    x = bubble->text_width - x;
  }
  path_add(path, (x + (BUBBLE_STROKE / 2.0)) * scale, (y + (BUBBLE_STROKE / 2.0)) * scale);
}

static void bubble_circle(const Bubble *bubble, float *cover, int width, int height, double scale, bool mirror, double cx, double cy, double radius) {
  Path path = {0};
  for (int i = 0; i < 24; i++) {
    double angle = (i * 2.0 * 3.141592653589793) / 24.0;
    bubble_point(&path, bubble, scale, mirror, cx + (cos(angle) * radius), cy + (sin(angle) * radius));
  }
  path_fill(&path, cover, width, height);
  free(path.points);
}

static void bubble_render(Bubble *bubble, int32_t scale_int) {
  double scale = (double)scale_int;
  bool mirror = bubble->on_right;
  int width = (int)ceil(bubble->width * scale);
  int height = (int)ceil(bubble->height * scale);
  double w = bubble->text_width;
  double h = bubble->text_height;
  double r = BUBBLE_RADIUS;

  // the outline is drawn in plain units first, then scaled and maybe mirrored
  Path plain = {0};
  path_arc(&plain, r, h - r, r, 90, 180);
  path_arc(&plain, r, r, r, 180, 270);
  path_arc(&plain, w - r, r, r, 270, 360);
  path_arc(&plain, w - r, h - r, r, 0, 90);
  double tail_x = w - r;
  if (!bubble->think) {
    path_curve(&plain, tail_x, h + 4, tail_x + 4, h + 8, tail_x + 4, h + 10);
    path_arc(&plain, tail_x + 2, h + 10, 2, 0, 90);
    path_curve(&plain, tail_x - 1, h + 12, tail_x - 11, h + 8, tail_x - 16, h);
  } else {
    path_arc(&plain, tail_x - 16, h, 4, 0, 180);
  }
  Path path = {0};
  for (int i = 0; i < plain.count; i++) {
    bubble_point(&path, bubble, scale, mirror, plain.points[i * 2], plain.points[(i * 2) + 1]);
  }
  free(plain.points);

  float *fill = calloc((size_t)width * (size_t)height, sizeof(float));
  path_fill(&path, fill, width, height);
  free(path.points);
  if (bubble->think) {
    bubble_circle(bubble, fill, width, height, scale, mirror, tail_x - 9.25, h + 7.25, 2.25);
    bubble_circle(bubble, fill, width, height, scale, mirror, tail_x - 1.5, h + 9.5, 1.5);
  }

  float *ring = calloc((size_t)width * (size_t)height, sizeof(float));
  double reach = (BUBBLE_STROKE / 2.0) * scale;
  int span = (int)ceil(reach + 0.5);
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      float best = 0;
      for (int dy = -span; dy <= span && best < 1; dy++) {
        int sy = y + dy;
        if (sy < 0 || sy >= height) {
          continue;
        }
        for (int dx = -span; dx <= span; dx++) {
          int sx = x + dx;
          if (sx < 0 || sx >= width) {
            continue;
          }
          float value = fill[((size_t)sy * (size_t)width) + (size_t)sx];
          if (value <= best) {
            continue;
          }
          double falloff = (reach + 0.5) - sqrt((double)((dx * dx) + (dy * dy)));
          falloff = falloff > 1 ? 1 : falloff;
          if (falloff <= 0) {
            continue;
          }
          float soft = value * (float)falloff;
          if (soft > best) {
            best = soft;
          }
        }
      }
      ring[((size_t)y * (size_t)width) + (size_t)x] = best;
    }
  }

  free(bubble->image.pixels);
  bubble->image.width = width;
  bubble->image.height = height;
  bubble->image.pixels = calloc((size_t)width * (size_t)height, sizeof(uint32_t));
  cover_blend(&bubble->image, ring, width, height, 0, 0, COLOR_BORDER);
  cover_blend(&bubble->image, fill, width, height, 0, 0, COLOR_WHITE);
  free(ring);
  free(fill);

  for (size_t i = 0; i < bubble->line_count; i++) {
    double x = (BUBBLE_PADDING + (BUBBLE_STROKE / 2.0)) * scale;
    double baseline = (BUBBLE_PADDING + (BUBBLE_STROKE / 2.0) + (BUBBLE_LINE * (double)i) + (0.9 * BUBBLE_FONT)) * scale;
    sb_text_draw(&bubble->image, x, baseline, bubble->text + bubble->lines[i].start, bubble->lines[i].len, BUBBLE_FONT * scale, COLOR_TEXT);
  }
  bubble->image_ready = true;
  bubble->image_right = bubble->on_right;
  bubble->image_scale = scale_int;
}

static void image_blend(SbImage *dst, const SbImage *src, int left, int top) {
  for (int y = 0; y < src->height; y++) {
    int py = top + y;
    if (py < 0 || py >= dst->height) {
      continue;
    }
    uint32_t *row = dst->pixels + ((size_t)py * (size_t)dst->width);
    const uint32_t *in = src->pixels + ((size_t)y * (size_t)src->width);
    for (int x = 0; x < src->width; x++) {
      int px = left + x;
      if (px >= 0 && px < dst->width && in[x]) {
        row[px] = sb_px_over(row[px], in[x]);
      }
    }
  }
}

static void bubble_draw(SbSurface *surface, SbTarget *target, Bubble *bubble) {
  if (!bubble->laid_out) {
    bubble_layout(bubble);
  }
  SbRect bounds;
  if (!sb_tight_bounds(target, &bounds, 8)) {
    bounds.left = target->x;
    bounds.right = target->x;
    bounds.top = target->y;
    bounds.bottom = target->y;
  }
  double half_width = (double)sb_project.stage_width / 2.0;
  double half_height = (double)sb_project.stage_height / 2.0;
  // hop to the other side of the sprite when the bubble would poke off the stage
  if (bubble->on_right && bubble->width + bounds.right > half_width && bounds.left - bubble->width > -half_width) {
    bubble->on_right = false;
  } else if (!bubble->on_right && bounds.left - bubble->width < -half_width && bubble->width + bounds.right < half_width) {
    bubble->on_right = true;
  }
  double x;
  if (bubble->on_right) {
    x = fmax(-half_width, fmin(half_width - bubble->width, bounds.right));
  } else {
    x = fmin(half_width - bubble->width, fmax(-half_width, bounds.left - bubble->width));
  }
  double y = fmin(half_height, bounds.bottom + bubble->height);
  int32_t scale = (int32_t)surface->scale;
  if (!bubble->image_ready || bubble->image_right != bubble->on_right || bubble->image_scale != scale) {
    bubble_render(bubble, scale);
  }
  int left = (int)((sb_round(x) + half_width) * surface->scale);
  int top = (int)((half_height - sb_round(y)) * surface->scale);
  image_blend(&surface->image, &bubble->image, left, top);
}

void sb_bubbles_draw(SbSurface *surface) {
  for (size_t i = 0; i < sb_rt.draw_order.len; i++) {
    SbTarget *target = sb_rt.draw_order.items[i];
    Bubble *bubble = (Bubble *)target->bubble;
    if (bubble && bubble->len > 0 && target->visible) {
      bubble_draw(surface, target, bubble);
    }
  }
}

enum {
  MONITOR_VARIABLE,
  MONITOR_LIST,
  MONITOR_REPORTER
};

enum {
  MODE_DEFAULT,
  MODE_LARGE,
  MODE_SLIDER,
  MODE_LIST
};

typedef struct Monitor {
  int32_t kind;
  int32_t sprite;
  int32_t index;
  int32_t mode;
  const SbMonitorInfo *info;
  uint16_t *label;
  size_t label_len;
  uint32_t color;
  double x;
  double y;
  double width;
  double height;
  double slider_min;
  double slider_max;
  bool discrete;
  bool visible;
  double track_x;
  double track_y;
  double track_width;
} Monitor;

static Monitor *monitors;
static size_t monitor_count;
static bool monitors_ready;
static int64_t slider_drag = -1;

static bool info_is(const SbString *text, const char *ascii) {
  size_t len = strlen(ascii);
  if (text->len != len) {
    return false;
  }
  for (size_t i = 0; i < len; i++) {
    if (text->chars[i] != (uint8_t)ascii[i]) {
      return false;
    }
  }
  return true;
}

static bool info_starts(const SbString *text, const char *ascii) {
  size_t len = strlen(ascii);
  if (text->len < len) {
    return false;
  }
  for (size_t i = 0; i < len; i++) {
    if (text->chars[i] != (uint8_t)ascii[i]) {
      return false;
    }
  }
  return true;
}

static void label_append(Monitor *monitor, const uint16_t *chars, size_t len) {
  monitor->label = realloc(monitor->label, sizeof(uint16_t) * (monitor->label_len + len + 1));
  memcpy(monitor->label + monitor->label_len, chars, sizeof(uint16_t) * len);
  monitor->label_len += len;
}

static void label_append_ascii(Monitor *monitor, const char *text) {
  size_t len = strlen(text);
  uint16_t buffer[64];
  for (size_t i = 0; i < len && i < 64; i++) {
    buffer[i] = (uint8_t)text[i];
  }
  label_append(monitor, buffer, len > 64 ? 64 : len);
}

static const char *reporter_label(const SbMonitorInfo *info) {
  const SbString *opcode = info->opcode;
  if (info_is(opcode, "motion_xposition")) {
    return "x position";
  }
  if (info_is(opcode, "motion_yposition")) {
    return "y position";
  }
  if (info_is(opcode, "motion_direction")) {
    return "direction";
  }
  if (info_is(opcode, "looks_size")) {
    return "size";
  }
  if (info_is(opcode, "looks_costumenumbername")) {
    return info_is(info->param, "name") ? "costume name" : "costume number";
  }
  if (info_is(opcode, "looks_backdropnumbername")) {
    return info_is(info->param, "name") ? "backdrop name" : "backdrop number";
  }
  if (info_is(opcode, "sound_volume")) {
    return "volume";
  }
  if (info_is(opcode, "sensing_answer")) {
    return "answer";
  }
  if (info_is(opcode, "sensing_loudness")) {
    return "loudness";
  }
  if (info_is(opcode, "sensing_timer")) {
    return "timer";
  }
  if (info_is(opcode, "sensing_username")) {
    return "username";
  }
  if (info_is(opcode, "music_getTempo")) {
    return "tempo";
  }
  if (info_is(opcode, "sensing_current")) {
    if (info_is(info->param, "YEAR")) {
      return "year";
    }
    if (info_is(info->param, "MONTH")) {
      return "month";
    }
    if (info_is(info->param, "DATE")) {
      return "date";
    }
    if (info_is(info->param, "DAYOFWEEK")) {
      return "day of week";
    }
    if (info_is(info->param, "HOUR")) {
      return "hour";
    }
    if (info_is(info->param, "MINUTE")) {
      return "minute";
    }
    return "second";
  }
  return "?";
}

static uint32_t reporter_color(const SbString *opcode) {
  if (info_starts(opcode, "motion_")) {
    return 0xFF4C97FFu;
  }
  if (info_starts(opcode, "looks_")) {
    return 0xFF9966FFu;
  }
  if (info_starts(opcode, "sound_")) {
    return 0xFFCF63CFu;
  }
  if (info_starts(opcode, "sensing_")) {
    return 0xFF5CB1D6u;
  }
  return 0xFF0FBD8Cu;
}

static Monitor *monitor_add(void) {
  monitors = realloc(monitors, sizeof(Monitor) * (monitor_count + 1));
  Monitor *monitor = &monitors[monitor_count++];
  memset(monitor, 0, sizeof(*monitor));
  return monitor;
}

static void monitors_setup(void) {
  if (monitors_ready) {
    return;
  }
  monitors_ready = true;
  for (int32_t i = 0; i < sb_project.monitor_count; i++) {
    const SbMonitorInfo *info = &sb_project.monitors[i];
    Monitor *monitor = monitor_add();
    monitor->kind = info->kind;
    monitor->sprite = info->sprite;
    monitor->index = info->index;
    monitor->mode = info->kind == MONITOR_LIST ? MODE_LIST : info->mode;
    monitor->info = info;
    monitor->x = info->x;
    monitor->y = info->y;
    monitor->width = info->width;
    monitor->height = info->height;
    monitor->slider_min = info->slider_min;
    monitor->slider_max = info->slider_max;
    monitor->discrete = info->discrete;
    monitor->visible = info->visible;
    if (info->kind == MONITOR_REPORTER) {
      const SbSpriteInfo *sprite = sb_project.sprites[info->sprite];
      bool local = info_starts(info->opcode, "motion_") || info_is(info->opcode, "looks_size") ||
        info_is(info->opcode, "looks_costumenumbername") || info_is(info->opcode, "sound_volume");
      if (local && !sprite->is_stage) {
        label_append(monitor, sprite->name->chars, sprite->name->len);
        label_append_ascii(monitor, ": ");
      }
      label_append_ascii(monitor, reporter_label(info));
      monitor->color = reporter_color(info->opcode);
    } else {
      label_append(monitor, info->label->chars, info->label->len);
      monitor->color = info->kind == MONITOR_LIST ? 0xFFFC662Cu : 0xFFFF8C1Au;
    }
  }
}

void sb_show_variable(SbTarget *self, int32_t sprite, int32_t index, bool is_list, bool visible) {
  (void)self;
  monitors_setup();
  int32_t kind = is_list ? MONITOR_LIST : MONITOR_VARIABLE;
  for (size_t i = 0; i < monitor_count; i++) {
    Monitor *monitor = &monitors[i];
    if (monitor->kind == kind && monitor->sprite == sprite && monitor->index == index) {
      if (monitor->visible != visible) {
        monitor->visible = visible;
        sb_request_redraw();
      }
      return;
    }
  }
  if (!visible) {
    return;
  }
  // never had a monitor before, so it gets a new one stacked under the others
  double y = 5;
  for (size_t i = 0; i < monitor_count; i++) {
    if (monitors[i].visible && monitors[i].x < 150) {
      double bottom = monitors[i].y + (monitors[i].mode == MODE_LIST ? fmax(monitors[i].height, 200) : 24) + 3;
      y = fmax(y, bottom);
    }
  }
  const SbSpriteInfo *info = sb_project.sprites[sprite];
  Monitor *monitor = monitor_add();
  monitor->kind = kind;
  monitor->sprite = sprite;
  monitor->index = index;
  monitor->mode = is_list ? MODE_LIST : MODE_DEFAULT;
  monitor->x = 5;
  monitor->y = y;
  monitor->slider_max = 100;
  monitor->discrete = true;
  monitor->visible = true;
  monitor->color = is_list ? 0xFFFC662Cu : 0xFFFF8C1Au;
  if (!info->is_stage) {
    label_append(monitor, info->name->chars, info->name->len);
    label_append_ascii(monitor, ": ");
  }
  const SbString *name = is_list ? info->lists[index].name : info->vars[index].name;
  label_append(monitor, name->chars, name->len);
  sb_request_redraw();
}

void sb_monitors_update(void) {
}

static SbValue reporter_value(const Monitor *monitor) {
  const SbMonitorInfo *info = monitor->info;
  const SbString *opcode = info->opcode;
  SbTarget *target = sb_rt.originals[monitor->sprite];
  if (info_is(opcode, "motion_xposition")) {
    return sb_num(sb_get_x(target));
  }
  if (info_is(opcode, "motion_yposition")) {
    return sb_num(sb_get_y(target));
  }
  if (info_is(opcode, "motion_direction")) {
    return sb_num(sb_get_direction(target));
  }
  if (info_is(opcode, "looks_size")) {
    return sb_num(sb_get_size(target));
  }
  if (info_is(opcode, "looks_costumenumbername")) {
    return info_is(info->param, "name") ? sb_str(sb_costume_name(target)) : sb_num(sb_costume_number(target));
  }
  if (info_is(opcode, "looks_backdropnumbername")) {
    return info_is(info->param, "name") ? sb_str(sb_backdrop_name()) : sb_num(sb_backdrop_number());
  }
  if (info_is(opcode, "sound_volume")) {
    return sb_num(sb_get_volume(target));
  }
  if (info_is(opcode, "sensing_answer")) {
    return sb_str(sb_answer());
  }
  if (info_is(opcode, "sensing_loudness")) {
    return sb_num(sb_loudness());
  }
  if (info_is(opcode, "sensing_timer")) {
    return sb_num(sb_timer());
  }
  if (info_is(opcode, "sensing_username")) {
    return sb_str(sb_username());
  }
  if (info_is(opcode, "music_getTempo")) {
    return sb_num(sb_music_tempo());
  }
  if (info_is(opcode, "sensing_current")) {
    static const char *names[] = {"YEAR", "MONTH", "DATE", "DAYOFWEEK", "HOUR", "MINUTE", "SECOND"};
    for (int i = 0; i < 7; i++) {
      if (info_is(info->param, names[i])) {
        return sb_num(sb_current(i));
      }
    }
  }
  return sb_num(0);
}

static SbValue monitor_value(const Monitor *monitor) {
  if (monitor->kind == MONITOR_VARIABLE) {
    return sb_rt.originals[monitor->sprite]->vars[monitor->index];
  }
  return reporter_value(monitor);
}

// numbers get trimmed to six decimals before they are shown
static SbString *display_text(SbValue value) {
  if (sb_is_num(value) && value.d == value.d && fabs(value.d) < 1e21) {
    char buffer[400];
    snprintf(buffer, sizeof(buffer), "%.6f", value.d);
    value = sb_num(strtod(buffer, NULL));
    if (value.d == 0) {
      value = sb_num(0);
    }
  }
  return sb_to_str(value);
}

static void text_centered(SbImage *dst, double center_x, double baseline, const uint16_t *chars, size_t len, double size, uint32_t color) {
  double width = sb_text_width(chars, len, size);
  sb_text_draw(dst, center_x - (width / 2.0), baseline, chars, len, size, color);
}

// cuts text short so it fits
static size_t fit_chars(const uint16_t *chars, size_t len, double size, double room) {
  while (len > 0 && sb_text_width(chars, len, size) > room) {
    len--;
  }
  return len;
}

static void panel(SbImage *dst, double x, double y, double width, double height, double radius, double k, uint32_t fill) {
  sb_fill_round_rect(dst, (x - 1) * k, (y - 1) * k, (width + 2) * k, (height + 2) * k, (radius + 1) * k, COLOR_BORDER);
  sb_fill_round_rect(dst, x * k, y * k, width * k, height * k, radius * k, fill);
}

static void monitor_draw_value(SbSurface *surface, Monitor *monitor) {
  SbImage *dst = &surface->image;
  double k = surface->scale;
  SbString *text = display_text(monitor_value(monitor));
  if (monitor->mode == MODE_LARGE) {
    double value_width = fmax(48, sb_text_width(text->chars, text->len, 16) + 10);
    sb_fill_round_rect(dst, monitor->x * k, monitor->y * k, value_width * k, 23 * k, 4 * k, monitor->color);
    text_centered(dst, (monitor->x + (value_width / 2.0)) * k, (monitor->y + 17) * k, text->chars, text->len, 16 * k, COLOR_WHITE);
    return;
  }
  double label_width = sb_text_width(monitor->label, monitor->label_len, 12);
  double value_width = fmax(40, sb_text_width(text->chars, text->len, 12) + 6);
  double width = label_width + value_width + 23;
  double height = monitor->mode == MODE_SLIDER ? 39 : 20;
  panel(dst, monitor->x, monitor->y, width, height, 4, k, COLOR_PANEL);
  sb_text_draw(dst, (monitor->x + 8) * k, (monitor->y + 14.5) * k, monitor->label, monitor->label_len, 12 * k, COLOR_TEXT);
  double value_x = monitor->x + label_width + 15;
  sb_fill_round_rect(dst, value_x * k, (monitor->y + 3) * k, value_width * k, 14 * k, 4 * k, monitor->color);
  text_centered(dst, (value_x + (value_width / 2.0)) * k, (monitor->y + 14.5) * k, text->chars, text->len, 12 * k, COLOR_WHITE);
  if (monitor->mode != MODE_SLIDER) {
    return;
  }
  monitor->track_x = monitor->x + 10;
  monitor->track_y = monitor->y + 26;
  monitor->track_width = width - 20;
  double value = sb_to_num(monitor_value(monitor));
  double range = monitor->slider_max - monitor->slider_min;
  double fraction = range != 0 ? (value - monitor->slider_min) / range : 0;
  fraction = fraction < 0 ? 0 : (fraction > 1 ? 1 : fraction);
  sb_fill_round_rect(dst, monitor->track_x * k, monitor->track_y * k, monitor->track_width * k, 5 * k, 2.5 * k, 0xFFC4CCD9u);
  sb_fill_round_rect(dst, monitor->track_x * k, monitor->track_y * k, monitor->track_width * fraction * k, 5 * k, 2.5 * k, 0xFF4C97FFu);
  double knob_x = monitor->track_x + (monitor->track_width * fraction);
  sb_fill_round_rect(dst, (knob_x - 7) * k, (monitor->track_y - 4.5) * k, 14 * k, 14 * k, 7 * k, 0xFF4C97FFu);
}

static void monitor_draw_list(SbSurface *surface, const Monitor *monitor) {
  SbImage *dst = &surface->image;
  double k = surface->scale;
  double width = monitor->width > 0 ? monitor->width : 100;
  double height = monitor->height > 0 ? monitor->height : 200;
  const SbList *list = &sb_rt.originals[monitor->sprite]->lists[monitor->index];
  panel(dst, monitor->x, monitor->y, width, height, 4, k, COLOR_PANEL);
  sb_fill_round_rect(dst, monitor->x * k, monitor->y * k, width * k, 24 * k, 4 * k, COLOR_WHITE);
  size_t label_len = fit_chars(monitor->label, monitor->label_len, 12, width - 8);
  text_centered(dst, (monitor->x + (width / 2.0)) * k, (monitor->y + 16) * k, monitor->label, label_len, 12 * k, COLOR_TEXT);

  double row_y = monitor->y + 26;
  double body_bottom = monitor->y + height - 24;
  if (list->len == 0) {
    static const uint16_t empty[] = {'(', 'e', 'm', 'p', 't', 'y', ')'};
    text_centered(dst, (monitor->x + (width / 2.0)) * k, (row_y + 16) * k, empty, 7, 12 * k, COLOR_TEXT);
  }
  for (size_t i = 0; i < list->len && row_y + 22 <= body_bottom; i++) {
    char number[24];
    int digits = snprintf(number, sizeof(number), "%zu", i + 1);
    uint16_t wide[24];
    for (int d = 0; d < digits; d++) {
      wide[d] = (uint8_t)number[d];
    }
    double number_width = fmax(14, sb_text_width(wide, (size_t)digits, 12));
    text_centered(dst, (monitor->x + 4 + (number_width / 2.0)) * k, (row_y + 15) * k, wide, (size_t)digits, 12 * k, COLOR_TEXT);
    double box_x = monitor->x + 8 + number_width;
    double box_width = (monitor->x + width - 5) - box_x;
    sb_fill_round_rect(dst, box_x * k, row_y * k, box_width * k, 22 * k, 3 * k, monitor->color);
    SbString *text = display_text(list->items[i]);
    size_t shown = fit_chars(text->chars, text->len, 12, box_width - 8);
    sb_text_draw(dst, (box_x + 4) * k, (row_y + 15) * k, text->chars, shown, 12 * k, COLOR_WHITE);
    row_y += 24;
  }

  sb_fill_round_rect(dst, monitor->x * k, body_bottom * k, width * k, 24 * k, 4 * k, COLOR_WHITE);
  char footer[48];
  int footer_len = snprintf(footer, sizeof(footer), "length %zu", list->len);
  uint16_t wide[48];
  for (int i = 0; i < footer_len; i++) {
    wide[i] = (uint8_t)footer[i];
  }
  text_centered(dst, (monitor->x + (width / 2.0)) * k, (body_bottom + 16) * k, wide, (size_t)footer_len, 12 * k, COLOR_TEXT);
}

typedef struct AskEntry {
  int64_t handle;
  SbTarget *target;
  uint16_t *question;
  size_t question_len;
  bool was_visible;
  bool was_stage;
} AskEntry;

#define ASK_MAX_TEXT 1024

static AskEntry *ask_queue;
static size_t ask_len;
static int64_t ask_next_handle = 1;
static uint16_t ask_text[ASK_MAX_TEXT];
static size_t ask_text_len;
static uint64_t ask_changes;

static bool ask_in_box(const AskEntry *entry) {
  return !(entry->was_visible && !entry->was_stage);
}

static void ask_show_next(void) {
  ask_text_len = 0;
  ask_changes++;
  if (ask_len == 0) {
    return;
  }
  AskEntry *entry = &ask_queue[0];
  if (!ask_in_box(entry)) {
    // the sprite says its question!
    SbString *question = sb_str_new(entry->question, entry->question_len);
    sb_bubble_set(entry->target, question, false);
  }
  sb_request_redraw();
}

static void ask_remove(size_t index) {
  free(ask_queue[index].question);
  memmove(&ask_queue[index], &ask_queue[index + 1], sizeof(AskEntry) * (ask_len - index - 1));
  ask_len--;
}

static void ask_submit(void) {
  if (ask_len == 0) {
    return;
  }
  sb_set_answer(sb_str_new(ask_text, ask_text_len));
  AskEntry entry = ask_queue[0];
  if (!ask_in_box(&entry) && !entry.target->disposed) {
    sb_bubble_set(entry.target, &sb_str_empty, false);
  }
  ask_remove(0);
  ask_show_next();
}

void sb_ask(SbTarget *self, SbValue question, bool warp) {
  SbString *text = sb_to_str(question);
  if (sb_rt.headless) {
    // project is running headless, so the answer is simply nothing
    sb_set_answer(&sb_str_empty);
    sb_promise_wait(SB_WAIT_NONE, 0, 0, warp);
    return;
  }
  ask_queue = realloc(ask_queue, sizeof(AskEntry) * (ask_len + 1));
  AskEntry *entry = &ask_queue[ask_len];
  entry->handle = ask_next_handle++;
  entry->target = self;
  entry->question_len = text->len;
  entry->question = malloc(sizeof(uint16_t) * (text->len + 1));
  memcpy(entry->question, text->chars, sizeof(uint16_t) * text->len);
  entry->was_visible = self->visible;
  entry->was_stage = self->is_stage;
  int64_t handle = entry->handle;
  ask_len++;
  if (ask_len == 1) {
    ask_show_next();
  }
  sb_promise_wait(SB_WAIT_ASK, 0, handle, warp);
}

bool sb_ask_answered(int64_t handle) {
  for (size_t i = 0; i < ask_len; i++) {
    if (ask_queue[i].handle == handle) {
      return false;
    }
  }
  return true;
}

void sb_ask_cancel_all(void) {
  while (ask_len > 0) {
    ask_remove(ask_len - 1);
  }
  ask_text_len = 0;
  ask_changes++;
}

void sb_ask_cancel_target(SbTarget *target) {
  bool was_current = ask_len > 0 && ask_queue[0].target == target;
  for (size_t i = ask_len; i > 0; i--) {
    if (ask_queue[i - 1].target == target) {
      ask_remove(i - 1);
    }
  }
  if (was_current) {
    ask_show_next();
  }
}

static void ask_layout(double *x, double *y, double *width, double *height, double *input_y) {
  bool with_question = ask_len > 0 && ask_in_box(&ask_queue[0]) && ask_queue[0].question_len > 0;
  *width = (double)sb_project.stage_width - 15;
  *height = with_question ? 78 : 56;
  *x = 7.5;
  *y = (double)sb_project.stage_height - 7.5 - *height;
  *input_y = *y + *height - 44;
}

static void ask_draw(SbSurface *surface) {
  SbImage *dst = &surface->image;
  double k = surface->scale;
  double x;
  double y;
  double width;
  double height;
  double input_y;
  ask_layout(&x, &y, &width, &height, &input_y);
  sb_fill_round_rect(dst, (x - 2) * k, (y - 2) * k, (width + 4) * k, (height + 4) * k, 10 * k, COLOR_BORDER);
  sb_fill_round_rect(dst, x * k, y * k, width * k, height * k, 8 * k, COLOR_WHITE);
  const AskEntry *entry = &ask_queue[0];
  if (ask_in_box(entry) && entry->question_len > 0) {
    size_t shown = fit_chars(entry->question, entry->question_len, 12, width - 24);
    sb_text_draw(dst, (x + 12) * k, (y + 24) * k, entry->question, shown, 12 * k, COLOR_TEXT);
  }
  double input_x = x + 12;
  double input_width = width - 24;
  sb_fill_round_rect(dst, (input_x - 1) * k, (input_y - 1) * k, (input_width + 2) * k, 34 * k, 17 * k, COLOR_BORDER);
  sb_fill_round_rect(dst, input_x * k, input_y * k, input_width * k, 32 * k, 16 * k, COLOR_WHITE);

  // show the tail end when someone types more than fits
  size_t start = 0;
  double room = input_width - 56;
  while (start < ask_text_len && sb_text_width(ask_text + start, ask_text_len - start, 13) > room) {
    start++;
  }
  double text_x = input_x + 14;
  sb_text_draw(dst, text_x * k, (input_y + 20.5) * k, ask_text + start, ask_text_len - start, 13 * k, COLOR_TEXT);
  double caret_x = text_x + sb_text_width(ask_text + start, ask_text_len - start, 13) + 1;
  sb_fill_round_rect(dst, caret_x * k, (input_y + 8) * k, 1 * k, 16 * k, 0, COLOR_TEXT);

  double button_x = input_x + input_width - 16;
  double button_y = input_y + 16;
  sb_fill_round_rect(dst, (button_x - 13) * k, (button_y - 13) * k, 26 * k, 26 * k, 13 * k, COLOR_ASK_BUTTON);
  // put a little check mark
  Path check = {0};
  static const double shape[][2] = {{-6, 0}, {-4, -2}, {-1.5, 0.8}, {4.2, -4.6}, {6.2, -2.6}, {-1.5, 4.8}};
  int box = (int)ceil(16 * k);
  int box_left = (int)floor((button_x - 8) * k);
  int box_top = (int)floor((button_y - 8) * k);
  for (int i = 0; i < 6; i++) {
    path_add(&check, ((button_x + shape[i][0]) * k) - box_left, ((button_y + shape[i][1]) * k) - box_top);
  }
  float *cover = calloc((size_t)box * (size_t)box, sizeof(float));
  path_fill(&check, cover, box, box);
  cover_blend(dst, cover, box, box, box_left, box_top, COLOR_WHITE);
  free(cover);
  free(check.points);
}

void sb_overlay_draw(SbSurface *surface) {
  monitors_setup();
  for (size_t i = 0; i < monitor_count; i++) {
    Monitor *monitor = &monitors[i];
    if (!monitor->visible) {
      continue;
    }
    if (monitor->mode == MODE_LIST) {
      monitor_draw_list(surface, monitor);
    } else {
      monitor_draw_value(surface, monitor);
    }
  }
  if (ask_len > 0) {
    ask_draw(surface);
  }
}

static uint64_t mix(uint64_t hash, uint64_t value) {
  return (hash ^ value) * 1099511628211ull;
}

static uint64_t mix_value(uint64_t hash, SbValue value) {
  if (sb_is_str(value)) {
    const SbString *text = sb_as_str(value);
    hash = mix(hash, text->len);
    for (size_t i = 0; i < text->len && i < 64; i++) {
      hash = mix(hash, text->chars[i]);
    }
    return hash;
  }
  return mix(hash, sb_bits(value));
}

uint64_t sb_overlay_hash(void) {
  monitors_setup();
  uint64_t hash = mix(bubble_changes, ask_changes);
  hash = mix(hash, ask_text_len);
  for (size_t i = 0; i < monitor_count; i++) {
    const Monitor *monitor = &monitors[i];
    if (!monitor->visible) {
      continue;
    }
    hash = mix(hash, i + 1);
    if (monitor->mode == MODE_LIST) {
      const SbList *list = &sb_rt.originals[monitor->sprite]->lists[monitor->index];
      hash = mix(hash, list->len);
      for (size_t item = 0; item < list->len && item < 32; item++) {
        hash = mix_value(hash, list->items[item]);
      }
    } else {
      hash = mix_value(hash, monitor_value(monitor));
    }
  }
  return hash;
}

static void slider_set(Monitor *monitor, double x) {
  double fraction = monitor->track_width > 0 ? (x - monitor->track_x) / monitor->track_width : 0;
  fraction = fraction < 0 ? 0 : (fraction > 1 ? 1 : fraction);
  double value = monitor->slider_min + (fraction * (monitor->slider_max - monitor->slider_min));
  value = monitor->discrete ? sb_round(value) : sb_round(value * 100.0) / 100.0;
  sb_rt.originals[monitor->sprite]->vars[monitor->index] = sb_num(value);
}

bool sb_overlay_mouse(double x, double y, int button_change) {
  if (slider_drag >= 0) {
    slider_set(&monitors[slider_drag], x);
    if (button_change < 0) {
      slider_drag = -1;
    }
    return true;
  }
  if (button_change <= 0) {
    return false;
  }
  if (ask_len > 0) {
    double box_x;
    double box_y;
    double width;
    double height;
    double input_y;
    ask_layout(&box_x, &box_y, &width, &height, &input_y);
    if (x >= box_x && x <= box_x + width && y >= box_y && y <= box_y + height) {
      double button_x = box_x + width - 28;
      if (fabs(x - button_x) <= 14 && fabs(y - (input_y + 16)) <= 14) {
        ask_submit();
      }
      return true;
    }
  }
  for (size_t i = 0; i < monitor_count; i++) {
    Monitor *monitor = &monitors[i];
    if (!monitor->visible || monitor->mode != MODE_SLIDER || monitor->kind != MONITOR_VARIABLE) {
      continue;
    }
    if (x >= monitor->track_x - 8 && x <= monitor->track_x + monitor->track_width + 8 && fabs(y - (monitor->track_y + 2.5)) <= 9) {
      slider_drag = (int64_t)i;
      slider_set(monitor, x);
      return true;
    }
  }
  return false;
}

// typing goes into the ask box while it is open
bool sb_overlay_key(uint32_t key, uint32_t codepoint) {
  if (ask_len == 0) {
    return false;
  }
  if (key == SB_KEY_ENTER) {
    ask_submit();
    return true;
  }
  if (key == SB_KEY_BACKSPACE) {
    if (ask_text_len > 0) {
      ask_text_len--;
      // never leave half of a surrogate pair behind
      if (ask_text_len > 0 && ask_text[ask_text_len] >= 0xDC00 && ask_text[ask_text_len] <= 0xDFFF) {
        ask_text_len--;
      }
      ask_changes++;
    }
    return true;
  }
  if (codepoint >= 32 && codepoint != 127 && ask_text_len + 2 < ASK_MAX_TEXT) {
    if (codepoint >= 0x10000) {
      uint32_t rest = codepoint - 0x10000;
      ask_text[ask_text_len++] = (uint16_t)(0xD800 + (rest >> 10));
      ask_text[ask_text_len++] = (uint16_t)(0xDC00 + (rest & 0x3FF));
    } else {
      ask_text[ask_text_len++] = (uint16_t)codepoint;
    }
    ask_changes++;
  }
  return true;
}
