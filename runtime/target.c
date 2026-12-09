#include "sb_internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

SbTarget *sb_stage;
SbInput sb_input;

static SbString *answer_text = &sb_str_empty;

static const uint16_t chars_mouse[] = {'_', 'm', 'o', 'u', 's', 'e', '_'};
static const uint16_t chars_random[] = {'_', 'r', 'a', 'n', 'd', 'o', 'm', '_'};
static const uint16_t chars_stage[] = {'_', 's', 't', 'a', 'g', 'e', '_'};
static const uint16_t chars_myself[] = {'_', 'm', 'y', 's', 'e', 'l', 'f', '_'};
static const uint16_t chars_edge[] = {'_', 'e', 'd', 'g', 'e', '_'};

static SbString str_mouse = {7, SB_STR_STATIC, 0.0, chars_mouse};
static SbString str_random = {8, SB_STR_STATIC, 0.0, chars_random};
static SbString str_stage = {7, SB_STR_STATIC, 0.0, chars_stage};
static SbString str_myself = {8, SB_STR_STATIC, 0.0, chars_myself};
static SbString str_edge = {6, SB_STR_STATIC, 0.0, chars_edge};

static bool value_is(SbValue value, const SbString *name) {
  return sb_is_str(value) && sb_str_eq_exact(sb_as_str(value), name);
}

bool sb_value_is_edge(SbValue value) {
  return value_is(value, &str_edge);
}

bool sb_value_is_mouse(SbValue value) {
  return value_is(value, &str_mouse);
}

void sb_target_list_push(SbTargetList *list, SbTarget *target) {
  if (list->len == list->cap) {
    list->cap = list->cap ? list->cap * 2 : 16;
    list->items = realloc(list->items, list->cap * sizeof(SbTarget *));
  }
  list->items[list->len++] = target;
}

int64_t sb_target_list_index(const SbTargetList *list, const SbTarget *target) {
  for (size_t i = 0; i < list->len; i++) {
    if (list->items[i] == target) {
      return (int64_t)i;
    }
  }
  return -1;
}

static void list_insert(SbTargetList *list, size_t index, SbTarget *target) {
  sb_target_list_push(list, target);
  memmove(list->items + index + 1, list->items + index, (list->len - 1 - index) * sizeof(SbTarget *));
  list->items[index] = target;
}

void sb_target_list_remove(SbTargetList *list, SbTarget *target) {
  int64_t index = sb_target_list_index(list, target);
  if (index < 0) {
    return;
  }
  memmove(list->items + index, list->items + index + 1, (list->len - (size_t)index - 1) * sizeof(SbTarget *));
  list->len--;
}

// javascript splice clamps indexes, so we do too
static size_t clamp_index(double index, size_t len) {
  if (index != index || index <= 0) {
    return 0;
  }
  if (index >= (double)len) {
    return len;
  }
  return (size_t)index;
}

static SbTarget *target_alloc(const SbSpriteInfo *sprite) {
  size_t vars_size = (size_t)sprite->var_count * sizeof(SbValue);
  size_t lists_size = (size_t)sprite->list_count * sizeof(SbList);
  size_t slots_size = (size_t)sprite->script_count * sizeof(SbThreadRef);
  size_t edge_size = (size_t)sprite->script_count;
  char *memory = calloc(1, sizeof(SbTarget) + vars_size + lists_size + slots_size + edge_size + 8);
  SbTarget *target = (SbTarget *)memory;
  memory += sizeof(SbTarget);
  target->vars = (SbValue *)memory;
  memory += vars_size;
  target->lists = (SbList *)memory;
  memory += lists_size;
  target->script_threads = memory;
  memory += slots_size;
  target->edge_state = (uint8_t *)memory;
  target->sprite = sprite;
  target->size = 100;
  target->fence_costume = -1;
  target->reach_costume = -1;
  target->move_direction = NAN;
  target->turn_direction = NAN;
  target->id = ++sb_rt.next_target_id;
  target->is_stage = sprite->is_stage;
  return target;
}

static void pen_defaults(SbPenState *pen) {
  pen->down = false;
  pen->color = 66.66;
  pen->saturation = 100;
  pen->brightness = 100;
  pen->transparency = 0;
  pen->shade = 50;
  pen->diameter = 1;
  pen->rgba[0] = 0;
  pen->rgba[1] = 0;
  pen->rgba[2] = 1;
  pen->rgba[3] = 1;
}

static SbValue const_value(const SbConst *constant) {
  if (constant->str == &sb_const_true) {
    return sb_bool(true);
  }
  if (constant->str == &sb_const_false) {
    return sb_bool(false);
  }
  if (constant->str) {
    return sb_str(constant->str);
  }
  return sb_num(constant->num);
}

