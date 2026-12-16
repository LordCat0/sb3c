#include "sb_internal.h"

#include <stdlib.h>

#define MA_NO_ENCODING
#define MA_NO_GENERATION
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_NODE_GRAPH
#define MA_NO_ENGINE
#define MINIAUDIO_IMPLEMENTATION
#include "third_party/miniaudio.h"

#define AUDIO_RATE 44100
#define MAX_VOICES 64
#define MUSIC_VOICE_LIMIT 30

enum {
  VOICE_SAMPLE,
  VOICE_TONE,
  VOICE_NOISE
};

typedef struct Clip {
  bool tried;
  float *frames;
  uint64_t count;
} Clip;

typedef struct Voice {
  bool active;
  int kind;
  int64_t handle;
  uint32_t target_id;
  const SbSpriteInfo *sprite;
  int32_t sound;
  // sample playback
  const float *frames;
  uint64_t count;
  double position;
  double rate;
  float left;
  float right;
  // synth notes and drums
  double phase;
  double freq;
  double freq_drop;
  double decay;
  uint64_t age;
  uint64_t length;
  uint32_t noise;
  bool buzzy;
} Voice;

static Voice voices[MAX_VOICES];
static Clip *clips;
static ma_device device;
static ma_mutex lock;
static bool device_ready;
static bool lock_ready;
static int64_t next_handle = 1;
static double virtual_clock;
#if defined(__EMSCRIPTEN__)
static volatile double last_heard = -INFINITY;
#endif

static void audio_lock(void) {
  if (lock_ready) {
    ma_mutex_lock(&lock);
  }
}

static void audio_unlock(void) {
  if (lock_ready) {
    ma_mutex_unlock(&lock);
  }
}

static void mix_sample(Voice *voice, float *out, uint32_t frames) {
  for (uint32_t i = 0; i < frames; i++) {
    uint64_t index = (uint64_t)voice->position;
    if (index + 1 >= voice->count) {
      voice->active = false;
      return;
    }
    float blend = (float)(voice->position - (double)index);
    const float *at = voice->frames + (index * 2);
    if (out) {
      out[i * 2] += (at[0] + ((at[2] - at[0]) * blend)) * voice->left;
      out[(i * 2) + 1] += (at[1] + ((at[3] - at[1]) * blend)) * voice->right;
    }
    voice->position += voice->rate;
  }
}

static void mix_synth(Voice *voice, float *out, uint32_t frames) {
  for (uint32_t i = 0; i < frames; i++) {
    if (voice->age >= voice->length) {
      voice->active = false;
      return;
    }
    double seconds = (double)voice->age / AUDIO_RATE;
    double left_over = (double)(voice->length - voice->age) / AUDIO_RATE;
    // fade at both ends so notes dont click
    double envelope = exp(-seconds * voice->decay);
    envelope *= fmin(1.0, seconds / 0.004) * fmin(1.0, left_over / 0.02);
    double sample;
    if (voice->kind == VOICE_NOISE) {
      voice->noise = (voice->noise * 1664525u) + 1013904223u;
      sample = ((double)(voice->noise >> 8) / 8388608.0) - 1.0;
    } else {
      double wave = sin(voice->phase);
      if (voice->buzzy) {
        wave = wave > 0 ? 0.6 : -0.6;
      } else {
        wave += 0.35 * sin(voice->phase * 2.0) + 0.15 * sin(voice->phase * 3.0);
      }
      sample = wave * 0.6;
      voice->phase += (2.0 * 3.141592653589793 * voice->freq) / AUDIO_RATE;
      voice->freq *= voice->freq_drop;
    }
    if (out) {
      float value = (float)(sample * envelope);
      out[i * 2] += value * voice->left;
      out[(i * 2) + 1] += value * voice->right;
    }
    voice->age++;
  }
}

static void mix(float *out, uint32_t frames) {
  for (int v = 0; v < MAX_VOICES; v++) {
    Voice *voice = &voices[v];
    if (!voice->active) {
      continue;
    }
    if (voice->kind == VOICE_SAMPLE) {
      mix_sample(voice, out, frames);
    } else {
      mix_synth(voice, out, frames);
    }
  }
}

