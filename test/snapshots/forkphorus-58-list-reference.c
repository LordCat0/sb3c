#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[2];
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
static const uint16_t sb_k4_c[] = {111,117,116,112,117,116,32,108,101,110,103,116,104,32,61,32,49};
static SbString sb_k4 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {100,97,116,97,32,108,101,110,103,116,104,32,61,32,48};
static SbString sb_k5 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {111,117,116,112,117,116,32,105,116,101,109,32,49};
static SbString sb_k6 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k7 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {112,111,112};
static SbString sb_k8 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {100,97,116,97};
static SbString sb_k9 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {111,117,116,112,117,116};
static SbString sb_k10 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {83,116,97,103,101};
static SbString sb_k11 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k12 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {83,112,114,105,116,101,49};
static SbString sb_k13 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k14 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {102,111,114,107,112,104,111,114,117,115,45,53,56,45,108,105,115,116,45,114,101,102,101,114,101,110,99,101};
static SbString sb_k15 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};

static void sb_p1_0(SbTarget *self, SbValue a0_0);
static void sb_p1_1(SbTarget *self, SbValue a0_0);
static void sb_p1_2(SbTarget *self, SbValue a0_0, SbValue a0_1);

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

static void sb_p1_2(SbTarget *self, SbValue a0_0, SbValue a0_1) {
  if (!sb_to_bool(a0_0)) {
    SbValue t0 = a0_1;
    {
      sb_say(self, sb_str((&sb_k0)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t0))), false);
      sb_say(self, sb_str((&sb_k2)), false);
      sb_stop_all();
    }
  }
}

static void sb_s1_0(SbTarget *self) {
  sb_list_clear((&sb_l0[0]));
  sb_list_clear((&sb_l0[1]));
  sb_list_push((&sb_l0[0]), sb_num(3.0));
  sb_list_push((&sb_l0[0]), sb_num(2.0));
  sb_list_push((&sb_l0[0]), sb_num(8.0));
  sb_list_push((&sb_l0[0]), sb_num(4.0));
  sb_list_push((&sb_l0[1]), sb_str(sb_list_contents((&sb_l0[0]))));
  sb_list_clear((&sb_l0[0]));
  SbValue t0 = sb_bool(((double)(&sb_l0[1])->len == 1.0));
  {
    if (!sb_to_bool(t0)) {
      SbValue t1 = sb_str((&sb_k4));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t1))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t2 = sb_bool(((double)(&sb_l0[0])->len == 0.0));
  {
    if (!sb_to_bool(t2)) {
      SbValue t3 = sb_str((&sb_k5));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t3))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t4 = sb_bool(sb_eq(sb_list_get((&sb_l0[1]), 1.0), sb_num(3284.0)));
  {
    if (!sb_to_bool(t4)) {
      SbValue t5 = sb_str((&sb_k6));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t5))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  {
    sb_say(self, sb_str((&sb_k0)), false);
    sb_say(self, sb_str(sb_str_join((&sb_k1), sb_to_str(sb_str((&sb_str_empty))))), false);
    sb_say(self, sb_str((&sb_k2)), false);
    sb_stop_all();
  }
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k7), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[] = {
  {(&sb_k8), 1, 3}
};
static const SbVarInfo sb_vars0[1];
static const double sb_items0_1[] = {
  3284.0
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k9), NULL, NULL, 0},
  {(&sb_k10), NULL, sb_items0_1, 1}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k11),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 1,
  .sounds = sb_sounds0,
  .var_count = 0,
  .vars = sb_vars0,
  .list_count = 2,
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
  {(&sb_k12), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k13),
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
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k9), .param = (&sb_k9), .opcode = (&sb_k14), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 1, .mode = 3, .label = (&sb_k10), .param = (&sb_k10), .opcode = (&sb_k14), .x = 155.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 71},
  {71, 560},
  {631, 452608}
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
  .title = (&sb_k15),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
