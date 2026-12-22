#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,49,53};
static SbString sb_k0 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {112,97,115,115,32,48};
static SbString sb_k1 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {73,110,102,105,110,105,116,121};
static SbString sb_k2 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, INFINITY, sb_k2_c};
static const uint16_t sb_k3_c[] = {112,97,115,115,32,57,48};
static SbString sb_k3 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {112,97,115,115,32,49,56,48};
static SbString sb_k4 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {45,73,110,102,105,110,105,116,121};
static SbString sb_k5 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, (-INFINITY), sb_k5_c};
static const uint16_t sb_k6_c[] = {112,97,115,115,32,50,55,48};
static SbString sb_k6 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {112,97,115,115,32,51,54,48};
static SbString sb_k7 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {112,97,115,115,32,52,53,48};
static SbString sb_k8 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {112,97,115,115,32,53,52,48};
static SbString sb_k9 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {112,97,115,115,32,54,51,48};
static SbString sb_k10 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {112,97,115,115,32,55,50,48};
static SbString sb_k11 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {112,97,115,115,32,56,49,48};
static SbString sb_k12 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {112,97,115,115,32,45,57,48};
static SbString sb_k13 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {112,97,115,115,32,45,49,56,48};
static SbString sb_k14 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {112,97,115,115,32,45,50,55,48};
static SbString sb_k15 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {112,97,115,115,32,45,51,54,48};
static SbString sb_k16 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {112,97,115,115,32,45,52,53,48};
static SbString sb_k17 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {101,110,100};
static SbString sb_k18 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k19 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {109,121,32,118,97,114,105,97,98,108,101};
static SbString sb_k20 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {83,116,97,103,101};
static SbString sb_k21 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k22 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {83,112,114,105,116,101,49};
static SbString sb_k23 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {116,119,45,116,97,110,103,101,110,116};
static SbString sb_k24 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};



static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k0)), false);
  if ((sb_tan(0.0) == 0.0)) {
    sb_say(self, sb_str((&sb_k1)), false);
  }
  if (sb_eq(sb_num(sb_tan(90.0)), sb_str((&sb_k2)))) {
    sb_say(self, sb_str((&sb_k3)), false);
  }
  if ((sb_tan(180.0) == 0.0)) {
    sb_say(self, sb_str((&sb_k4)), false);
  }
  if (sb_eq(sb_num(sb_tan(270.0)), sb_str((&sb_k5)))) {
    sb_say(self, sb_str((&sb_k6)), false);
  }
  if (sb_eq(sb_num((1.0 / sb_tan(360.0))), sb_str((&sb_k2)))) {
    sb_say(self, sb_str((&sb_k7)), false);
  }
  if (sb_eq(sb_num(sb_tan(450.0)), sb_str((&sb_k2)))) {
    sb_say(self, sb_str((&sb_k8)), false);
  }
  if ((sb_tan(540.0) == 0.0)) {
    sb_say(self, sb_str((&sb_k9)), false);
  }
  if (sb_eq(sb_num(sb_tan(630.0)), sb_str((&sb_k5)))) {
    sb_say(self, sb_str((&sb_k10)), false);
  }
  if ((sb_tan(720.0) == 0.0)) {
    sb_say(self, sb_str((&sb_k11)), false);
  }
  if (sb_eq(sb_num(sb_tan(810.0)), sb_str((&sb_k2)))) {
    sb_say(self, sb_str((&sb_k12)), false);
  }
  if (sb_eq(sb_num(sb_tan((-90.0))), sb_str((&sb_k5)))) {
    sb_say(self, sb_str((&sb_k13)), false);
  }
  if ((sb_tan((-180.0)) == 0.0)) {
    sb_say(self, sb_str((&sb_k14)), false);
  }
  if (sb_eq(sb_num(sb_tan((-270.0))), sb_str((&sb_k2)))) {
    sb_say(self, sb_str((&sb_k15)), false);
  }
  if ((sb_tan((-360.0)) == 0.0)) {
    sb_say(self, sb_str((&sb_k16)), false);
  }
  if (sb_eq(sb_num(sb_tan((-450.0))), sb_str((&sb_k5)))) {
    sb_say(self, sb_str((&sb_k17)), false);
  }
  sb_say(self, sb_str((&sb_k18)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k19), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k20), {0.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k21),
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
  {(&sb_k22), -1, 0, 0.0, 0.0, 1.0, 0.0, 0.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k23),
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
  .x = 36.0,
  .y = 28.0,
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
  .title = (&sb_k24),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
