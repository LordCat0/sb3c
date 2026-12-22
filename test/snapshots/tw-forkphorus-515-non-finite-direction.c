#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];
static SbValue sb_v2[1];
static SbList sb_l2[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,52};
static SbString sb_k0 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {112,97,115,115,32,49};
static SbString sb_k1 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,97,115,115,32,50};
static SbString sb_k2 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {112,97,115,115,32,51};
static SbString sb_k3 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {83,112,114,105,116,101,50};
static SbString sb_k4 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {112,97,115,115,32,52};
static SbString sb_k5 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {101,110,100};
static SbString sb_k6 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k7 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {109,121,32,118,97,114,105,97,98,108,101};
static SbString sb_k8 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {83,116,97,103,101};
static SbString sb_k9 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {83,110,111,119,109,97,110};
static SbString sb_k10 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {83,112,114,105,116,101,49};
static SbString sb_k11 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {116,119,45,102,111,114,107,112,104,111,114,117,115,45,53,49,53,45,110,111,110,45,102,105,110,105,116,101,45,100,105,114,101,99,116,105,111,110};
static SbString sb_k12 = {38, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};



static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k0)), false);
  sb_set_direction(self, 95.0);
  if ((sb_get_direction(self) == 95.0)) {
    sb_say(self, sb_str((&sb_k1)), false);
  }
  sb_set_direction(self, (1.0 / 0.0));
  if ((sb_get_direction(self) == 95.0)) {
    sb_say(self, sb_str((&sb_k2)), false);
  }
  sb_set_direction(self, sb_nan0((0.0 / 0.0)));
  if ((sb_get_direction(self) == 0.0)) {
    sb_say(self, sb_str((&sb_k3)), false);
  }
  sb_point_towards(self, sb_str((&sb_k4)));
  if ((sb_get_direction(self) == 90.0)) {
    sb_say(self, sb_str((&sb_k5)), false);
  }
  sb_say(self, sb_str((&sb_k6)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k7), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k8), {0.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k9),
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
  {(&sb_k10), 1, 2, 124.38199820277866, 92.37126805439057, 3.0003504757222363, 206.97582, 153.4018}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k11),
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
  .layer_order = 2,
  .visible = true,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbCostumeInfo sb_costumes2[] = {
  {(&sb_k10), 2, 2, 124.38199820277866, 92.37141805439056, 3.0001113213848383, 179.66, 153.402}
};
static const SbSoundInfo sb_sounds2[1];
static const SbVarInfo sb_vars2[1];
static const SbListInfo sb_lists2[1];
static const SbScriptInfo sb_scripts2[1];
static const SbSpriteInfo sb_sprite2 = {
  .name = (&sb_k4),
  .is_stage = false,
  .index = 2,
  .costume_count = 1,
  .costumes = sb_costumes2,
  .sound_count = 0,
  .sounds = sb_sounds2,
  .var_count = 0,
  .vars = sb_vars2,
  .list_count = 0,
  .lists = sb_lists2,
  .script_count = 0,
  .scripts = sb_scripts2,
  .static_vars = sb_v2,
  .static_lists = sb_l2,
  .x = 0.0,
  .y = 0.0,
  .direction = 0.0,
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
  &sb_sprite1,
  &sb_sprite2
};
static SbString *const sb_broadcast_names[1];
static const int32_t sb_broadcast_ids[] = {-1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[1];
static const SbAssetInfo sb_assets[] = {
  {0, 71},
  {71, 13782},
  {13853, 10934},
  {24787, 452608}
};
extern const uint8_t sb_asset_data[];
const SbProjectInfo sb_project = {
  .sprite_count = 3,
  .sprites = sb_sprites,
  .broadcast_count = 0,
  .broadcast_names = sb_broadcast_names,
  .broadcast_ids = sb_broadcast_ids,
  .backdrop_ids = sb_backdrop_ids,
  .has_edge_hats = false,
  .monitor_count = 0,
  .monitors = sb_monitors,
  .asset_count = 4,
  .assets = sb_assets,
  .asset_data = sb_asset_data,
  .font_asset = 3,
  .framerate = 30.0,
  .stage_width = 480,
  .stage_height = 360,
  .turbo = false,
  .fencing = true,
  .warp_timer = true,
  .misc_limits = true,
  .max_clones = 300,
  .list_limit = 200000,
  .title = (&sb_k12),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
