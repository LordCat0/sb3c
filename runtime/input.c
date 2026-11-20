#include "render.h"

static SbTarget *drag_target;
static bool dragging;
static double down_x;
static double down_y;
static double drag_offset_x;
static double drag_offset_y;

void sb_input_forget(SbTarget *target) {
  if (drag_target == target) {
    drag_target = NULL;
    dragging = false;
  }
}

static void click_hats(SbTarget *target) {
  sb_start_hats(SB_HAT_CLICKED, 0, target, NULL);
}

// x and y count stage units from the top left corner, and may well be off the stage
void sb_input_pointer(double x, double y, int button_change) {
  double stage_width = (double)sb_project.stage_width;
  double stage_height = (double)sb_project.stage_height;
  sb_input.client_x = x;
  sb_input.client_y = y;
  double scratch_x = sb_round(x - (stage_width / 2.0));
  double scratch_y = sb_round((stage_height / 2.0) - y);
  sb_input.mouse_x = fmax(-stage_width / 2.0, fmin(stage_width / 2.0, scratch_x));
  sb_input.mouse_y = fmax(-stage_height / 2.0, fmin(stage_height / 2.0, scratch_y));

  if (sb_overlay_mouse(x, y, button_change)) {
    return;
  }
  bool inside = x > 0 && x < stage_width && y > 0 && y < stage_height;
  if (button_change > 0) {
    if (!inside) {
      return;
    }
    sb_input.mouse_down = true;
    SbTarget *target = sb_render_pick(x, y);
    down_x = x;
    down_y = y;
    if (target->draggable && !target->is_stage) {
      drag_target = target;
    } else {
      click_hats(target);
    }
    return;
  }
  if (button_change < 0) {
    sb_input.mouse_down = false;
    if (dragging) {
      drag_target->dragging = false;
      drag_target = NULL;
      dragging = false;
      return;
    }
    drag_target = NULL;
    if (inside) {
      SbTarget *target = sb_render_pick(x, y);
      if (target->draggable) {
        click_hats(target);
      }
    }
    return;
  }
  if (drag_target && !dragging && hypot(x - down_x, y - down_y) > 3) {
    dragging = true;
    drag_target->dragging = true;
    sb_go_to_front(drag_target);
    drag_offset_x = drag_target->x - (down_x - (stage_width / 2.0));
    drag_offset_y = drag_target->y - ((stage_height / 2.0) - down_y);
  }
  if (dragging) {
    double to_x = (x - (stage_width / 2.0)) + drag_offset_x;
    double to_y = ((stage_height / 2.0) - y) + drag_offset_y;
    sb_set_xy_forced(drag_target, to_x, to_y);
  }
}

void sb_input_key_event(uint32_t key, bool down) {
  if (down && sb_overlay_key(key, 0)) {
    return;
  }
  if (key == SB_KEY_BACKSPACE) {
    return;
  }
  sb_input_key(key, down);
}

void sb_input_text(uint32_t codepoint) {
  sb_overlay_key(0xFFFFFFFFu, codepoint);
}

// the window lost focus, so no key up is ever going to arrive
void sb_input_release_all(void) {
  sb_input.key_count = 0;
  if (sb_input.mouse_down) {
    sb_input_pointer(sb_input.client_x, sb_input.client_y, -1);
  }
}
