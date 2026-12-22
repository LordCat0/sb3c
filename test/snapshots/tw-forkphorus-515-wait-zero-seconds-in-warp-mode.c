#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {49};
static SbString sb_k0 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1.0, sb_k0_c};
static const uint16_t sb_k1_c[] = {112,108,97,110,32,49};
static SbString sb_k1 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,97,115,115};
static SbString sb_k2 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {101,110,100};
static SbString sb_k3 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k4 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {109,121,32,118,97,114,105,97,98,108,101};
static SbString sb_k5 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {83,116,97,103,101};
static SbString sb_k6 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k7 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {83,112,114,105,116,101,49};
static SbString sb_k8 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {116,119,45,102,111,114,107,112,104,111,114,117,115,45,53,49,53,45,119,97,105,116,45,122,101,114,111,45,115,101,99,111,110,100,115,45,105,110,45,119,97,114,112,45,109,111,100,101};
static SbString sb_k9 = {48, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};

static void sb_p1_0w(SbTarget *self);
static void sb_p1_1w(SbTarget *self);
static void sb_p1_2w(SbTarget *self);

static void sb_p1_0w(SbTarget *self) {
  SB_LAPS(laps);
  for (int64_t i0 = 30; i0 > 0; i0--) {
    sb_wait(0.0, true);
    sb_music_rest(0.0, true);
    sb_music_play_drum(self, sb_str((&sb_k0)), 0.0, true);
    sb_move_steps(self, 0.0);
    if (sb_warp_busy(laps)) {
      sb_warp_stuck();
    }
  }
}

static void sb_p1_1w(SbTarget *self) {
  SB_LAPS(laps);
  for (int64_t i0 = 30; i0 > 0; i0--) {
    sb_wait(0.0, true);
    sb_music_rest(0.0, true);
    sb_music_play_drum(self, sb_str((&sb_k0)), 0.0, true);
    sb_move_steps(self, 0.0);
    if (sb_warp_busy(laps)) {
      sb_warp_stuck();
    }
  }
}

static void sb_p1_2w(SbTarget *self) {
  SB_LAPS(laps);
  {
    for (int64_t i0 = 30; i0 > 0; i0--) {
      sb_wait(0.0, true);
      sb_music_rest(0.0, true);
      sb_music_play_drum(self, sb_str((&sb_k0)), 0.0, true);
      sb_move_steps(self, 0.0);
      if (sb_warp_busy(laps)) {
        sb_warp_stuck();
      }
    }
  }
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  sb_set_volume(self, 0.0, false);
  sb_v0[0].d = 0.0;
  sb_say(self, sb_str((&sb_k1)), false);
  sb_warp_begin();
  {
    for (int64_t i0 = 30; i0 > 0; i0--) {
      sb_wait(0.0, true);
      sb_music_rest(0.0, true);
      sb_music_play_drum(self, sb_str((&sb_k0)), 0.0, true);
      sb_move_steps(self, 0.0);
      if (sb_warp_busy(laps)) {
        sb_warp_stuck();
      }
    }
  }
  sb_warp_begin();
  {
    {
      for (int64_t i1 = 30; i1 > 0; i1--) {
        sb_wait(0.0, true);
        sb_music_rest(0.0, true);
        sb_music_play_drum(self, sb_str((&sb_k0)), 0.0, true);
        sb_move_steps(self, 0.0);
        if (sb_warp_busy(laps)) {
          sb_warp_stuck();
        }
      }
    }
  }
  if ((sb_v0[0].d == 0.0)) {
    sb_say(self, sb_str((&sb_k2)), false);
  }
  sb_say(self, sb_str((&sb_k3)), false);
  sb_stop_all();
}

static void sb_s1_1(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[0].d;
  for (;;) {
    v0 += 1.0;
    if (sb_loop_busy(laps)) {
      sb_v0[0].d = v0;
      sb_yield();
      v0 = sb_v0[0].d;
    }
  }
  sb_v0[0].d = v0;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k4), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k5), {2405477.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k6),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 1,
  .vars = sb_vars0,
  .list_count = 0,
  .lists = sb_lists0,
  .script_count = 0,
  .scripts = sb_scripts0,
  .static_vars = sb_v0,
  .static_lists = sb_l0,
  .x = 0.0,
  .y = 0.0,
  .direction = 90.0,
  .size = 100.0,
  .volume = 100.0,
  .current_costume = 0,
  .rotation_style = 0,
  .layer_order = 0,
  .visible = true,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbCostumeInfo sb_costumes1[] = {
  {(&sb_k7), -1, 0, 0.0, 0.0, 1.0, 0.0, 0.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL},
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_1, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k8),
  .is_stage = false,
  .index = 1,
  .costume_count = 1,
  .costumes = sb_costumes1,
  .sound_count = 0,
  .sounds = sb_sounds1,
  .var_count = 0,
  .vars = sb_vars1,
  .list_count = 0,
  .lists = sb_lists1,
  .script_count = 2,
  .scripts = sb_scripts1,
  .static_vars = sb_v1,
  .static_lists = sb_l1,
  .x = 36.0,
  .y = 28.0,
  .direction = 90.0,
  .size = 100.0,
  .volume = 0.0,
  .current_costume = 0,
  .rotation_style = 0,
  .layer_order = 1,
  .visible = true,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbSpriteInfo *const sb_sprites[] = {
  &sb_sprite0,
  &sb_sprite1
};
static SbString *const sb_broadcast_names[1];
static const int32_t sb_broadcast_ids[] = {-1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[1];
static const SbAssetInfo sb_assets[] = {
  {0, 71},
  {71, 452608}
};
extern const uint8_t sb_asset_data[];
const SbProjectInfo sb_project = {
  .sprite_count = 2,
  .sprites = sb_sprites,
  .broadcast_count = 0,
  .broadcast_names = sb_broadcast_names,
  .broadcast_ids = sb_broadcast_ids,
  .backdrop_ids = sb_backdrop_ids,
  .has_edge_hats = false,
  .monitor_count = 0,
  .monitors = sb_monitors,
  .asset_count = 2,
  .assets = sb_assets,
  .asset_data = sb_asset_data,
  .font_asset = 1,
  .framerate = 30.0,
  .stage_width = 480,
  .stage_height = 360,
  .turbo = false,
  .fencing = true,
  .warp_timer = true,
  .misc_limits = true,
  .max_clones = 300,
  .list_limit = 200000,
  .title = (&sb_k9),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
