#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {100,105,115,99,97,114,100,32,110,101,115,116,105,110,103,32,50};
static SbString sb_k0 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {102};
static SbString sb_k1 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {103};
static SbString sb_k2 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {112,97,115,115,32,115,104,97,100,111,119,32,99,104,101,99,107,32,49};
static SbString sb_k3 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {100,105,115,99,97,114,100,32,115,104,97,100,111,119,32,50};
static SbString sb_k4 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {112,97,115,115,32,115,104,97,100,111,119,32,99,104,101,99,107,32,50};
static SbString sb_k5 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {112,97,115,115,32,115,104,97,100,111,119,32,99,104,101,99,107,32,51};
static SbString sb_k6 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {73,116,32,119,111,114,107,115,33};
static SbString sb_k7 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {112,108,97,110,32,56};
static SbString sb_k8 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {112,97,115,115,32,115,105,109,112,108,101,115,116};
static SbString sb_k9 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {52,50,45,53,52};
static SbString sb_k10 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {112,97,115,115,32,110,101,115,116,105,110,103,49};
static SbString sb_k11 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {112,97,115,115,32,102,105,98,32,49,50};
static SbString sb_k12 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {112,97,115,115,32,102,97,99,116,111,114,105,97,108,32,49,50};
static SbString sb_k13 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {112,97,115,115,32,100,101,102,97,117,108,116,32,114,101,116,117,114,110,32,118,97,108,117,101};
static SbString sb_k14 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {101,110,100};
static SbString sb_k15 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k16 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {116,101,109,112,111,114,97,114,121,32,114,101,116,117,114,110,32,118,97,108,117,101};
static SbString sb_k17 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {83,116,97,103,101};
static SbString sb_k18 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k19 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {83,112,114,105,116,101,49};
static SbString sb_k20 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k21 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {116,119,45,112,114,111,99,101,100,117,114,101,45,114,101,116,117,114,110,45,115,105,109,112,108,101};
static SbString sb_k22 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};

static double sb_p1_0w(SbTarget *self, double a0_0);
static double sb_p1_1w(SbTarget *self, double a0_0);
static double sb_p1_2w(SbTarget *self, double a0_0);
static SbValue sb_p1_3(SbTarget *self);
static SbValue sb_p1_4(SbTarget *self);
static double sb_p1_5(SbTarget *self, double a0_0, double a0_1);
static void sb_p1_6(SbTarget *self, SbValue a0_0, SbValue a0_1);
static SbValue sb_p1_7(SbTarget *self, double a0_0, double a0_1);
static SbValue sb_p1_8(SbTarget *self);

static double sb_p1_0w(SbTarget *self, double a0_0) {
  double t0 = a0_0;
  double t1 = sb_p1_2w(self, t0);
  double t2 = t1;
  return t2;
  return 0.0;
}

static double sb_p1_1w(SbTarget *self, double a0_0) {
  if ((a0_0 > 1.0)) {
    double t0 = a0_0;
    double t1 = (a0_0 - 1.0);
    double t2 = sb_p1_1w(self, t1);
    double t3 = (t0 * sb_nan0(t2));
    return t3;
  }
  double t4 = 1.0;
  return t4;
  return 0.0;
}

static double sb_p1_2w(SbTarget *self, double a0_0) {
  if ((a0_0 < 2.0)) {
    double t0 = a0_0;
    return t0;
  } else {
    double t1 = (a0_0 - 1.0);
    double t2 = sb_p1_2w(self, t1);
    double t3 = sb_nan0(t2);
    double t4 = (a0_0 - 2.0);
    double t5 = sb_p1_2w(self, t4);
    double t6 = (t3 + sb_nan0(t5));
    return t6;
  }
  return 0.0;
}

static SbValue sb_p1_3(SbTarget *self) {
  {
    goto x2;
    x2: ;
  }
  double r3 = 0.0;
  {
    r3 = (6.0 * 7.0);
    goto x3;
    x3: ;
  }
  SbString *t0 = sb_num_to_str(r3);
  double r4 = 0.0;
  {
    r4 = ((-1.0) * 54.0);
    goto x4;
    x4: ;
  }
  SbValue t1 = sb_str(sb_str_join(t0, sb_num_to_str(r4)));
  return t1;
  return sb_str(&sb_str_empty);
}

static SbValue sb_p1_4(SbTarget *self) {
  SbValue t0 = sb_str((&sb_k0));
  return t0;
  return sb_str(&sb_str_empty);
}

static double sb_p1_5(SbTarget *self, double a0_0, double a0_1) {
  double t0 = (a0_0 * a0_1);
  return t0;
  return 0.0;
}

