#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,54};
static SbString sb_k0 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {49,101,45,57};
static SbString sb_k1 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1e-9, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,97,115,115,32,109,117,99,104,32,97,98,111,118,101,32,120,32,100,111,101,115,32,110,111,116,32,114,111,117,110,100};
static SbString sb_k2 = {32, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {83,112,114,105,116,101,49};
static SbString sb_k3 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {120,32,112,111,115,105,116,105,111,110};
static SbString sb_k4 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {112,97,115,115,32,105,110,105,116,105,97,108,32,39,111,102,39,32,116,101,115,116};
static SbString sb_k5 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {49,46,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,55,101,45,49,48};
static SbString sb_k6 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1.0000000000000007e-10, sb_k6_c};
static const uint16_t sb_k7_c[] = {112,97,115,115,32,39,111,102,39,32,110,101,118,101,114,32,114,111,117,110,100,115,32,45,32,112,111,115,105,116,105,118,101,32,120};
static SbString sb_k7 = {35, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {112,97,115,115,32,120,32,115,108,105,103,104,116,108,121,32,97,98,111,118,101,32,48,32,114,111,117,110,100,115};
static SbString sb_k8 = {30, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {45,55,46,57,57,57,57,57,57,57,57,57,57,57,57,57,57,57,101,45,49,48};
static SbString sb_k9 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, (-7.999999999999999e-10), sb_k9_c};
static const uint16_t sb_k10_c[] = {112,97,115,115,32,39,111,102,39,32,110,101,118,101,114,32,114,111,117,110,100,115,32,97,110,100,32,99,104,97,110,103,101,32,120,32,45,32,110,101,103,97,116,105,118,101,32,120};
static SbString sb_k10 = {48, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {112,97,115,115,32,120,32,115,108,105,103,104,116,108,121,32,98,101,108,111,119,32,48,32,114,111,117,110,100,115};
static SbString sb_k11 = {30, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {101,110,100};
static SbString sb_k12 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k13 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {109,121,32,118,97,114,105,97,98,108,101};
static SbString sb_k14 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {83,116,97,103,101};
static SbString sb_k15 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k16 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {116,119,45,99,111,111,114,100,105,110,97,116,101,45,112,114,101,99,105,115,105,111,110};
static SbString sb_k17 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};



static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k0)), false);
  sb_set_x(self, 1e-9);
  if (sb_eq(sb_num(sb_get_x(self)), sb_str((&sb_k1)))) {
    sb_say(self, sb_str((&sb_k2)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k3)), SB_OF_X, (&sb_k4)), sb_str((&sb_k1)))) {
    sb_say(self, sb_str((&sb_k5)), false);
  }
  sb_change_x(self, 0.0);
  sb_move_steps(self, 0.0);
  sb_change_x(self, (-9e-10));
  if (sb_eq(sb_sensing_of(sb_str((&sb_k3)), SB_OF_X, (&sb_k4)), sb_str((&sb_k6)))) {
    sb_say(self, sb_str((&sb_k7)), false);
  }
  if ((sb_get_x(self) == 0.0)) {
    sb_say(self, sb_str((&sb_k8)), false);
  }
  sb_change_x(self, (-9e-10));
  sb_change_y(self, 0.0);
  if (sb_eq(sb_sensing_of(sb_str((&sb_k3)), SB_OF_X, (&sb_k4)), sb_str((&sb_k9)))) {
    sb_say(self, sb_str((&sb_k10)), false);
  }
  if ((sb_get_x(self) == 0.0)) {
    sb_say(self, sb_str((&sb_k11)), false);
  }
  sb_say(self, sb_str((&sb_k12)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k13), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k14), {0.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k15),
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
  {(&sb_k16), -1, 0, 0.0, 0.0, 1.0, 0.0, 0.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k3),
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
  .x = 1.0000000000000007e-10,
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
  .title = (&sb_k17),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