static void device_callback(ma_device *dev, void *output, const void *input, ma_uint32 frames) {
  (void)dev;
  (void)input;
  float *out = (float *)output;
  memset(out, 0, sizeof(float) * 2 * frames);
#if defined(__EMSCRIPTEN__)
  last_heard = sb_clock_ms();
#endif
  ma_mutex_lock(&lock);
  mix(out, frames);
  ma_mutex_unlock(&lock);
  for (ma_uint32 i = 0; i < frames * 2; i++) {
    out[i] = out[i] > 1.0f ? 1.0f : (out[i] < -1.0f ? -1.0f : out[i]);
  }
}

// sounds still wait so scripts wait correctly
static void advance_silently(void) {
#if defined(__EMSCRIPTEN__)
  // browsers may not play sound until the user clicks
  double now = sb_clock_ms();
  if (device_ready && now - last_heard < 1000.0) {
    virtual_clock = now;
    return;
  }
#else
  if (device_ready) {
    return;
  }
  double now = sb_clock_ms();
#endif
  double elapsed = now - virtual_clock;
  virtual_clock = now;
  if (elapsed <= 0) {
    return;
  }
  if (elapsed > 60000) {
    elapsed = 60000;
  }
  mix(NULL, (uint32_t)((elapsed * AUDIO_RATE) / 1000.0));
}

void sb_audio_init(void) {
  virtual_clock = sb_clock_ms();
  if (sb_rt.headless) {
    return;
  }
  if (ma_mutex_init(&lock) != MA_SUCCESS) {
    return;
  }
  lock_ready = true;
  ma_device_config config = ma_device_config_init(ma_device_type_playback);
  config.playback.format = ma_format_f32;
  config.playback.channels = 2;
  config.sampleRate = AUDIO_RATE;
  config.dataCallback = device_callback;
  if (ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
    return;
  }
  if (ma_device_start(&device) != MA_SUCCESS) {
    ma_device_uninit(&device);
    return;
  }
  device_ready = true;
}

static Clip *clip_for(const SbSoundInfo *sound) {
  if (sound->asset < 0 || sound->asset >= sb_project.asset_count) {
    return NULL;
  }
  if (!clips) {
    clips = calloc((size_t)sb_project.asset_count, sizeof(Clip));
  }
  Clip *clip = &clips[sound->asset];
  if (!clip->tried) {
    clip->tried = true;
    const SbAssetInfo *asset = &sb_project.assets[sound->asset];
    ma_decoder_config config = ma_decoder_config_init(ma_format_f32, 2, AUDIO_RATE);
    ma_uint64 count = 0;
    void *frames = NULL;
    if (ma_decode_memory(sb_project.asset_data + asset->offset, asset->size, &config, &count, &frames) == MA_SUCCESS) {
      clip->frames = (float *)frames;
      clip->count = count;
    }
  }
  return clip->frames ? clip : NULL;
}

static void voice_gains(Voice *voice, const SbTarget *target) {
  double volume = target->volume / 100.0;
  double left = 1;
  double right = 1;
  if (target->sound_pan != 0) {
    double p = (target->sound_pan + 100.0) / 200.0;
    left = cos((p * 3.141592653589793) / 2.0);
    right = sin((p * 3.141592653589793) / 2.0);
  }
  voice->left = (float)(volume * left);
  voice->right = (float)(volume * right);
  voice->rate = pow(2.0, target->sound_pitch / 120.0);
}

static Voice *voice_take(void) {
  for (int v = 0; v < MAX_VOICES; v++) {
    if (!voices[v].active) {
      memset(&voices[v], 0, sizeof(Voice));
      return &voices[v];
    }
  }
  return NULL;
}

static void refresh_target(const SbTarget *target) {
  audio_lock();
  for (int v = 0; v < MAX_VOICES; v++) {
    Voice *voice = &voices[v];
    if (voice->active && voice->target_id == target->id) {
      double rate = voice->rate;
      voice_gains(voice, target);
      if (voice->kind != VOICE_SAMPLE) {
        voice->rate = rate;
      }
    }
  }
  audio_unlock();
}

void sb_audio_volume_changed(SbTarget *target) {
  refresh_target(target);
}

void sb_audio_stop_target(SbTarget *target) {
  audio_lock();
  for (int v = 0; v < MAX_VOICES; v++) {
    if (voices[v].active && voices[v].target_id == target->id) {
      voices[v].active = false;
    }
  }
  audio_unlock();
}

bool sb_audio_handle_playing(int64_t handle) {
  advance_silently();
  bool playing = false;
  audio_lock();
  for (int v = 0; v < MAX_VOICES; v++) {
    if (voices[v].active && voices[v].handle == handle) {
      playing = true;
      break;
    }
  }
  audio_unlock();
  return playing;
}

