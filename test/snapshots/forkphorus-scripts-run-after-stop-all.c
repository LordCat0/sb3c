#include "sb.h"

static SbValue sb_v0[2];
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
static const uint16_t sb_k4_c[] = {118,97,114,105,97,98,108,101,32,49,32,104,97,118,101,110,39,116,32,98,101,101,110,32,105,110,99,114,101,109,101,110,116,101,100};
static SbString sb_k4 = {35, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {118,97,114,105,97,98,108,101,32,49,32,103,111,116,32,105,110,99,114,101,109,101,110,116,101,100,32,109,117,108,116,105,112,108,101,32,116,105,109,101,115};
static SbString sb_k5 = {41, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {49};
static SbString sb_k6 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1.0, sb_k6_c};
static const uint16_t sb_k7_c[] = {51};
static SbString sb_k7 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 3.0, sb_k7_c};
static const uint16_t sb_k8_c[] = {83,116,97,103,101};
static SbString sb_k8 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {83,112,114,105,116,101,49};
static SbString sb_k9 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {50};
static SbString sb_k10 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 2.0, sb_k10_c};
static const uint16_t sb_k11_c[] = {49,108,111,111,112};
static SbString sb_k11 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {51,108,111,111,112};
static SbString sb_k12 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k13 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {102,111,114,107,112,104,111,114,117,115,45,115,99,114,105,112,116,115,45,114,117,110,45,97,102,116,101,114,45,115,116,111,112,45,97,108,108};
static SbString sb_k14 = {37, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};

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
  sb_broadcast_id(4);
}

static void sb_s1_1(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[1].d;
  while (!(v0 > 2.0)) {
    v0 += 1.0;
    if (sb_loop_busy(laps)) {
      sb_v0[1].d = v0;
      sb_yield();
      v0 = sb_v0[1].d;
    }
  }
  if ((sb_v0[0].d == 1.0)) {
    {
      sb_say(self, sb_str((&sb_k0)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k1), sb_to_str(sb_str((&sb_str_empty))))), false);
      sb_say(self, sb_str((&sb_k2)), false);
      sb_v0[1].d = v0;
      sb_stop_all();
    }
  } else {
    if ((sb_v0[0].d == 0.0)) {
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(sb_str((&sb_k4))))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[1].d = v0;
        sb_stop_all();
      }
    } else {
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(sb_str((&sb_k5))))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[1].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_v0[1].d = v0;
}

static void sb_s1_2(SbTarget *self) {
  sb_v0[0].d = 0.0;
  sb_v0[1].d = 0.0;
  sb_broadcast_id(1);
  sb_broadcast_id(0);
  sb_broadcast_id(2);
}

static void sb_s1_3(SbTarget *self) {
  sb_stop_all();
}

static void sb_s1_4(SbTarget *self) {
  sb_broadcast_id(3);
}

static void sb_s1_5(SbTarget *self) {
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
  {(&sb_str_empty), -1, 0, 0.0, 0.0, 1.0, 0.0, 0.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k6), {1.0, NULL}, false},
  {(&sb_k7), {3.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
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
  {(&sb_str_empty), -1, 0, 0.0, 0.0, 1.0, 0.0, 0.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 2, .fn = sb_s1_0, .predicate = NULL},
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 4, .fn = sb_s1_1, .predicate = NULL},
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_2, .predicate = NULL},
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 0, .fn = sb_s1_3, .predicate = NULL},
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 1, .fn = sb_s1_4, .predicate = NULL},
  {.hat = SB_HAT_BROADCAST, .restart = true, .edge = false, .match = 3, .fn = sb_s1_5, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k9),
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
  .script_count = 6,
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
  (&sb_k10),
  (&sb_k6),
  (&sb_k7),
  (&sb_k11),
  (&sb_k12)
};
static const int32_t sb_broadcast_ids[] = {0, 1, 2, 3, 4, -1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k6), .param = (&sb_k6), .opcode = (&sb_k13), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k7), .param = (&sb_k7), .opcode = (&sb_k13), .x = 5.0, .y = 32.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 452608}
};
extern const uint8_t sb_asset_data[];
const SbProjectInfo sb_project = {
  .sprite_count = 2,
  .sprites = sb_sprites,
  .broadcast_count = 5,
  .broadcast_names = sb_broadcast_names,
  .broadcast_ids = sb_broadcast_ids,
  .backdrop_ids = sb_backdrop_ids,
  .has_edge_hats = false,
  .monitor_count = 2,
  .monitors = sb_monitors,
  .asset_count = 1,
  .assets = sb_assets,
  .asset_data = sb_asset_data,
  .font_asset = 0,
  .framerate = 30.0,
  .stage_width = 480,
  .stage_height = 360,
  .turbo = false,
  .fencing = true,
  .warp_timer = true,
  .misc_limits = true,
  .max_clones = 300,
  .list_limit = 200000,
  .title = (&sb_k14),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
