#include "sb.h"

static SbValue sb_v0[2];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];
static SbValue sb_v2[1];
static SbList sb_l2[1];
static SbValue sb_v3[1];
static SbList sb_l3[1];

static const uint16_t sb_k0_c[] = {112,97,115,115,32,111,114,100,101,114,32,105,115,32,99,111,114,114,101,99,116,32,40,50,41};
static SbString sb_k0 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {102,97,105,108,32,111,114,100,101,114,32,105,115,32,105,110,99,111,114,114,101,99,116,32,50,32,33,61,32};
static SbString sb_k1 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,97,115,115,32,111,114,100,101,114,32,105,115,32,99,111,114,114,101,99,116,32,40,49,41};
static SbString sb_k2 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {102,97,105,108,32,111,114,100,101,114,32,105,115,32,105,110,99,111,114,114,101,99,116,32,49,32,33,61,32};
static SbString sb_k3 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {112,108,97,110,32,50};
static SbString sb_k4 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {101,110,100};
static SbString sb_k5 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k6 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {112,111,112};
static SbString sb_k7 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {111,114,100,101,114};
static SbString sb_k8 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {119,97,105,116};
static SbString sb_k9 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {83,116,97,103,101};
static SbString sb_k10 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k11 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {99,111,115,116,117,109,101,50};
static SbString sb_k12 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {109,101,111,119};
static SbString sb_k13 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {83,112,114,105,116,101,49};
static SbString sb_k14 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {83,112,114,105,116,101,50};
static SbString sb_k15 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {83,112,114,105,116,101,51};
static SbString sb_k16 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {111,114,100,101,114,45,108,105,98,114,97,114,121,45,114,101,118,101,114,115,101};
static SbString sb_k17 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};



static void sb_s1_0(SbTarget *self) {
  sb_v0[0].d = 0.0;
  sb_wait(sb_v0[1].d, false);
  sb_v0[0].d += 1.0;
  if ((sb_v0[0].d == 2.0)) {
    sb_say(self, sb_str((&sb_k0)), false);
  } else {
    sb_say(self, sb_str(sb_str_join((&sb_k1), sb_num_to_str(sb_v0[0].d))), false);
  }
}

static void sb_s2_0(SbTarget *self) {
  sb_v0[0].d = 0.0;
  sb_wait(sb_v0[1].d, false);
  sb_v0[0].d += 1.0;
  if ((sb_v0[0].d == 1.0)) {
    sb_say(self, sb_str((&sb_k2)), false);
  } else {
    sb_say(self, sb_str(sb_str_join((&sb_k3), sb_num_to_str(sb_v0[0].d))), false);
  }
}

static void sb_s3_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k4)), false);
  sb_wait(sb_v0[1].d, false);
  sb_wait(sb_v0[1].d, false);
  sb_wait(sb_v0[1].d, false);
  sb_say(self, sb_str((&sb_k5)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k6), 0, 1, 240.0, 180.0, 2.0, 480.0, 360.0}
};
static const SbSoundInfo sb_sounds0[] = {
  {(&sb_k7), 1, 3}
};
static const SbVarInfo sb_vars0[] = {
  {(&sb_k8), {2.0, NULL}, false},
  {(&sb_k9), {0.032, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k10),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 1,
  .sounds = sb_sounds0,
  .var_count = 2,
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
  {(&sb_k11), 2, 2, 46.18521819114685, 49.952999687194826, 3.9959838103352916, 92.84321899414063, 100.56997985839844},
  {(&sb_k12), 3, 2, 43.74748525619507, 53.952999925613405, 4.004228712354767, 89.40548248291016, 109.45297546386719}
};
static const SbSoundInfo sb_sounds1[] = {
  {(&sb_k13), 4, 3}
};
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k14),
  .is_stage = false,
  .index = 1,
  .costume_count = 2,
  .costumes = sb_costumes1,
  .sound_count = 1,
  .sounds = sb_sounds1,
  .var_count = 0,
  .vars = sb_vars1,
  .list_count = 0,
  .lists = sb_lists1,
  .script_count = 1,
  .scripts = sb_scripts1,
  .static_vars = sb_v1,
  .static_lists = sb_l1,
  .x = (-4.0),
  .y = (-24.0),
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