void sb_targets_init(void) {
  int32_t count = sb_project.sprite_count;
  sb_rt.originals = calloc((size_t)count, sizeof(SbTarget *));
  for (int32_t i = 0; i < count; i++) {
    const SbSpriteInfo *sprite = sb_project.sprites[i];
    SbTarget *target = target_alloc(sprite);
    target->original = target;
    target->is_original = true;
    target->visible = sprite->visible;
    target->draggable = sprite->draggable;
    target->x = sprite->x;
    target->y = sprite->y;
    target->direction = sprite->direction;
    target->size = sprite->size;
    target->volume = sprite->volume;
    target->current_costume = sprite->current_costume;
    target->rotation_style = (uint8_t)sprite->rotation_style;
    target->tempo = sprite->tempo;
    target->video_transparency = sprite->video_transparency;
    pen_defaults(&target->pen);
    // originals keep their data where compiled code can reach it directly
    if (sprite->static_vars) {
      target->vars = sprite->static_vars;
      target->lists = sprite->static_lists;
    }
    for (int32_t v = 0; v < sprite->var_count; v++) {
      target->vars[v] = const_value(&sprite->vars[v].initial);
    }
    for (int32_t l = 0; l < sprite->list_count; l++) {
      const SbListInfo *info = &sprite->lists[l];
      SbList *list = &target->lists[l];
      if (!info->initial_len) {
        continue;
      }
      sb_list_grow(list, info->initial_len);
      for (uint32_t j = 0; j < info->initial_len; j++) {
        list->items[j] = info->initial_nums ? sb_num(info->initial_nums[j]) : const_value(&info->initial[j]);
      }
      list->len = info->initial_len;
    }
    sb_rt.originals[i] = target;
    sb_target_list_push(&sb_rt.targets, target);
    if (sprite->is_stage) {
      sb_stage = target;
    }
  }

  // execution and drawing both follow the saved layer order
  for (int32_t order = 0; order < count; order++) {
    for (int32_t i = 0; i < count; i++) {
      SbTarget *target = sb_rt.originals[i];
      if (target->sprite->layer_order == order) {
        sb_target_list_push(&sb_rt.executable, target);
        if (!target->is_stage) {
          sb_target_list_push(&sb_rt.draw_order, target);
        }
      }
    }
  }
  for (int32_t i = 0; i < count; i++) {
    sb_render_target_created(sb_rt.originals[i]);
  }
}

SbTarget *sb_target_by_name(const SbString *name) {
  for (size_t i = 0; i < sb_rt.targets.len; i++) {
    SbTarget *target = sb_rt.targets.items[i];
    if (!target->is_stage && sb_str_eq_exact(target->sprite->name, name)) {
      return target;
    }
  }
  return NULL;
}

// "_stage_" or a sprite name, like most sensing blocks accept
static SbTarget *target_or_stage(SbValue object) {
  SbString *name = sb_to_str(object);
  if (sb_str_eq_exact(name, &str_stage)) {
    return sb_stage;
  }
  return sb_target_by_name(name);
}

void sb_move_executable(SbTarget *target, double delta) {
  SbTargetList *list = &sb_rt.executable;
  int64_t old_index = sb_target_list_index(list, target);
  if (old_index < 0) {
    return;
  }
  sb_target_list_remove(list, target);
  double new_index = (double)old_index + delta;
  if (new_index > (double)list->len) {
    new_index = (double)list->len;
  }
  if (new_index <= 0 || new_index != new_index) {
    if (list->len > 0 && list->items[0]->is_stage) {
      new_index = 1;
    } else {
      new_index = 0;
    }
  }
  list_insert(list, clamp_index(new_index, list->len), target);
}

// moves a sprite in the drawing order, returns where it ended up
static int64_t set_draw_order(SbTarget *target, double order, bool relative) {
  SbTargetList *list = &sb_rt.draw_order;
  int64_t old_index = sb_target_list_index(list, target);
  if (old_index < 0) {
    return -1;
  }
  if (order == 0 && relative) {
    return old_index;
  }
  size_t end = list->len;
  sb_target_list_remove(list, target);
  double new_index = order;
  if (relative) {
    new_index += (double)old_index;
  }
  if (new_index < 0 || new_index != new_index) {
    new_index = 0;
  }
  if (new_index > (double)end) {
    new_index = (double)end;
  }
  size_t index = clamp_index(new_index, list->len);
  list_insert(list, index, target);
  sb_rt.screen_dirty = true;
  return (int64_t)index;
}

