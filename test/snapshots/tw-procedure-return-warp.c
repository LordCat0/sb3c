#include "sb.h"

static SbValue sb_v0[3];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {102,97,105,108,32,114,97,110,32,119,97,114,112};
static SbString sb_k0 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {110,111,110,32,119,97,114,112,58,32};
static SbString sb_k1 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,97,115,115,32,110,111,110,32,119,97,114,112,32,49};
static SbString sb_k2 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {97,98,99};
static SbString sb_k3 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {102,97,105,108,32,100,105,100,32,110,111,116,32,114,117,110,32,119,97,114,112};
static SbString sb_k4 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {119,97,114,112,58,32};
static SbString sb_k5 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {119,97,114,112,58,32,110,111,110,32,119,97,114,112,58,32,119,97,114,112,58,32,97,98,99};
static SbString sb_k6 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {112,97,115,115,32,110,111,110,32,119,97,114,112,32,97,110,100,32,119,97,114,112,32,109,105,120};
static SbString sb_k7 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {112,97,115,115,32,110,111,110,32,119,97,114,112,32,50};
static SbString sb_k8 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {112,108,97,110,32,51};
static SbString sb_k9 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {101,110,100};
static SbString sb_k10 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k11 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {116,101,109,112,111,114,97,114,121,32,114,101,116,117,114,110,32,118,97,108,117,101};
static SbString sb_k12 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {105};
static SbString sb_k13 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {101,120,116,101,114,110,97,108,32,102,114,97,109,101,32,99,111,117,110,116,101,114};
static SbString sb_k14 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {83,116,97,103,101};
static SbString sb_k15 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k16 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {83,112,114,105,116,101,49};
static SbString sb_k17 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {84,101,115,116,32,114,101,116,117,114,110,32,111,117,116,115,105,100,101,32,111,102,32,99,117,115,116,111,109,32,98,108,111,99,107};
static SbString sb_k18 = {35, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k19 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {116,119,45,112,114,111,99,101,100,117,114,101,45,114,101,116,117,114,110,45,119,97,114,112};
static SbString sb_k20 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};

static SbValue sb_p1_0(SbTarget *self, SbValue a0_0);
static void sb_p1_1(SbTarget *self);
static SbValue sb_p1_2w(SbTarget *self, SbValue a0_0);

static SbValue sb_p1_0(SbTarget *self, SbValue a0_0) {
  SB_LAPS(laps);
  sb_v0[2].d = 0.0;
  for (int64_t i0 = 5; i0 > 0; i0--) {
    sb_wait(0.0, false);
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
  }
  if ((sb_v0[2].d == 0.0)) {
    sb_say(self, sb_str((&sb_k0)), false);
  }
  SbValue t1 = sb_str(sb_str_join((&sb_k1), sb_to_str(a0_0)));
  return t1;
  return sb_str(&sb_str_empty);
}

static void sb_p1_1(SbTarget *self) {
  SB_LAPS(laps);
  sb_v0[2].d = 0.0;
  for (int64_t i0 = 5; i0 > 0; i0--) {
    sb_wait(0.0, false);
    if (sb_loop_busy(laps)) {
      sb_yield();
    } else {
      sb_quick_yield();
    }
  }
  if ((sb_v0[2].d == 5.0)) {
    sb_say(self, sb_str((&sb_k2)), false);
  }
  sb_warp_begin();
  SbValue r2 = sb_str(&sb_str_empty);
  {
    sb_v0[2].d = 0.0;
    for (int64_t i1 = 5; i1 > 0; i1--) {
      sb_wait(0.0, true);
      if (sb_warp_busy(laps)) {
        sb_warp_stuck();
      }
    }
    if (!(sb_v0[2].d == 0.0)) {
      sb_say(self, sb_str((&sb_k4)), false);
    }
    r2 = sb_str(sb_str_join((&sb_k5), sb_to_str(sb_str((&sb_k3)))));
    goto x2;
    x2: ;
  }
  SbValue t2 = r2;
  SbValue r3 = sb_str(&sb_str_empty);
  {
    sb_v0[2].d = 0.0;
    for (int64_t i3 = 5; i3 > 0; i3--) {
      sb_wait(0.0, false);
      if (sb_loop_busy(laps)) {
        sb_yield();
      } else {
        sb_quick_yield();
      }
    }
    if ((sb_v0[2].d == 0.0)) {
      sb_say(self, sb_str((&sb_k0)), false);
    }
    r3 = sb_str(sb_str_join((&sb_k1), sb_to_str(t2)));
    goto x3;
    x3: ;
  }
  SbValue t4 = r3;
  sb_warp_begin();
  SbValue r4 = sb_str(&sb_str_empty);
  {
    sb_v0[2].d = 0.0;
    for (int64_t i5 = 5; i5 > 0; i5--) {
      sb_wait(0.0, true);
      if (sb_warp_busy(laps)) {
        sb_warp_stuck();
      }
    }
    if (!(sb_v0[2].d == 0.0)) {
      sb_say(self, sb_str((&sb_k4)), false);
    }
    r4 = sb_str(sb_str_join((&sb_k5), sb_to_str(t4)));
    goto x4;
    x4: ;
  }
  if (sb_eq_plain(r4, (&sb_k6))) {
    sb_say(self, sb_str((&sb_k7)), false);
  }
  sb_v0[2].d = 0.0;
  for (int64_t i6 = 5; i6 > 0; i6--) {
    sb_wait(0.0, false);
    if (sb_loop_busy(laps)) {
      sb_yield();
    } else {
      sb_quick_yield();
    }
  }
  if ((sb_v0[2].d == 5.0)) {
    sb_say(self, sb_str((&sb_k8)), false);
  }
}

