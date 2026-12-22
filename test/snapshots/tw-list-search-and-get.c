#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,49,51};
static SbString sb_k0 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {98,97,110,97,110,97};
static SbString sb_k1 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,97,115,115,32,105,116,101,109,32,35,32,111,102,32,105,115,32,99,97,115,101,32,105,110,115,101,110,115,105,116,105,118,101};
static SbString sb_k2 = {34, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {51};
static SbString sb_k3 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 3.0, sb_k3_c};
static const uint16_t sb_k4_c[] = {112,97,115,115,32,105,116,101,109,32,35,32,111,102,32,110,117,109,101,114,105,99,32,115,116,114,105,110,103,32,102,105,110,100,115,32,110,117,109,98,101,114};
static SbString sb_k4 = {42, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {52,46,48};
static SbString sb_k5 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, 4.0, sb_k5_c};
static const uint16_t sb_k6_c[] = {112,97,115,115,32,105,116,101,109,32,35,32,111,102,32,99,111,109,112,97,114,101,115,32,110,117,109,101,114,105,99,97,108,108,121};
static SbString sb_k6 = {35, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {112,101,97,114};
static SbString sb_k7 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {112,97,115,115,32,105,116,101,109,32,35,32,111,102,32,109,105,115,115,105,110,103,32,105,116,101,109};
static SbString sb_k8 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {112,97,115,115,32,105,116,101,109,32,35,32,111,102,32,101,109,112,116,121,32,115,116,114,105,110,103};
static SbString sb_k9 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {65,80,80,76,69};
static SbString sb_k10 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {112,97,115,115,32,99,111,110,116,97,105,110,115,32,65,80,80,76,69};
static SbString sb_k11 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {51,46,48,48};
static SbString sb_k12 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, 3.0, sb_k12_c};
static const uint16_t sb_k13_c[] = {112,97,115,115,32,99,111,110,116,97,105,110,115,32,51,46,48,48};
static SbString sb_k13 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {112,97,115,115,32,105,116,101,109,32,111,102,32,115,116,114,105,110,103,32,105,110,100,101,120};
static SbString sb_k14 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {112,97,115,115,32,105,116,101,109,32,111,102,32,102,114,97,99,116,105,111,110,97,108,32,105,110,100,101,120};
static SbString sb_k15 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {112,97,115,115,32,105,116,101,109,32,111,102,32,105,110,100,101,120,32,48};
static SbString sb_k16 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {112,97,115,115,32,105,116,101,109,32,111,102,32,105,110,100,101,120,32,112,97,115,116,32,101,110,100};
static SbString sb_k17 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {108,97,115,116};
static SbString sb_k18 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {112,97,115,115,32,105,116,101,109,32,111,102,32,108,97,115,116};
static SbString sb_k19 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {112,97,115,115,32,105,116,101,109,32,111,102,32,117,110,107,110,111,119,110,32,110,117,109,98,101,114,32,105,110,100,101,120};
static SbString sb_k20 = {33, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {101,110,100};
static SbString sb_k21 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k22 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {105,110,100,101,120};
static SbString sb_k23 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {109,121,32,108,105,115,116};
static SbString sb_k24 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {97,112,112,108,101};
static SbString sb_k25 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {66,97,110,97,110,97};
static SbString sb_k26 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {83,116,97,103,101};
static SbString sb_k27 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k28 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {83,112,114,105,116,101,49};
static SbString sb_k29 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {116,119,45,108,105,115,116,45,115,101,97,114,99,104,45,97,110,100,45,103,101,116};
static SbString sb_k30 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};



static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k0)), false);
  if ((sb_list_index_of((&sb_l0[0]), sb_str((&sb_k1))) == 2.0)) {
    sb_say(self, sb_str((&sb_k2)), false);
  }
  if ((sb_list_index_of((&sb_l0[0]), sb_str((&sb_k3))) == 3.0)) {
    sb_say(self, sb_str((&sb_k4)), false);
  }
  if ((sb_list_index_of((&sb_l0[0]), sb_str((&sb_k5))) == 4.0)) {
    sb_say(self, sb_str((&sb_k6)), false);
  }
  if ((sb_list_index_of((&sb_l0[0]), sb_str((&sb_k7))) == 0.0)) {
    sb_say(self, sb_str((&sb_k8)), false);
  }
  if ((sb_list_index_of((&sb_l0[0]), sb_str((&sb_str_empty))) == 5.0)) {
    sb_say(self, sb_str((&sb_k9)), false);
  }
  if (sb_list_contains((&sb_l0[0]), sb_str((&sb_k10)))) {
    sb_say(self, sb_str((&sb_k11)), false);
  }
  if (sb_list_contains((&sb_l0[0]), sb_str((&sb_k12)))) {
    sb_say(self, sb_str((&sb_k13)), false);
  }
  sb_v0[0] = sb_num(2.0);
  if (sb_eq_plain(sb_list_get_any((&sb_l0[0]), sb_v0[0]), (&sb_k1))) {
    sb_say(self, sb_str((&sb_k14)), false);
  }
  sb_v0[0] = sb_num(2.9);
  if (sb_eq_plain(sb_list_get_any((&sb_l0[0]), sb_v0[0]), (&sb_k1))) {
    sb_say(self, sb_str((&sb_k15)), false);
  }
  sb_v0[0] = sb_num(0.0);
  if (sb_eq_plain(sb_list_get_any((&sb_l0[0]), sb_v0[0]), (&sb_str_empty))) {
    sb_say(self, sb_str((&sb_k16)), false);
  }
  sb_v0[0] = sb_num(7.0);
  if (sb_eq_plain(sb_list_get_any((&sb_l0[0]), sb_v0[0]), (&sb_str_empty))) {
    sb_say(self, sb_str((&sb_k17)), false);
  }
  sb_v0[0] = sb_str((&sb_k18));
  if (sb_eq_plain(sb_list_get_any((&sb_l0[0]), sb_v0[0]), (&sb_k18))) {
    sb_say(self, sb_str((&sb_k19)), false);
  }
  if (sb_eq(sb_list_get_any((&sb_l0[0]), sb_list_get((&sb_l0[0]), 3.0)), sb_num(3.0))) {
    sb_say(self, sb_str((&sb_k20)), false);
  }
  sb_say(self, sb_str((&sb_k21)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k22), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k23), {0.0, NULL}, false}
};
static const SbConst sb_items0_0[] = {
  {0.0, (&sb_k25)}, {0.0, (&sb_k26)}, {3.0, NULL}, {4.0, NULL}, {0.0, (&sb_str_empty)}, {0.0, (&sb_k18)}
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k24), sb_items0_0, NULL, 6}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k27),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 1,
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
  {(&sb_k28), 1, 2, 30.74937882782359, 58.864768144346826, 4.000080652032659, 61.49876, 117.72954}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k29),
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
static const SbMonitorInfo sb_monitors[1];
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
  .monitor_count = 0,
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
  .title = (&sb_k30),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