void sb_target_dispose(SbTarget *target) {
  if (target->disposed) {
    return;
  }
  target->disposed = true;
  sb_rt.clone_count--;
  sb_stop_for_target(target, NULL);
  sb_target_list_remove(&sb_rt.executable, target);
  sb_target_list_remove(&sb_rt.draw_order, target);
  sb_target_list_remove(&sb_rt.targets, target);
  sb_bubble_clear(target);
  sb_audio_stop_target(target);
  sb_input_forget(target);
  sb_render_target_disposed(target);
  if (target->visible) {
    sb_request_redraw();
  }
  sb_target_list_push(&sb_rt.dead_targets, target);
}

void sb_targets_free_dead(void) {
  SbTargetList *dead = &sb_rt.dead_targets;
  size_t kept = 0;
  for (size_t i = 0; i < dead->len; i++) {
    SbTarget *target = dead->items[i];
    if (target->thread_refs > 0) {
      // some thread still points here, try again later
      dead->items[kept++] = target;
      continue;
    }
    for (int32_t l = 0; l < target->sprite->list_count; l++) {
      free(target->lists[l].items);
    }
    free(target);
  }
  dead->len = kept;
}

void sb_create_clone_of_self(SbTarget *self) {
  if (self->is_stage || self->disposed) {
    return;
  }
  if (sb_rt.clone_count >= sb_project.max_clones) {
    return;
  }
  sb_rt.clone_count++;
  const SbSpriteInfo *sprite = self->sprite;
  SbTarget *clone = target_alloc(sprite);
  clone->original = self->original;
  clone->is_original = false;
  clone->x = self->x;
  clone->y = self->y;
  clone->direction = self->direction;
  clone->draggable = self->draggable;
  clone->visible = self->visible;
  clone->size = self->size;
  clone->current_costume = self->current_costume;
  clone->rotation_style = self->rotation_style;
  clone->volume = self->volume;
  memcpy(clone->effects, self->effects, sizeof(self->effects));
  clone->effect_mask = self->effect_mask;
  clone->pen = self->pen;
  clone->sound_pitch = self->sound_pitch;
  clone->sound_pan = self->sound_pan;
  memcpy(clone->vars, self->vars, (size_t)sprite->var_count * sizeof(SbValue));
  for (int32_t l = 0; l < sprite->list_count; l++) {
    sb_list_copy(&clone->lists[l], &self->lists[l]);
  }
  memcpy(clone->edge_state, self->edge_state, (size_t)sprite->script_count);
  sb_render_target_created(clone);

  // hats first, then the clone slides in right behind whoever made it
  sb_target_list_push(&sb_rt.draw_order, clone);
  sb_start_hats(SB_HAT_CLONE, 0, clone, NULL);
  sb_target_list_push(&sb_rt.targets, clone);
  sb_target_list_push(&sb_rt.executable, clone);
  int64_t other_layer = sb_target_list_index(&sb_rt.draw_order, self);
  set_draw_order(clone, (double)other_layer, false);
  int64_t position = sb_target_list_index(&sb_rt.executable, self);
  int64_t current = sb_target_list_index(&sb_rt.executable, clone);
  sb_move_executable(clone, (double)(position - current));
  if (clone->visible) {
    sb_request_redraw();
  }
}

void sb_create_clone(SbTarget *self, SbValue of) {
  SbString *name = sb_to_str(of);
  SbTarget *source;
  if (sb_str_eq_exact(name, &str_myself)) {
    source = self;
  } else {
    source = sb_target_by_name(name);
  }
  if (source) {
    sb_create_clone_of_self(source);
  }
}

void sb_delete_this_clone(SbTarget *self) {
  if (self->is_original) {
    return;
  }
  sb_target_dispose(self);
  sb_thread_exit();
}

void sb_targets_on_stop_all(void) {
  // clones vanish, originals just lose their effects
  size_t i = 0;
  while (i < sb_rt.targets.len) {
    SbTarget *target = sb_rt.targets.items[i];
    sb_clear_effects(target);
    sb_bubble_clear(target);
    if (!target->is_original) {
      sb_target_dispose(target);
    } else {
      i++;
    }
  }
  sb_stop_all_sounds();
  sb_ask_cancel_all();
}

void sb_targets_on_green_flag(void) {
  for (size_t i = 0; i < sb_rt.targets.len; i++) {
    SbTarget *target = sb_rt.targets.items[i];
    memset(target->edge_state, 0, (size_t)target->sprite->script_count);
    sb_clear_effects(target);
  }
}

static void target_changed(SbTarget *self) {
  self->transform_dirty = true;
  if (self->visible) {
    sb_request_redraw();
  }
}

