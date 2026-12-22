#include "sb.h"

static SbValue sb_v0[8];
static SbList sb_l0[1];
static SbValue sb_v1[4];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,48};
static SbString sb_k0 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {101,110,100};
static SbString sb_k1 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k2 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {73,78,84,69,78,83,73,84,89};
static SbString sb_k3 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {68,69,76,65,89,32,77,73,78};
static SbString sb_k4 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {48,46,48,51,48};
static SbString sb_k5 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.03, sb_k5_c};
static const uint16_t sb_k6_c[] = {68,69,76,65,89,32,77,65,88};
static SbString sb_k6 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {51,46,48,48,48};
static SbString sb_k7 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, 3.0, sb_k7_c};
static const uint16_t sb_k8_c[] = {70,88,32,76,69,78};
static SbString sb_k8 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {51,46,50,49};
static SbString sb_k9 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, 3.21, sb_k9_c};
static const uint16_t sb_k10_c[] = {70,88};
static SbString sb_k10 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {73,110,116,114,111};
static SbString sb_k11 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {108,111,99,107};
static SbString sb_k12 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {89};
static SbString sb_k13 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {100,101,98,117,103};
static SbString sb_k14 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {83,116,97,103,101};
static SbString sb_k15 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k16 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {105};
static SbString sb_k17 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {95,102,114,97,109,101,115,32,100,111,110,101};
static SbString sb_k18 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {95,102,114,97,109,101,115};
static SbString sb_k19 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {95,76,82,32,98,97,108,97,110,99,101};
static SbString sb_k20 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {65,112,112,108,101};
static SbString sb_k21 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {65,112,112,108,101,58,32,95,76,82,32,98,97,108,97,110,99,101};
static SbString sb_k22 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k23 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {116,119,45,112,114,111,99,101,100,117,114,101,45,112,114,111,116,111,116,121,112,101,45,101,120,105,115,116,115,45,98,117,116,45,110,111,116,45,100,101,102,105,110,105,116,105,111,110,45,53,52,57,49,54,48,56,52,51};
static SbString sb_k24 = {58, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};



static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k0)), false);
  sb_say(self, sb_str((&sb_k1)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k2), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k3), {100.0, NULL}, false},
  {(&sb_k4), {0.0, (&sb_k5)}, false},
  {(&sb_k6), {0.0, (&sb_k7)}, false},
  {(&sb_k8), {0.0, (&sb_k9)}, false},
  {(&sb_k10), {0.0, (&sb_k11)}, false},
  {(&sb_k12), {1.0, NULL}, false},
  {(&sb_k13), {(-40.0), NULL}, false},
  {(&sb_k14), {155.0, NULL}, false}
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
  .var_count = 8,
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
  {(&sb_k16), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[] = {
  {(&sb_k17), {1.0, NULL}, false},
  {(&sb_k18), {96.0, NULL}, false},
  {(&sb_k19), {96.0, NULL}, false},
  {(&sb_k20), {(-99.9999999999999), NULL}, false}
};
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k21),
  .is_stage = false,
  .index = 1,
  .costume_count = 1,
  .costumes = sb_costumes1,
  .sound_count = 0,
  .sounds = sb_sounds1,
  .var_count = 4,
  .vars = sb_vars1,
  .list_count = 0,
  .lists = sb_lists1,
  .script_count = 1,
  .scripts = sb_scripts1,
  .static_vars = sb_v1,
  .static_lists = sb_l1,
  .x = 0.0,
  .y = 30.0,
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
  {.kind = 0, .sprite = 1, .index = 3, .mode = 0, .label = (&sb_k22), .param = (&sb_k20), .opcode = (&sb_k23), .x = 0.0, .y = 0.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 0, .mode = 2, .label = (&sb_k3), .param = (&sb_k3), .opcode = (&sb_k23), .x = 0.0, .y = 0.0, .width = 0.0, .height = 0.0, .slider_min = 75.0, .slider_max = 500.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k4), .param = (&sb_k4), .opcode = (&sb_k23), .x = 5.0, .y = 76.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 2, .mode = 0, .label = (&sb_k6), .param = (&sb_k6), .opcode = (&sb_k23), .x = 5.0, .y = 104.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 3, .mode = 0, .label = (&sb_k8), .param = (&sb_k8), .opcode = (&sb_k23), .x = 5.0, .y = 76.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 4, .mode = 0, .label = (&sb_k10), .param = (&sb_k10), .opcode = (&sb_k23), .x = 5.0, .y = 76.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 5, .mode = 0, .label = (&sb_k12), .param = (&sb_k12), .opcode = (&sb_k23), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 6, .mode = 0, .label = (&sb_k13), .param = (&sb_k13), .opcode = (&sb_k23), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 7, .mode = 0, .label = (&sb_k14), .param = (&sb_k14), .opcode = (&sb_k23), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true}
};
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
  .monitor_count = 9,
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
