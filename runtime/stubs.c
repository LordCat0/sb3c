#include "sb_internal.h"

void sb_render_init(void) {
}

void sb_render_frame(void) {
}

void sb_render_target_created(SbTarget *target) {
  (void)target;
}

void sb_render_target_disposed(SbTarget *target) {
  (void)target;
}

void sb_render_skin_size(SbTarget *target, double *width, double *height) {
  const SbCostumeInfo *costume = &target->sprite->costumes[target->current_costume];
  *width = costume->width;
  *height = costume->height;
}

void sb_render_fence(SbTarget *target, double *x, double *y) {
  (void)target;
  (void)x;
  (void)y;
}

void sb_render_keep_in_fence(SbTarget *target, double *x, double *y) {
  (void)target;
  (void)x;
  (void)y;
}

bool sb_render_bounds(SbTarget *target, double *left, double *right, double *top, double *bottom) {
  (void)target;
  (void)left;
  (void)right;
  (void)top;
  (void)bottom;
  return false;
}

void sb_bubble_clear(SbTarget *target) {
  (void)target;
}

void sb_bubble_set(SbTarget *target, SbString *text, bool think) {
  (void)target;
  (void)text;
  (void)think;
}

void sb_bubble_refresh(SbTarget *target) {
  (void)target;
}

uint32_t sb_bubble_id(SbTarget *target) {
  (void)target;
  return 0;
}

void sb_audio_init(void) {
}

void sb_audio_stop_target(SbTarget *target) {
  (void)target;
}

void sb_audio_volume_changed(SbTarget *target) {
  (void)target;
}

bool sb_audio_handle_playing(int64_t handle) {
  (void)handle;
  return false;
}

void sb_stop_all_sounds(void) {
}

void sb_play_sound(SbTarget *self, SbValue sound, bool wait, bool warp) {
  (void)self;
  (void)sound;
  (void)wait;
  (void)warp;
}

void sb_set_sound_effect(SbTarget *self, int effect, double value, bool change, bool warp) {
  (void)self;
  (void)effect;
  (void)value;
  (void)change;
  sb_promise_wait(SB_WAIT_NONE, 0, 0, warp);
}

void sb_clear_sound_effects(SbTarget *self) {
  (void)self;
}

void sb_ask_cancel_all(void) {
}

bool sb_ask_answered(int64_t handle) {
  (void)handle;
  return true;
}

void sb_ask(SbTarget *self, SbValue question, bool warp) {
  (void)self;
  (void)question;
  (void)warp;
}

bool sb_touching(SbTarget *self, SbValue what) {
  (void)self;
  (void)what;
  return false;
}

bool sb_touching_color(SbTarget *self, SbValue color) {
  (void)self;
  (void)color;
  return false;
}

bool sb_color_touching_color(SbTarget *self, SbValue color, SbValue other) {
  (void)self;
  (void)color;
  (void)other;
  return false;
}

double sb_loudness(void) {
  return -1;
}

bool sb_loud(void) {
  return sb_loudness() > 10;
}

void sb_monitors_update(void) {
}

void sb_show_variable(SbTarget *self, int32_t sprite, int32_t index, bool is_list, bool visible) {
  (void)self;
  (void)sprite;
  (void)index;
  (void)is_list;
  (void)visible;
}

void sb_pen_clear(void) {
}

void sb_pen_stamp(SbTarget *self) {
  (void)self;
}

void sb_pen_down(SbTarget *self) {
  (void)self;
}

void sb_pen_up(SbTarget *self) {
  (void)self;
}

void sb_pen_set_color(SbTarget *self, SbValue color) {
  (void)self;
  (void)color;
}

void sb_pen_set_param(SbTarget *self, SbValue param, double value, bool change) {
  (void)self;
  (void)param;
  (void)value;
  (void)change;
}

void sb_pen_set_size(SbTarget *self, double size) {
  (void)self;
  (void)size;
}

void sb_pen_change_size(SbTarget *self, double size) {
  (void)self;
  (void)size;
}

void sb_pen_set_shade(SbTarget *self, double shade) {
  (void)self;
  (void)shade;
}

void sb_pen_change_shade(SbTarget *self, double shade) {
  (void)self;
  (void)shade;
}

void sb_pen_set_hue(SbTarget *self, double hue) {
  (void)self;
  (void)hue;
}

void sb_pen_change_hue(SbTarget *self, double hue) {
  (void)self;
  (void)hue;
}

void sb_music_play_drum(SbTarget *self, SbValue drum, double beats, bool warp) {
  (void)self;
  (void)drum;
  sb_music_rest(beats, warp);
}

void sb_music_play_drum_midi(SbTarget *self, SbValue drum, double beats, bool warp) {
  (void)self;
  (void)drum;
  sb_music_rest(beats, warp);
}

void sb_music_rest(double beats, bool warp) {
  double clamped = beats < 0 ? 0 : (beats > 100 ? 100 : beats);
  sb_wait((60.0 / sb_stage->tempo) * clamped, warp);
}

void sb_music_play_note(SbTarget *self, SbValue note, double beats, bool warp) {
  (void)self;
  (void)note;
  sb_music_rest(beats, warp);
}

void sb_music_set_instrument(SbTarget *self, SbValue instrument) {
  (void)self;
  (void)instrument;
}

void sb_music_set_instrument_midi(SbTarget *self, SbValue instrument) {
  (void)self;
  (void)instrument;
}

void sb_music_set_tempo(double tempo) {
  sb_stage->tempo = tempo < 20 ? 20 : (tempo > 500 ? 500 : tempo);
}

void sb_music_change_tempo(double change) {
  sb_music_set_tempo(sb_stage->tempo + change);
}

double sb_music_tempo(void) {
  return sb_stage->tempo;
}