void sb_set_xy(SbTarget *self, double x, double y) {
  if (self->is_stage) {
    return;
  }
  if (sb_project.fencing) {
    sb_render_fence(self, &x, &y);
  }
  double old_x = self->x;
  double old_y = self->y;
  self->x = x;
  self->y = y;
  if (self->pen.down) {
    sb_pen_line(self, old_x, old_y, x, y);
  }
  target_changed(self);
}

// used while someone drags a sprite around, the pen stays out of it
void sb_set_xy_forced(SbTarget *self, double x, double y) {
  if (self->is_stage) {
    return;
  }
  if (sb_project.fencing) {
    sb_render_fence(self, &x, &y);
  }
  self->x = x;
  self->y = y;
  target_changed(self);
}

void sb_set_direction(SbTarget *self, double direction) {
  if (self->is_stage) {
    return;
  }
  if (direction - direction != 0) {
    return;
  }
  // wrap into -179 to 180 the same way scratch does
  double range = 360.0;
  self->direction = direction - (floor((direction + 179.0) / range) * range);
  target_changed(self);
}

void sb_turn(SbTarget *self, double degrees) {
  sb_set_direction(self, self->direction + degrees);
}

void sb_turn_left(SbTarget *self, double degrees) {
  sb_set_direction(self, self->direction - degrees);
}

void sb_set_x(SbTarget *self, double x) {
  sb_set_xy(self, x, self->y);
}

void sb_set_y(SbTarget *self, double y) {
  sb_set_xy(self, self->x, y);
}

void sb_change_x(SbTarget *self, double dx) {
  sb_set_xy(self, self->x + dx, self->y);
}

void sb_change_y(SbTarget *self, double dy) {
  sb_set_xy(self, self->x, self->y + dy);
}

double sb_get_direction(SbTarget *self) {
  return self->direction;
}

void sb_move_steps(SbTarget *self, double steps) {
  if (self->move_direction != self->direction) {
    double radians = (3.141592653589793 * (90.0 - self->direction)) / 180.0;
    self->move_cos = cos(radians);
    self->move_sin = sin(radians);
    self->move_direction = self->direction;
  }
  double dx = steps * self->move_cos;
  double dy = steps * self->move_sin;
  sb_set_xy(self, self->x + dx, self->y + dy);
}

static bool target_xy(SbValue to, double *x, double *y) {
  SbString *name = sb_to_str(to);
  if (sb_str_eq_exact(name, &str_mouse)) {
    *x = sb_mouse_x();
    *y = sb_mouse_y();
    return true;
  }
  if (sb_str_eq_exact(name, &str_random)) {
    *x = sb_round((double)sb_project.stage_width * (sb_random_unit() - 0.5));
    *y = sb_round((double)sb_project.stage_height * (sb_random_unit() - 0.5));
    return true;
  }
  SbTarget *target = sb_target_by_name(name);
  if (!target) {
    return false;
  }
  *x = target->x;
  *y = target->y;
  return true;
}

void sb_goto(SbTarget *self, SbValue to) {
  double x;
  double y;
  if (target_xy(to, &x, &y)) {
    sb_set_xy(self, x, y);
  }
}

void sb_point_towards(SbTarget *self, SbValue towards) {
  SbString *name = sb_to_str(towards);
  double x;
  double y;
  if (sb_str_eq_exact(name, &str_mouse)) {
    x = sb_mouse_x();
    y = sb_mouse_y();
  } else if (sb_str_eq_exact(name, &str_random)) {
    sb_set_direction(self, sb_round(sb_random_unit() * 360.0) - 180.0);
    return;
  } else {
    SbTarget *target = sb_target_by_name(name);
    if (!target) {
      return;
    }
    x = target->x;
    y = target->y;
  }
  double dx = x - self->x;
  double dy = y - self->y;
  double direction = 90.0 - (atan2(dy, dx) * 180.0) / 3.141592653589793;
  sb_set_direction(self, direction);
}

void sb_glide(SbTarget *self, double seconds, double end_x, double end_y, bool warp) {
  double start = sb_clock_ms();
  double start_x = self->x;
  double start_y = self->y;
  if (seconds <= 0) {
    sb_set_xy(self, end_x, end_y);
    return;
  }
  for (;;) {
    if (warp) {
      sb_warp_wait();
    } else {
      sb_yield();
    }
    double elapsed = sb_clock_ms() - start;
    if (elapsed < seconds * 1000.0) {
      double frac = elapsed / (seconds * 1000.0);
      double dx = frac * (end_x - start_x);
      double dy = frac * (end_y - start_y);
      sb_set_xy(self, start_x + dx, start_y + dy);
    } else {
      sb_set_xy(self, end_x, end_y);
      return;
    }
  }
}

void sb_glide_to(SbTarget *self, double seconds, SbValue to, bool warp) {
  double x;
  double y;
  if (target_xy(to, &x, &y)) {
    sb_glide(self, seconds, x, y, warp);
  }
}