static void sb_p1_6(SbTarget *self, SbValue a0_0, SbValue a0_1) {
  if ((sb_eq_plain(a0_0, (&sb_k1)) && sb_eq_plain(a0_1, (&sb_k2)))) {
    sb_say(self, sb_str((&sb_k3)), false);
  }
  SbValue r2 = sb_str(&sb_str_empty);
  {
    r2 = sb_str((&sb_k4));
    goto x2;
    x2: ;
  }
  sb_v0[0] = r2;
  if ((sb_eq_plain(a0_0, (&sb_k1)) && sb_eq_plain(a0_1, (&sb_k2)))) {
    sb_say(self, sb_str((&sb_k5)), false);
  }
  SbValue r3 = sb_str(&sb_str_empty);
  {
    r3 = sb_str((&sb_k4));
    goto x3;
    x3: ;
  }
  sb_v0[0] = r3;
  if ((sb_eq_plain(a0_0, (&sb_k1)) && sb_eq_plain(a0_1, (&sb_k2)))) {
    sb_say(self, sb_str((&sb_k6)), false);
  }
}

static SbValue sb_p1_7(SbTarget *self, double a0_0, double a0_1) {
  SbValue t0 = sb_str((&sb_k4));
  return t0;
  return sb_str(&sb_str_empty);
}

static SbValue sb_p1_8(SbTarget *self) {
  SbValue t0 = sb_str((&sb_k7));
  return t0;
  return sb_str(&sb_str_empty);
}

static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k8)), false);
  SbValue r1 = sb_str(&sb_str_empty);
  {
    r1 = sb_str((&sb_k7));
    goto x1;
    x1: ;
  }
  if (sb_eq_plain(r1, (&sb_k7))) {
    sb_say(self, sb_str((&sb_k9)), false);
  }
  SbValue r2 = sb_str(&sb_str_empty);
  {
    {
      goto x3;
      x3: ;
    }
    double r4 = 0.0;
    {
      r4 = (6.0 * 7.0);
      goto x4;
      x4: ;
    }
    SbString *t0 = sb_num_to_str(r4);
    double r5 = 0.0;
    {
      r5 = ((-1.0) * 54.0);
      goto x5;
      x5: ;
    }
    r2 = sb_str(sb_str_join(t0, sb_num_to_str(r5)));
    goto x2;
    x2: ;
  }
  if (sb_eq_plain(r2, (&sb_k10))) {
    sb_say(self, sb_str((&sb_k11)), false);
  }
  sb_warp_begin();
  double r6 = 0.0;
  {
    double t1 = 12.0;
    double t2 = sb_p1_2w(self, t1);
    r6 = t2;
    goto x6;
    x6: ;
  }
  if (sb_eq(sb_num(r6), sb_num(144.0))) {
    sb_say(self, sb_str((&sb_k12)), false);
  }
  sb_warp_begin();
  double t3 = sb_p1_1w(self, 12.0);
  if (sb_eq(sb_num(t3), sb_num(479001600.0))) {
    sb_say(self, sb_str((&sb_k13)), false);
  }
  {
    if ((sb_eq_plain(sb_str((&sb_k1)), (&sb_k1)) && sb_eq_plain(sb_str((&sb_k2)), (&sb_k2)))) {
      sb_say(self, sb_str((&sb_k3)), false);
    }
    SbValue r8 = sb_str(&sb_str_empty);
    {
      r8 = sb_str((&sb_k4));
      goto x8;
      x8: ;
    }
    sb_v0[0] = r8;
    if ((sb_eq_plain(sb_str((&sb_k1)), (&sb_k1)) && sb_eq_plain(sb_str((&sb_k2)), (&sb_k2)))) {
      sb_say(self, sb_str((&sb_k5)), false);
    }
    SbValue r9 = sb_str(&sb_str_empty);
    {
      r9 = sb_str((&sb_k4));
      goto x9;
      x9: ;
    }
    sb_v0[0] = r9;
    if ((sb_eq_plain(sb_str((&sb_k1)), (&sb_k1)) && sb_eq_plain(sb_str((&sb_k2)), (&sb_k2)))) {
      sb_say(self, sb_str((&sb_k6)), false);
    }
  }
  sb_v0[0] = sb_str((&sb_str_empty));
  if (sb_eq_plain(sb_v0[0], (&sb_str_empty))) {
    sb_say(self, sb_str((&sb_k14)), false);
  }
  sb_say(self, sb_str((&sb_k15)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k16), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k17), {0.0, (&sb_str_empty)}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k18),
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
  {(&sb_k19), 1, 2, 44.0, 44.0, 4.000025000156251, 87.99945, 88.00142}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k20),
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
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k17), .param = (&sb_k17), .opcode = (&sb_k21), .x = 5.0, .y = 59.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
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
  .broadcast_count = 0,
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
  .title = (&sb_k22),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
