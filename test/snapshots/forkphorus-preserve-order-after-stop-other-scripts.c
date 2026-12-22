#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,49};
static SbString sb_k0 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {112,97,115,115,32};
static SbString sb_k1 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {101,110,100};
static SbString sb_k2 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {102,97,105,108,32};
static SbString sb_k3 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k4 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {111,114,100,101,114};
static SbString sb_k5 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {83,116,97,103,101};
static SbString sb_k6 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k7 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {83,112,114,105,116,101,49};
static SbString sb_k8 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {49};
static SbString sb_k9 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1.0, sb_k9_c};
static const uint16_t sb_k10_c[] = {50};
static SbString sb_k10 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 2.0, sb_k10_c};
static const uint16_t sb_k11_c[] = {51};
static SbString sb_k11 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 3.0, sb_k11_c};
static const uint16_t sb_k12_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k12 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {102,111,114,107,112,104,111,114,117,115,45,112,114,101,115,101,114,118,101,45,111,114,100,101,114,45,97,102,116,101,114,45,115,116,111,112,45,111,116,104,101,114,45,115,99,114,105,112,116,115};
static SbString sb_k13 = {50, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};

static void sb_p1_0(SbTarget *self, SbValue a0_0);
static void sb_p1_1(SbTarget *self, SbValue a0_0);

static void sb_p1_0(SbTarget *self, SbValue a0_0) {
  sb_say(self, sb_str((&sb_k0)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k1), sb_to_str(a0_0))), false);
  sb_say(self, sb_str((&sb_k2)), false);
  sb_stop_all();
}

static void sb_p1_1(SbTarget *self, SbValue a0_0) {
  sb_say(self, sb_str((&sb_k0)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(a0_0))), false);
  sb_say(self, sb_str((&sb_k2)), false);
  sb_stop_all();
}

static void sb_s1_0(SbTarget *self) {
  sb_broadcast_id(2);
  sb_broadcast_id(0);
  sb_broadcast_id(1);
  sb_stop_other_scripts(self);
  sb_list_clear((&sb_l0[0]));
  sb_broadcast_id(0);
  sb_broadcast_id(1);
  sb_broadcast_id(2);
  sb_wait(0.0, false);
  if (sb_eq(sb_str(sb_list_contents((&sb_l0[0]))), sb_num(312.0))) {
    {
      sb_say(self, sb_str((&sb_k0)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k1), sb_to_str(sb_str((&sb_str_empty))))), false);
      sb_say(self, sb_str((&sb_k2)), false);
      sb_stop_all();
    }
  } else {
    {
      sb_say(self, sb_str((&sb_k0)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(sb_str((&sb_str_empty))))), false);
      sb_say(self, sb_str((&sb_k2)), false);
      sb_stop_all();
    }
  }
}

static void sb_s1_1(SbTarget *self) {
  sb_list_push((&sb_l0[0]), sb_num(1.0));
}

static void sb_s1_2(SbTarget *self) {
  sb_list_push((&sb_l0[0]), sb_num(2.0));
}

static void sb_s1_3(SbTarget *self) {
  sb_list_push((&sb_l0[0]), sb_num(3.0));
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k4), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[1];
static const double sb_items0_0[] = {
  3.0, 1.0, 2.0
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k5), NULL, sb_items0_0, 3}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k6),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 0,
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
  {(&sb_k7), 1, 2, 44.0, 44.0, 4.000025000156251, 87.99945, 88.00142}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL},
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 0, .fn = sb_s1_1, .predicate = NULL},
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 1, .fn = sb_s1_2, .predicate = NULL},
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 2, .fn = sb_s1_3, .predicate = NULL}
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
  .script_count = 4,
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
static SbString *const sb_broadcast_names[] = {
  (&sb_k9),
  (&sb_k10),
  (&sb_k11)
};
static const int32_t sb_broadcast_ids[] = {0, 1, 2, -1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k5), .param = (&sb_k5), .opcode = (&sb_k12), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 71},
  {71, 7636},
  {7707, 452608}
};
extern const uint8_t sb_asset_data[];
const SbProjectInfo sb_project = {
  .sprite_count = 2,
  .sprites = sb_sprites,
  .broadcast_count = 3,
  .broadcast_names = sb_broadcast_names,
  .broadcast_ids = sb_broadcast_ids,
  .backdrop_ids = sb_backdrop_ids,
  .has_edge_hats = false,
  .monitor_count = 1,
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