void sb_set_rotation_style(SbTarget *self, int style) {
  self->rotation_style = (uint8_t)style;
  target_changed(self);
}

void sb_bounce_on_edge(SbTarget *self) {
  double left;
  double right;
  double top;
  double bottom;
  if (!sb_render_bounds(self, &left, &right, &top, &bottom)) {
    return;
  }
  double stage_width = (double)sb_project.stage_width;
  double stage_height = (double)sb_project.stage_height;
  // how far past each edge the sprite pokes
  double dist_left = fmax(0, (stage_width / 2) + left);
  double dist_top = fmax(0, (stage_height / 2) - top);
  double dist_right = fmax(0, (stage_width / 2) - right);
  double dist_bottom = fmax(0, (stage_height / 2) + bottom);
  int nearest = -1;
  double min_dist = INFINITY;
  if (dist_left < min_dist) {
    min_dist = dist_left;
    nearest = 0;
  }
  if (dist_top < min_dist) {
    min_dist = dist_top;
    nearest = 1;
  }
  if (dist_right < min_dist) {
    min_dist = dist_right;
    nearest = 2;
  }
  if (dist_bottom < min_dist) {
    min_dist = dist_bottom;
    nearest = 3;
  }
  if (min_dist > 0) {
    return;
  }
  double radians = (3.141592653589793 * (90.0 - self->direction)) / 180.0;
  double dx = cos(radians);
  double dy = -sin(radians);
  if (nearest == 0) {
    dx = fmax(0.2, fabs(dx));
  } else if (nearest == 1) {
    dy = fmax(0.2, fabs(dy));
  } else if (nearest == 2) {
    dx = 0 - fmax(0.2, fabs(dx));
  } else if (nearest == 3) {
    dy = 0 - fmax(0.2, fabs(dy));
  }
  double new_direction = (atan2(dy, dx) * 180.0) / 3.141592653589793 + 90.0;
  sb_set_direction(self, new_direction);
  // nudge back inside the stage
  double x = self->x;
  double y = self->y;
  sb_render_keep_in_fence(self, &x, &y);
  sb_set_xy(self, x, y);
}

static double limit_precision(double value) {
  double rounded = sb_round(value);
  double delta = value - rounded;
  return fabs(delta) < 1e-9 ? rounded : value;
}

double sb_get_x(SbTarget *self) {
  return limit_precision(self->x);
}

double sb_get_y(SbTarget *self) {
  return limit_precision(self->y);
}

void sb_set_visible(SbTarget *self, bool visible) {
  if (self->is_stage) {
    return;
  }
  if (self->visible != visible) {
    self->visible = visible;
    sb_rt.screen_dirty = true;
  }
  if (visible) {
    sb_request_redraw();
  }
  sb_bubble_refresh(self);
}

static double wrap_clamp(double n, double min, double max) {
  double range = (max - min) + 1;
  return n - (floor((n - min) / range) * range);
}

void sb_set_costume_index(SbTarget *self, double index) {
  index = sb_round(index);
  if (index - index != 0) {
    index = 0;
  }
  int32_t count = self->sprite->costume_count;
  self->current_costume = (int32_t)wrap_clamp(index, 0, (double)(count - 1));
  target_changed(self);
}

static int32_t costume_by_name(const SbSpriteInfo *sprite, const SbString *name) {
  for (int32_t i = 0; i < sprite->costume_count; i++) {
    if (sb_str_eq_exact(sprite->costumes[i].name, name)) {
      return i;
    }
  }
  return -1;
}

bool sb_str_equals_ascii(const SbString *s, const char *text) {
  size_t len = strlen(text);
  if (s->len != len) {
    return false;
  }
  for (size_t i = 0; i < len; i++) {
    if (s->chars[i] != (uint8_t)text[i]) {
      return false;
    }
  }
  return true;
}

// shared by costumes and backdrops, numbers pick by position and text by name
static void set_costume_any(SbTarget *target, SbValue requested, bool stage) {
  if (sb_is_num(requested)) {
    sb_set_costume_index(target, requested.d - 1);
    return;
  }
  SbString *name = sb_to_str(requested);
  int32_t index = costume_by_name(target->sprite, name);
  if (index != -1) {
    sb_set_costume_index(target, (double)index);
    return;
  }
  if (sb_str_equals_ascii(name, stage ? "next backdrop" : "next costume")) {
    sb_set_costume_index(target, (double)target->current_costume + 1);
    return;
  }
  if (sb_str_equals_ascii(name, stage ? "previous backdrop" : "previous costume")) {
    sb_set_costume_index(target, (double)target->current_costume - 1);
    return;
  }
  if (stage && sb_str_equals_ascii(name, "random backdrop")) {
    int32_t count = target->sprite->costume_count;
    if (count > 1) {
      // any backdrop except the one already showing
      int32_t pick = (int32_t)floor(sb_random_unit() * (double)(count - 1));
      if (pick >= target->current_costume) {
        pick++;
      }
      sb_set_costume_index(target, (double)pick);
    }
    return;
  }
  double number = sb_to_num_or_nan(requested);
  if (!(number != number || sb_str_is_blank(name))) {
    sb_set_costume_index(target, number - 1);
  }
}

