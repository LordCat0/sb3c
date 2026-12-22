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
static const uint16_t sb_k4_c[] = {52};
static SbString sb_k4 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 4.0, sb_k4_c};
static const uint16_t sb_k5_c[] = {99,110,61,52};
static SbString sb_k5 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {99,35,61,50};
static SbString sb_k6 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {51};
static SbString sb_k7 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 3.0, sb_k7_c};
static const uint16_t sb_k8_c[] = {99,111,115,116,117,109,101,51};
static SbString sb_k8 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {99,110,61,99,111,115,116,117,109,101,51};
static SbString sb_k9 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {99,35,61,51};
static SbString sb_k10 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {99,111,115,116,117,109,101,52};
static SbString sb_k11 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {99,110,61,99,111,115,116,117,109,101,52};
static SbString sb_k12 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {99,35,61,52};
static SbString sb_k13 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {98,110,61,52};
static SbString sb_k14 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {98,35,61,50};
static SbString sb_k15 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {98,97,99,107,100,114,111,112,51};
static SbString sb_k16 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {99,110,61,98,97,99,107,100,114,111,112,51};
static SbString sb_k17 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {98,97,99,107,100,114,111,112,52};
static SbString sb_k18 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {98,110,61,98,97,99,107,100,114,111,112,52};
static SbString sb_k19 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {98,35,61,52};
static SbString sb_k20 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k21 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {99,111,115,116,117,109,101};
static SbString sb_k22 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {83,116,97,103,101};
static SbString sb_k23 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k24 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {83,112,114,105,116,101,49};
static SbString sb_k25 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k26 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {102,111,114,107,112,104,111,114,117,115,45,50,54,52,45,115,101,116,67,111,115,116,117,109,101};
static SbString sb_k27 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};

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
  sb_v0[0] = sb_str((&sb_k4));
  sb_set_costume(self, sb_v0[0]);
  SbValue t0 = sb_bool(sb_eq(sb_str(sb_costume_name(self)), sb_num(4.0)));
  {
    if (!sb_to_bool(t0)) {
      SbValue t1 = sb_str((&sb_k5));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t1))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t2 = sb_bool((sb_costume_number(self) == 2.0));
  {
    if (!sb_to_bool(t2)) {
      SbValue t3 = sb_str((&sb_k6));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t3))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = sb_str((&sb_k7));
  sb_set_costume(self, sb_v0[0]);
  SbValue t4 = sb_bool(sb_eq_plain(sb_str(sb_costume_name(self)), (&sb_k8)));
  {
    if (!sb_to_bool(t4)) {
      SbValue t5 = sb_str((&sb_k9));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t5))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t6 = sb_bool((sb_costume_number(self) == 3.0));
  {
    if (!sb_to_bool(t6)) {
      SbValue t7 = sb_str((&sb_k10));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t7))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = sb_str(sb_str_join((&sb_str_empty), (&sb_k4)));
  sb_set_costume(self, sb_v0[0]);
  SbValue t8 = sb_bool(sb_eq(sb_str(sb_costume_name(self)), sb_num(4.0)));
  {
    if (!sb_to_bool(t8)) {
      SbValue t9 = sb_str((&sb_k5));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t9))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t10 = sb_bool((sb_costume_number(self) == 2.0));
  {
    if (!sb_to_bool(t10)) {
      SbValue t11 = sb_str((&sb_k6));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t11))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = sb_num((4.0 * 1.0));
  sb_set_costume(self, sb_v0[0]);
  SbValue t12 = sb_bool(sb_eq_plain(sb_str(sb_costume_name(self)), (&sb_k11)));
  {
    if (!sb_to_bool(t12)) {
      SbValue t13 = sb_str((&sb_k12));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t13))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t14 = sb_bool((sb_costume_number(self) == 4.0));
  {
    if (!sb_to_bool(t14)) {
      SbValue t15 = sb_str((&sb_k13));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t15))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = sb_str((&sb_k4));
  sb_set_backdrop(sb_v0[0], false, false);
  SbValue t16 = sb_bool(sb_eq(sb_str(sb_backdrop_name()), sb_num(4.0)));
  {
    if (!sb_to_bool(t16)) {
      SbValue t17 = sb_str((&sb_k14));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t17))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t18 = sb_bool((sb_backdrop_number() == 2.0));
  {
    if (!sb_to_bool(t18)) {
      SbValue t19 = sb_str((&sb_k15));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t19))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = sb_str((&sb_k7));
  sb_set_backdrop(sb_v0[0], false, false);
  SbValue t20 = sb_bool(sb_eq_plain(sb_str(sb_backdrop_name()), (&sb_k16)));
  {
    if (!sb_to_bool(t20)) {
      SbValue t21 = sb_str((&sb_k17));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t21))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t22 = sb_bool((sb_backdrop_number() == 3.0));
  {
    if (!sb_to_bool(t22)) {
      SbValue t23 = sb_str((&sb_k10));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t23))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = sb_str(sb_str_join((&sb_str_empty), (&sb_k4)));
  sb_set_backdrop(sb_v0[0], false, false);
  SbValue t24 = sb_bool(sb_eq(sb_str(sb_backdrop_name()), sb_num(4.0)));
  {
    if (!sb_to_bool(t24)) {
      SbValue t25 = sb_str((&sb_k14));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t25))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t26 = sb_bool((sb_backdrop_number() == 2.0));
  {
    if (!sb_to_bool(t26)) {
      SbValue t27 = sb_str((&sb_k15));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t27))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = sb_num((4.0 * 1.0));
  sb_set_backdrop(sb_v0[0], false, false);
  SbValue t28 = sb_bool(sb_eq_plain(sb_str(sb_backdrop_name()), (&sb_k18)));
  {
    if (!sb_to_bool(t28)) {
      SbValue t29 = sb_str((&sb_k19));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t29))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t30 = sb_bool((sb_backdrop_number() == 4.0));
  {
    if (!sb_to_bool(t30)) {
      SbValue t31 = sb_str((&sb_k20));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t31))), false);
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
  {(&sb_k21), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0},
  {(&sb_k4), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0},
  {(&sb_k16), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0},
  {(&sb_k18), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k22), {4.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k23),
  .is_stage = true,
  .index = 0,
  .costume_count = 4,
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
  .current_costume = 3,
  .rotation_style = 0,
  .layer_order = 0,
  .visible = true,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbCostumeInfo sb_costumes1[] = {
  {(&sb_k24), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0},
  {(&sb_k4), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0},
  {(&sb_k8), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0},
  {(&sb_k11), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k25),
  .is_stage = false,
  .index = 1,
  .costume_count = 4,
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
  .current_costume = 3,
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
static const int32_t sb_backdrop_ids[] = {0, 1, 2, 3, -1};
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k22), .param = (&sb_k22), .opcode = (&sb_k26), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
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
  .monitor_count = 1,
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
  .title = (&sb_k27),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