static const SbCostumeInfo sb_costumes2[] = {
  {(&sb_k11), 2, 2, 46.18521819114685, 49.952999687194826, 3.9959838103352916, 92.84321899414063, 100.56997985839844},
  {(&sb_k12), 3, 2, 43.74748525619507, 53.952999925613405, 4.004228712354767, 89.40548248291016, 109.45297546386719}
};
static const SbSoundInfo sb_sounds2[] = {
  {(&sb_k13), 4, 3}
};
static const SbVarInfo sb_vars2[1];
static const SbListInfo sb_lists2[1];
static const SbScriptInfo sb_scripts2[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s2_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite2 = {
  .name = (&sb_k15),
  .is_stage = false,
  .index = 2,
  .costume_count = 2,
  .costumes = sb_costumes2,
  .sound_count = 1,
  .sounds = sb_sounds2,
  .var_count = 0,
  .vars = sb_vars2,
  .list_count = 0,
  .lists = sb_lists2,
  .script_count = 1,
  .scripts = sb_scripts2,
  .static_vars = sb_v2,
  .static_lists = sb_l2,
  .x = 1.0,
  .y = 53.0,
  .direction = 90.0,
  .size = 100.0,
  .volume = 100.0,
  .current_costume = 0,
  .rotation_style = 0,
  .layer_order = 3,
  .visible = true,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbCostumeInfo sb_costumes3[] = {
  {(&sb_k11), 2, 2, 46.18521819114685, 49.952999687194826, 3.9959838103352916, 92.84321899414063, 100.56997985839844},
  {(&sb_k12), 3, 2, 43.74748525619507, 53.952999925613405, 4.004228712354767, 89.40548248291016, 109.45297546386719}
};
static const SbSoundInfo sb_sounds3[] = {
  {(&sb_k13), 4, 3}
};
static const SbVarInfo sb_vars3[1];
static const SbListInfo sb_lists3[1];
static const SbScriptInfo sb_scripts3[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s3_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite3 = {
  .name = (&sb_k16),
  .is_stage = false,
  .index = 3,
  .costume_count = 2,
  .costumes = sb_costumes3,
  .sound_count = 1,
  .sounds = sb_sounds3,
  .var_count = 0,
  .vars = sb_vars3,
  .list_count = 0,
  .lists = sb_lists3,
  .script_count = 1,
  .scripts = sb_scripts3,
  .static_vars = sb_v3,
  .static_lists = sb_l3,
  .x = (-195.0),
  .y = (-121.0),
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

static const SbSpriteInfo *const sb_sprites[] = {
  &sb_sprite0,
  &sb_sprite1,
  &sb_sprite2,
  &sb_sprite3
};
static SbString *const sb_broadcast_names[1];
static const int32_t sb_broadcast_ids[] = {-1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[1];
static const SbAssetInfo sb_assets[] = {
  {0, 13556},
  {13556, 560},
  {14116, 29492},
  {43608, 30181},
  {73789, 37420},
  {111209, 452608}
};
extern const uint8_t sb_asset_data[];
const SbProjectInfo sb_project = {
  .sprite_count = 4,
  .sprites = sb_sprites,
  .broadcast_count = 0,
  .broadcast_names = sb_broadcast_names,
  .broadcast_ids = sb_broadcast_ids,
  .backdrop_ids = sb_backdrop_ids,
  .has_edge_hats = false,
  .monitor_count = 0,
  .monitors = sb_monitors,
  .asset_count = 6,
  .assets = sb_assets,
  .asset_data = sb_asset_data,
  .font_asset = 5,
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