void sb_set_costume(SbTarget *self, SbValue costume) {
  set_costume_any(self, costume, false);
}

void sb_next_costume(SbTarget *self) {
  sb_set_costume_index(self, (double)self->current_costume + 1);
}

static void backdrop_changed(bool wait, bool warp) {
  int32_t id = sb_backdrop_hat_id(sb_stage->current_costume);
  SbThread *self = sb_rt.active;
  if (wait && self) {
    sb_start_hats(SB_HAT_BACKDROP, id, NULL, &self->refs);
    sb_wait_threads(&self->refs, warp);
  } else {
    sb_start_hats(SB_HAT_BACKDROP, id, NULL, NULL);
  }
}

void sb_set_backdrop(SbValue backdrop, bool wait, bool warp) {
  set_costume_any(sb_stage, backdrop, true);
  backdrop_changed(wait, warp);
}

void sb_next_backdrop(void) {
  sb_set_costume_index(sb_stage, (double)sb_stage->current_costume + 1);
  backdrop_changed(false, false);
}

SbString *sb_costume_name(SbTarget *self) {
  return self->sprite->costumes[self->current_costume].name;
}

void sb_set_size(SbTarget *self, double size) {
  if (self->is_stage) {
    return;
  }
  double width;
  double height;
  sb_render_skin_size(self, &width, &height);
  double min_scale = fmin(1, fmax(5 / width, 5 / height));
  double max_scale = fmin((1.5 * sb_project.stage_width) / width, (1.5 * sb_project.stage_height) / height);
  double scale = size / 100;
  if (sb_project.misc_limits && width > 0 && height > 0) {
    // written this way so NaN falls through just like it does in javascript
    scale = scale < min_scale ? min_scale : (scale > max_scale ? max_scale : scale);
  }
  self->size = scale * 100;
  target_changed(self);
}

void sb_change_size(SbTarget *self, double change) {
  sb_set_size(self, self->size + change);
}

double sb_costume_number(SbTarget *self) {
  return (double)self->current_costume + 1;
}

double sb_backdrop_number(void) {
  return (double)sb_stage->current_costume + 1;
}

SbString *sb_backdrop_name(void) {
  return sb_costume_name(sb_stage);
}

int32_t sb_backdrop_hat_id(int32_t costume) {
  return sb_project.backdrop_ids[costume];
}

double sb_get_size(SbTarget *self) {
  return sb_round(self->size);
}

static double clamp_effect(int effect, double value) {
  if (effect == SB_FX_GHOST) {
    return value < 0 ? 0 : (value > 100 ? 100 : value);
  }
  if (effect == SB_FX_BRIGHTNESS) {
    return value < -100 ? -100 : (value > 100 ? 100 : value);
  }
  return value;
}

static void store_effect(SbTarget *self, int effect, double value) {
  self->effects[effect] = value;
  if (value != 0) {
    self->effect_mask |= 1u << effect;
  } else {
    self->effect_mask &= ~(1u << effect);
  }
  self->transform_dirty = true;
  sb_rt.screen_dirty = true;
  if (self->visible) {
    sb_request_redraw();
  }
}

void sb_set_effect(SbTarget *self, int effect, double value) {
  store_effect(self, effect, clamp_effect(effect, value));
}

void sb_change_effect(SbTarget *self, int effect, double value) {
  store_effect(self, effect, clamp_effect(effect, value + self->effects[effect]));
}

void sb_clear_effects(SbTarget *self) {
  bool had_any = self->effect_mask != 0;
  for (int i = 0; i < SB_FX_COUNT; i++) {
    self->effects[i] = 0;
  }
  self->effect_mask = 0;
  if (had_any) {
    sb_rt.screen_dirty = true;
  }
  if (self->visible) {
    sb_request_redraw();
  }
}

void sb_go_to_front(SbTarget *self) {
  if (self->is_stage) {
    return;
  }
  set_draw_order(self, INFINITY, false);
  sb_move_executable(self, INFINITY);
}

void sb_go_to_back(SbTarget *self) {
  if (self->is_stage) {
    return;
  }
  set_draw_order(self, -INFINITY, false);
  sb_move_executable(self, -INFINITY);
}