void sb_stop_all_sounds(void) {
  audio_lock();
  for (int v = 0; v < MAX_VOICES; v++) {
    voices[v].active = false;
  }
  audio_unlock();
}

// finds a sound by name first, then by number, the way the sound blocks do
static int32_t sound_index(const SbSpriteInfo *sprite, SbValue sound) {
  int32_t count = sprite->sound_count;
  if (count == 0) {
    return -1;
  }
  SbString *name = sb_to_str(sound);
  for (int32_t i = 0; i < count; i++) {
    if (sb_str_eq_exact(sprite->sounds[i].name, name)) {
      return i;
    }
  }
  // parseInt rules, digits up front are enough
  size_t at = 0;
  while (at < name->len && (name->chars[at] == ' ' || name->chars[at] == '\t' || name->chars[at] == '\n')) {
    at++;
  }
  bool negative = false;
  if (at < name->len && (name->chars[at] == '-' || name->chars[at] == '+')) {
    negative = name->chars[at] == '-';
    at++;
  }
  if (at >= name->len || name->chars[at] < '0' || name->chars[at] > '9') {
    return -1;
  }
  double number = 0;
  while (at < name->len && name->chars[at] >= '0' && name->chars[at] <= '9') {
    number = (number * 10) + (name->chars[at] - '0');
    at++;
  }
  if (negative) {
    number = -number;
  }
  double index = number - 1;
  double wrapped = index - (floor(index / (double)count) * (double)count);
  return (int32_t)wrapped;
}

void sb_play_sound(SbTarget *self, SbValue sound, bool wait, bool warp) {
  int32_t index = sound_index(self->sprite, sound);
  if (index < 0) {
    return;
  }
  Clip *clip = clip_for(&self->sprite->sounds[index]);
  if (!clip) {
    return;
  }
  advance_silently();
  audio_lock();
  // starting the sound again should cut the old one
  for (int v = 0; v < MAX_VOICES; v++) {
    Voice *old = &voices[v];
    if (old->active && old->kind == VOICE_SAMPLE && old->sprite == self->sprite && old->sound == index) {
      old->active = false;
    }
  }
  Voice *voice = voice_take();
  int64_t handle = 0;
  if (voice) {
    voice->kind = VOICE_SAMPLE;
    voice->handle = next_handle++;
    voice->target_id = self->id;
    voice->sprite = self->sprite;
    voice->sound = index;
    voice->frames = clip->frames;
    voice->count = clip->count;
    voice_gains(voice, self);
    handle = voice->handle;
    voice->active = true;
  }
  audio_unlock();
  if (wait && handle) {
    sb_promise_wait(SB_WAIT_SOUND, 0, handle, warp);
  }
}

void sb_set_sound_effect(SbTarget *self, int effect, double value, bool change, bool warp) {
  if (effect == 0) {
    double pitch = change ? self->sound_pitch + value : value;
    self->sound_pitch = pitch < -360 ? -360 : (pitch > 360 ? 360 : pitch);
  } else {
    double pan = change ? self->sound_pan + value : value;
    self->sound_pan = pan < -100 ? -100 : (pan > 100 ? 100 : pan);
  }
  refresh_target(self);
  // scratch hands back a promise here
  sb_promise_wait(SB_WAIT_NONE, 0, 0, warp);
}

void sb_clear_sound_effects(SbTarget *self) {
  self->sound_pitch = 0;
  self->sound_pan = 0;
  refresh_target(self);
}

double sb_loudness(void) {
  // no microphone support (yet)?
  return -1;
}

bool sb_loud(void) {
  return sb_loudness() > 10;
}

static int music_voice_count(void) {
  int count = 0;
  for (int v = 0; v < MAX_VOICES; v++) {
    if (voices[v].active && voices[v].kind != VOICE_SAMPLE) {
      count++;
    }
  }
  return count;
}

static double clamp_beats(double beats) {
  return beats < 0 ? 0 : (beats > 100 ? 100 : beats);
}

static void music_wait(double beats, bool warp) {
  sb_wait((60.0 / sb_stage->tempo) * beats, warp);
}

void sb_music_rest(double beats, bool warp) {
  music_wait(clamp_beats(beats), warp);
}

