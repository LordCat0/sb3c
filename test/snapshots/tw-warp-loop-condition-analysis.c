#include "sb.h"

static SbValue sb_v0[2];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {102,105,110,97,108};
static SbString sb_k0 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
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
static const uint16_t sb_k6_c[] = {105};
static SbString sb_k6 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {115,111,109,101,32,108,105,115,116};
static SbString sb_k7 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {83,116,97,103,101};
static SbString sb_k8 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k9 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {83,112,114,105,116,101,49};
static SbString sb_k10 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k11 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k12 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {116,119,45,119,97,114,112,45,108,111,111,112,45,99,111,110,100,105,116,105,111,110,45,97,110,97,108,121,115,105,115};
static SbString sb_k13 = {31, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};

static void sb_p1_0w(SbTarget *self);

static void sb_p1_0w(SbTarget *self) {
  SB_LAPS(laps);
  SbValue v0;
  double v1;
  v0 = sb_v0[0];
  v1 = sb_v0[1].d;
  v0 = sb_str((&sb_str_empty));
  v1 = 1.0;
  while (!sb_eq_plain(v0, (&sb_k0))) {
    v0 = sb_list_get((&sb_l0[0]), v1);
    v1 += 1.0;
    if (sb_warp_busy(laps)) {
      sb_v0[0] = v0;
      sb_v0[1].d = v1;
      sb_warp_stuck();
      v0 = sb_v0[0];
      v1 = sb_v0[1].d;
    }
  }
  sb_v0[0] = v0;
  sb_v0[1].d = v1;
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  SbValue v0;
  double v1;
  v0 = sb_v0[0];
  v1 = sb_v0[1].d;
  sb_say(self, sb_str((&sb_k1)), false);
  sb_list_clear((&sb_l0[0]));
  sb_list_push((&sb_l0[0]), sb_num((1.0 + 2.0)));
  sb_list_push((&sb_l0[0]), sb_num((3.0 + 4.0)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k0)));
  sb_warp_begin();
  {
    v0 = sb_str((&sb_str_empty));
    v1 = 1.0;
    while (!sb_eq_plain(v0, (&sb_k0))) {
      v0 = sb_list_get((&sb_l0[0]), v1);
      v1 += 1.0;
      if (sb_warp_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  if ((v1 == 4.0)) {
    sb_say(self, sb_str((&sb_k2)), false);
  }
  sb_say(self, sb_str((&sb_k3)), false);
  sb_v0[0] = v0;
  sb_v0[1].d = v1;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k4), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k5), {3.0, NULL}, false},
  {(&sb_k6), {2.0, NULL}, false}
};
static const SbConst sb_items0_0[] = {
  {3.0, NULL}, {7.0, NULL}, {0.0, (&sb_k0)}
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k7), sb_items0_0, NULL, 3}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k8),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 2,
  .vars = sb_vars0,
  .list_count = 1,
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
  {(&sb_k9), 1, 2, 30.74937882782359, 58.864768144346826, 4.000080652032659, 61.49876, 117.72954}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k10),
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
  .script_count = 1,
  .scripts = sb_scripts1,
  .static_vars = sb_v1,
  .static_lists = sb_l1,
  .x = 0.0,
  .y = 0.0,
  .direction = 90.0,
  .size = 100.0,
  .volume = 100.0,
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
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k7), .param = (&sb_k7), .opcode = (&sb_k11), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k6), .param = (&sb_k6), .opcode = (&sb_k12), .x = 5.0, .y = 212.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 71},
  {71, 9231},
  {9302, 452608}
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
  .monitor_count = 2,
  .monitors = sb_monitors,
  .asset_count = 3,
  .assets = sb_assets,
  .asset_data = sb_asset_data,
  .font_asset = 2,
  .framerate = 30.0,
  .stage_width = 480,
  .stage_height = 360,
  .turbo = false,
  .fencing = true,
  .warp_timer = true,
  .misc_limits = true,
  .max_clones = 300,
  .list_limit = 200000,
  .title = (&sb_k13),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