void sb_go_layers(SbTarget *self, double layers) {
  if (self->is_stage) {
    return;
  }
  set_draw_order(self, layers, true);
  sb_move_executable(self, layers);
}

// javascript toFixed(2), halves always round away from zero
static double round_to_cents(double value) {
  if (value != value || fabs(value) >= 1e21) {
    return value;
  }
  char buf[400];
  snprintf(buf, sizeof(buf), "%.30f", fabs(value));
  char *dot = strchr(buf, '.');
  bool round_up = dot[3] >= '5';
  dot[3] = 0;
  double result = strtod(buf, NULL);
  if (round_up) {
    result = sb_round(result * 100 + 1) / 100;
  }
  return value < 0 ? -result : result;
}

SbString *sb_bubble_text(SbValue message) {
  if (sb_is_num(message)) {
    message = sb_num(round_to_cents(message.d));
  }
  SbString *text = sb_to_str(message);
  if (text->len > 330) {
    text = sb_str_new(text->chars, 330);
  }
  return text;
}

void sb_say(SbTarget *self, SbValue message, bool think) {
  SbString *text = sb_bubble_text(message);
  if (sb_rt.print_say) {
    char *utf8 = sb_str_to_utf8(text, NULL);
    printf("%s: %s\n", think ? "think" : "say", utf8);
    fflush(stdout);
    free(utf8);
  }
  sb_bubble_set(self, text, think);
}

void sb_say_for(SbTarget *self, SbValue message, double seconds, bool think, bool warp) {
  sb_say(self, message, think);
  uint32_t bubble_id = sb_bubble_id(self);
  sb_promise_wait(SB_WAIT_TIME, sb_clock_ms() + 1000.0 * seconds, 0, warp);
  // only wipe the bubble if nobody replaced it while we waited
  if (!self->disposed && sb_bubble_id(self) == bubble_id) {
    sb_bubble_set(self, &sb_str_empty, think);
  }
}

// the scratch timer ticks between frames
double sb_timer(void) {
  return (sb_rt.current_msecs - sb_rt.timer_start) / 1000.0;
}

void sb_reset_timer(void) {
  sb_rt.timer_start = sb_rt.current_msecs;
}

double sb_mouse_x(void) {
  return sb_input.mouse_x;
}

double sb_mouse_y(void) {
  return sb_input.mouse_y;
}

bool sb_mouse_down(void) {
  return sb_input.mouse_down;
}

uint32_t sb_key_from_value(SbValue key) {
  if (sb_is_num(key)) {
    double code = key.d;
    if (code >= 48 && code <= 90) {
      return (uint32_t)code;
    }
    if (code == 32) {
      return SB_KEY_SPACE;
    }
    if (code == 37) {
      return SB_KEY_LEFT;
    }
    if (code == 38) {
      return SB_KEY_UP;
    }
    if (code == 39) {
      return SB_KEY_RIGHT;
    }
    if (code == 40) {
      return SB_KEY_DOWN;
    }
  }
  SbString *name = sb_to_str(key);
  if (sb_str_equals_ascii(name, "space")) {
    return SB_KEY_SPACE;
  }
  if (sb_str_equals_ascii(name, "left arrow")) {
    return SB_KEY_LEFT;
  }
  if (sb_str_equals_ascii(name, "up arrow")) {
    return SB_KEY_UP;
  }
  if (sb_str_equals_ascii(name, "right arrow")) {
    return SB_KEY_RIGHT;
  }
  if (sb_str_equals_ascii(name, "down arrow")) {
    return SB_KEY_DOWN;
  }
  if (sb_str_equals_ascii(name, "enter")) {
    return SB_KEY_ENTER;
  }
  if (name->len == 0) {
    return 0xFFFFFFFFu;
  }
  uint16_t c = name->chars[0];
  if (c == ' ') {
    return SB_KEY_SPACE;
  }
  return sb_key_upper(c);
}

// uppercases one key the way a keyboard event would report it
uint32_t sb_key_upper(uint32_t c) {
  if (c >= 'a' && c <= 'z') {
    return c - 32;
  }
  if (c >= 0xE0 && c <= 0xFE && c != 0xF7) {
    return c - 32;
  }
  return c;
}

bool sb_key_pressed(SbValue key) {
  if (sb_is_str(key) && sb_str_equals_ascii(sb_as_str(key), "any")) {
    return sb_input.key_count > 0;
  }
  uint32_t code = sb_key_from_value(key);
  for (int i = 0; i < sb_input.key_count; i++) {
    if (sb_input.keys_down[i] == code) {
      return true;
    }
  }
  return false;
}