void sb_music_play_note(SbTarget *self, SbValue note, double beats, bool warp) {
  double number = sb_to_num(note);
  number = number < 0 ? 0 : (number > 130 ? 130 : number);
  beats = clamp_beats(beats);
  if (beats == 0) {
    return;
  }
  double seconds = (60.0 / sb_stage->tempo) * beats;
  audio_lock();
  Voice *voice = music_voice_count() < MUSIC_VOICE_LIMIT ? voice_take() : NULL;
  if (voice) {
    voice->kind = VOICE_TONE;
    voice->target_id = self->id;
    voice->freq = 440.0 * pow(2.0, (number - 69.0) / 12.0);
    voice->freq_drop = 1.0;
    voice->decay = 1.5;
    voice->length = (uint64_t)(seconds * AUDIO_RATE);
    voice_gains(voice, self);
    voice->left *= 0.4f;
    voice->right *= 0.4f;
    voice->active = voice->length > 0;
  }
  audio_unlock();
  music_wait(beats, warp);
}

// eighteen drums squeezed into a handful of synth recipes
static void drum_start(SbTarget *self, int drum) {
  static const struct {
    int kind;
    double freq;
    double drop;
    double decay;
    double seconds;
    bool buzzy;
  } recipes[18] = {
    {VOICE_NOISE, 0, 1, 22, 0.20, false},
    {VOICE_TONE, 130, 0.9996, 14, 0.30, false},
    {VOICE_TONE, 900, 1, 40, 0.08, true},
    {VOICE_NOISE, 0, 1, 6, 0.60, false},
    {VOICE_NOISE, 0, 1, 14, 0.25, false},
    {VOICE_NOISE, 0, 1, 60, 0.06, false},
    {VOICE_NOISE, 0, 1, 30, 0.12, false},
    {VOICE_NOISE, 0, 1, 25, 0.12, false},
    {VOICE_TONE, 1400, 1, 45, 0.07, true},
    {VOICE_TONE, 1100, 1, 40, 0.08, true},
    {VOICE_TONE, 830, 1, 18, 0.25, true},
    {VOICE_TONE, 1900, 1, 8, 0.50, false},
    {VOICE_TONE, 330, 0.9998, 18, 0.22, false},
    {VOICE_TONE, 220, 0.9998, 14, 0.30, false},
    {VOICE_NOISE, 0, 1, 35, 0.10, false},
    {VOICE_NOISE, 0, 1, 28, 0.14, false},
    {VOICE_TONE, 520, 0.9990, 20, 0.25, false},
    {VOICE_TONE, 300, 1.0006, 12, 0.35, false}
  };
  audio_lock();
  Voice *voice = music_voice_count() < MUSIC_VOICE_LIMIT ? voice_take() : NULL;
  if (voice) {
    voice->kind = recipes[drum].kind;
    voice->target_id = self->id;
    voice->freq = recipes[drum].freq;
    voice->freq_drop = recipes[drum].drop;
    voice->decay = recipes[drum].decay;
    voice->buzzy = recipes[drum].buzzy;
    voice->noise = 12345u + (uint32_t)drum;
    voice->length = (uint64_t)(recipes[drum].seconds * AUDIO_RATE);
    voice_gains(voice, self);
    voice->left *= 0.5f;
    voice->right *= 0.5f;
    voice->active = true;
  }
  audio_unlock();
}

static void play_drum(SbTarget *self, double drum, double beats, bool warp) {
  double wrapped = drum - (floor(drum / 18.0) * 18.0);
  if (wrapped == wrapped && wrapped >= 0 && wrapped < 18) {
    drum_start(self, (int)wrapped);
  }
  music_wait(clamp_beats(beats), warp);
}

void sb_music_play_drum(SbTarget *self, SbValue drum, double beats, bool warp) {
  play_drum(self, sb_to_num(drum) - 1, beats, warp);
}

void sb_music_play_drum_midi(SbTarget *self, SbValue drum, double beats, bool warp) {
  static const int8_t midi_to_drum[] = {1, 1, 2, 0, 8, 0, 13, 5, 13, 5, 13, 6, 12, 12, 3, 12, 12, 11, 3, 3, 9, 4, 3, 16, 3, 14, 3, 12, 12, 15, 15, 14, 14, 14, 9, 9, 7, 7, 17, 17, 8, 8, 9, 9, 15, 15, 10, 10};
  double number = sb_to_num(drum);
  int index = (int)number - 35;
  int mapped = (index >= 0 && index < (int)sizeof(midi_to_drum)) ? midi_to_drum[index] : 2;
  play_drum(self, (double)mapped, beats, warp);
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
