#include "sb_internal.h"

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

double sb_loudness(void) {
  return -1;
}

bool sb_loud(void) {
  return sb_loudness() > 10;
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