void sb_input_key(uint32_t key, bool down) {
  int index = -1;
  for (int i = 0; i < sb_input.key_count; i++) {
    if (sb_input.keys_down[i] == key) {
      index = i;
      break;
    }
  }
  if (down) {
    if (index < 0 && sb_input.key_count < SB_MAX_KEYS_DOWN) {
      sb_input.keys_down[sb_input.key_count++] = key;
    }
    // held keys retrigger hats, same as key repeat in a browser
    sb_start_hats(SB_HAT_KEY, (int32_t)key, NULL, NULL);
    sb_start_hats(SB_HAT_KEY, SB_KEY_ANY, NULL, NULL);
  } else if (index >= 0) {
    sb_input.keys_down[index] = sb_input.keys_down[--sb_input.key_count];
  }
}

void sb_set_drag_mode(SbTarget *self, bool draggable) {
  if (!self->is_stage) {
    self->draggable = draggable;
  }
}

double sb_distance_to(SbTarget *self, SbValue what) {
  if (self->is_stage) {
    return 10000;
  }
  double x;
  double y;
  SbString *name = sb_to_str(what);
  if (sb_str_eq_exact(name, &str_mouse)) {
    x = sb_mouse_x();
    y = sb_mouse_y();
  } else {
    SbTarget *target = sb_target_by_name(name);
    if (!target) {
      return 10000;
    }
    x = target->x;
    y = target->y;
  }
  double dx = self->x - x;
  double dy = self->y - y;
  return sqrt((dx * dx) + (dy * dy));
}

SbValue sb_sensing_of(SbValue object, int property, SbString *name) {
  SbTarget *target = target_or_stage(object);
  if (!target) {
    return sb_num(0);
  }
  if (target->is_stage) {
    switch (property) {
    case SB_OF_BACKDROP_NUMBER:
      return sb_num((double)target->current_costume + 1);
    case SB_OF_BACKDROP_NAME:
      return sb_str(sb_costume_name(target));
    case SB_OF_VOLUME:
      return sb_num(target->volume);
    default:
      break;
    }
  } else {
    switch (property) {
    case SB_OF_X:
      return sb_num(target->x);
    case SB_OF_Y:
      return sb_num(target->y);
    case SB_OF_DIRECTION:
      return sb_num(target->direction);
    case SB_OF_COSTUME_NUMBER:
      return sb_num((double)target->current_costume + 1);
    case SB_OF_COSTUME_NAME:
      return sb_str(sb_costume_name(target));
    case SB_OF_SIZE:
      return sb_num(target->size);
    case SB_OF_VOLUME:
      return sb_num(target->volume);
    default:
      break;
    }
  }
  const SbSpriteInfo *sprite = target->sprite;
  for (int32_t i = 0; i < sprite->var_count; i++) {
    if (sb_str_eq_exact(sprite->vars[i].name, name)) {
      return target->vars[i];
    }
  }
  return sb_num(0);
}

double sb_current(int what) {
  time_t now = (time_t)(sb_wall_clock_ms() / 1000.0);
  struct tm *local = localtime(&now);
  switch (what) {
  case SB_CURRENT_YEAR:
    return local->tm_year + 1900;
  case SB_CURRENT_MONTH:
    return local->tm_mon + 1;
  case SB_CURRENT_DATE:
    return local->tm_mday;
  case SB_CURRENT_DAY_OF_WEEK:
    return local->tm_wday + 1;
  case SB_CURRENT_HOUR:
    return local->tm_hour;
  case SB_CURRENT_MINUTE:
    return local->tm_min;
  case SB_CURRENT_SECOND:
    return local->tm_sec;
  default:
    return 0;
  }
}

double sb_days_since_2000(void) {
  return (floor(sb_wall_clock_ms()) - 946684800000.0) / (24.0 * 60.0 * 60.0 * 1000.0);
}

SbString *sb_username(void) {
  return sb_project.username;
}

SbString *sb_answer(void) {
  return answer_text;
}

void sb_set_answer(SbString *text) {
  answer_text = text;
}

// scratch hands back a promise here, so the script sleeps until the next frame
void sb_set_volume(SbTarget *self, double volume, bool warp) {
  self->volume = volume < 0 ? 0 : (volume > 100 ? 100 : volume);
  sb_audio_volume_changed(self);
  sb_promise_wait(SB_WAIT_NONE, 0, 0, warp);
}

void sb_change_volume(SbTarget *self, double change, bool warp) {
  sb_set_volume(self, self->volume + change, warp);
}

double sb_get_volume(SbTarget *self) {
  return self->volume;
}

void sb_extra_mark_roots(void) {
  sb_gc_mark_value(sb_str(answer_text));
}