static SbValue sb_p1_2w(SbTarget *self, SbValue a0_0) {
  SB_LAPS(laps);
  sb_v0[2].d = 0.0;
  for (int64_t i0 = 5; i0 > 0; i0--) {
    sb_wait(0.0, true);
    if (sb_warp_busy(laps)) {
      sb_warp_stuck();
    }
  }
  if (!(sb_v0[2].d == 0.0)) {
    sb_say(self, sb_str((&sb_k4)), false);
  }
  SbValue t1 = sb_str(sb_str_join((&sb_k5), sb_to_str(a0_0)));
  return t1;
  return sb_str(&sb_str_empty);
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[2].d;
  v0 = 0.0;
  for (;;) {
    v0 += 1.0;
    sb_v0[2].d = v0;
    sb_wait((-1.0), false);
    v0 = sb_v0[2].d;
    if (sb_loop_busy(laps)) {
      sb_v0[2].d = v0;
      sb_yield();
      v0 = sb_v0[2].d;
    }
  }
  sb_v0[2].d = v0;
}

static void sb_s1_1(SbTarget *self) {
  SB_LAPS(laps);
  sb_say(self, sb_str((&sb_k9)), false);
  {
    sb_v0[2].d = 0.0;
    for (int64_t i0 = 5; i0 > 0; i0--) {
      sb_wait(0.0, false);
      if (sb_loop_busy(laps)) {
        sb_yield();
      } else {
        sb_quick_yield();
      }
    }
    if ((sb_v0[2].d == 5.0)) {
      sb_say(self, sb_str((&sb_k2)), false);
    }
    sb_warp_begin();
    SbValue r2 = sb_str(&sb_str_empty);
    {
      sb_v0[2].d = 0.0;
      for (int64_t i1 = 5; i1 > 0; i1--) {
        sb_wait(0.0, true);
        if (sb_warp_busy(laps)) {
          sb_warp_stuck();
        }
      }
      if (!(sb_v0[2].d == 0.0)) {
        sb_say(self, sb_str((&sb_k4)), false);
      }
      r2 = sb_str(sb_str_join((&sb_k5), sb_to_str(sb_str((&sb_k3)))));
      goto x2;
      x2: ;
    }
    SbValue t2 = r2;
    SbValue r3 = sb_str(&sb_str_empty);
    {
      sb_v0[2].d = 0.0;
      for (int64_t i3 = 5; i3 > 0; i3--) {
        sb_wait(0.0, false);
        if (sb_loop_busy(laps)) {
          sb_yield();
        } else {
          sb_quick_yield();
        }
      }
      if ((sb_v0[2].d == 0.0)) {
        sb_say(self, sb_str((&sb_k0)), false);
      }
      r3 = sb_str(sb_str_join((&sb_k1), sb_to_str(t2)));
      goto x3;
      x3: ;
    }
    SbValue t4 = r3;
    sb_warp_begin();
    SbValue r4 = sb_str(&sb_str_empty);
    {
      sb_v0[2].d = 0.0;
      for (int64_t i5 = 5; i5 > 0; i5--) {
        sb_wait(0.0, true);
        if (sb_warp_busy(laps)) {
          sb_warp_stuck();
        }
      }
      if (!(sb_v0[2].d == 0.0)) {
        sb_say(self, sb_str((&sb_k4)), false);
      }
      r4 = sb_str(sb_str_join((&sb_k5), sb_to_str(t4)));
      goto x4;
      x4: ;
    }
    if (sb_eq_plain(r4, (&sb_k6))) {
      sb_say(self, sb_str((&sb_k7)), false);
    }
    sb_v0[2].d = 0.0;
    for (int64_t i6 = 5; i6 > 0; i6--) {
      sb_wait(0.0, false);
      if (sb_loop_busy(laps)) {
        sb_yield();
      } else {
        sb_quick_yield();
      }
    }
    if ((sb_v0[2].d == 5.0)) {
      sb_say(self, sb_str((&sb_k8)), false);
    }
  }
  sb_stop_other_scripts(self);
  sb_say(self, sb_str((&sb_k10)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k11), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k12), {0.0, (&sb_str_empty)}, false},
  {(&sb_k13), {18.0, NULL}, false},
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
  .var_count = 3,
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
  {(&sb_k16), 1, 2, 44.0, 44.0, 4.000025000156251, 87.99945, 88.00142}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL},
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_1, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k17),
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
  .script_count = 2,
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
  (&sb_k18)
};
static const int32_t sb_broadcast_ids[] = {0, -1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k13), .param = (&sb_k13), .opcode = (&sb_k19), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 2, .mode = 0, .label = (&sb_k14), .param = (&sb_k14), .opcode = (&sb_k19), .x = 5.0, .y = 32.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k12), .param = (&sb_k12), .opcode = (&sb_k19), .x = 5.0, .y = 59.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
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
  .broadcast_count = 1,
  .broadcast_names = sb_broadcast_names,
  .broadcast_ids = sb_broadcast_ids,
  .backdrop_ids = sb_backdrop_ids,
  .has_edge_hats = false,
  .monitor_count = 3,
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
  .title = (&sb_k20),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
