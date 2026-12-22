#include "sb.h"

static SbValue sb_v0[2];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {105,110,105,116,105,97,108};
static SbString sb_k0 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {112,97,115,115,32,114,101,99,117,114,115,105,110,103,32,98,101,116,119,101,101,110,32,99,97,108,108,115,32,121,105,101,108,100,115,32,102,105,110,97,108};
static SbString sb_k1 = {41, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {102,97,105,108,32,114,101,99,117,114,115,105,110,103,32,98,101,116,119,101,101,110,32,99,97,108,108,115,32,121,105,101,108,100,115,32,102,105,110,97,108};
static SbString sb_k2 = {41, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {112,97,115,115,32,114,101,99,117,114,115,105,110,103,32,98,101,116,119,101,101,110,32,99,97,108,108,115,32,121,105,101,108,100,115,32};
static SbString sb_k3 = {36, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {102,97,105,108,32,114,101,99,117,114,115,105,110,103,32,98,101,116,119,101,101,110,32,99,97,108,108,115,32,121,105,101,108,100,115,32};
static SbString sb_k4 = {36, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {99,104,105,108,100,32,49};
static SbString sb_k5 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {99,104,105,108,100,32,50};
static SbString sb_k6 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {99,104,105,108,100,32,51};
static SbString sb_k7 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {99,104,105,108,100,32,52};
static SbString sb_k8 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {99,104,105,108,100,32,53};
static SbString sb_k9 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {99,104,105,108,100,32,54};
static SbString sb_k10 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {99,104,105,108,100,32,55};
static SbString sb_k11 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {49,47,99,104,105,108,100,32,52};
static SbString sb_k12 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,49};
static SbString sb_k13 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {49,47,99,104,105,108,100,32,53};
static SbString sb_k14 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,50};
static SbString sb_k15 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {50,47,99,104,105,108,100,32,54};
static SbString sb_k16 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,51};
static SbString sb_k17 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {50,47,99,104,105,108,100,32,51};
static SbString sb_k18 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,52};
static SbString sb_k19 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {51,47,99,104,105,108,100,32,50};
static SbString sb_k20 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,53};
static SbString sb_k21 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {51,47,99,104,105,108,100,32,55};
static SbString sb_k22 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,54};
static SbString sb_k23 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {52,47,99,104,105,108,100,32,49};
static SbString sb_k24 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,55};
static SbString sb_k25 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {112,97,115,115,32,114,101,99,117,114,115,101,32,97,114,103,32,111,114,100,101,114,32,45,32,108,101,110,103,116,104,32,105,115,32,99,111,114,114,101,99,116};
static SbString sb_k26 = {42, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {47};
static SbString sb_k27 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {112,108,97,110,32,49,56};
static SbString sb_k28 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {112,97,115,115,32,110,111,110,32,119,97,114,112,32,114,101,99,117,114,115,105,111,110,32,121,105,101,108,100,115};
static SbString sb_k29 = {30, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {112,97,115,115,32,119,97,114,112,32,114,101,99,117,114,115,105,111,110,32,100,111,101,115,32,110,111,116,32,121,105,101,108,100};
static SbString sb_k30 = {34, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {112,97,115,115,32,110,111,110,32,119,97,114,112,32,102,105,98,32,121,105,101,108,100,101,100};
static SbString sb_k31 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {101,110,100};
static SbString sb_k32 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k32_c};
static const uint16_t sb_k33_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k33 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k33_c};
static const uint16_t sb_k34_c[] = {116,101,109,112,111,114,97,114,121,32,114,101,116,117,114,110,32,118,97,108,117,101};
static SbString sb_k34 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {101,120,116,101,114,110,97,108,32,102,114,97,109,101,32,99,111,117,110,116,101,114};
static SbString sb_k35 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};
static const uint16_t sb_k36_c[] = {108,111,103};
static SbString sb_k36 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k36_c};
static const uint16_t sb_k37_c[] = {83,116,97,103,101};
static SbString sb_k37 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k37_c};
static const uint16_t sb_k38_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k38 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k38_c};
static const uint16_t sb_k39_c[] = {83,112,114,105,116,101,49};
static SbString sb_k39 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k39_c};
static const uint16_t sb_k40_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k40 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k40_c};
static const uint16_t sb_k41_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k41 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k41_c};
static const uint16_t sb_k42_c[] = {116,119,45,112,114,111,99,101,100,117,114,101,45,114,101,116,117,114,110,45,114,101,99,117,114,115,105,111,110};
static SbString sb_k42 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k42_c};

static SbValue sb_p1_0w(SbTarget *self, double a0_0);
static void sb_p1_1(SbTarget *self, SbValue a0_0);
static void sb_p1_2(SbTarget *self, SbValue a0_0, SbValue a0_1, SbValue a0_2, SbValue a0_3);
static double sb_p1_3(SbTarget *self, double a0_0);
static SbValue sb_p1_4(SbTarget *self, double a0_0);

static SbValue sb_p1_0w(SbTarget *self, double a0_0) {
  if ((a0_0 > 0.0)) {
    double t0 = (a0_0 - 1.0);
    SbValue t1 = sb_p1_0w(self, t0);
    SbValue t2 = t1;
    return t2;
  }
  return sb_str(&sb_str_empty);
}

static void sb_p1_1(SbTarget *self, SbValue a0_0) {
  SB_LAPS(laps);
  if (sb_eq_plain(a0_0, (&sb_k0))) {
    sb_v0[1].d = 0.0;
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_1(self, sb_num(1.0));
    double t0 = sb_str_to_num((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_1(self, sb_num(1.0));
    double t1 = sb_str_to_num((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_1(self, sb_num(2.0));
    double t2 = sb_str_to_num((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_1(self, sb_num(2.0));
    double t3 = sb_str_to_num((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_1(self, sb_num(3.0));
    double t4 = sb_str_to_num((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_1(self, sb_num(3.0));
    sb_v0[0] = sb_num((t0 + (t1 + (t2 + (t3 + (t4 + sb_str_to_num((&sb_str_empty))))))));
    if ((sb_v0[1].d == 3.0)) {
      sb_say(self, sb_str((&sb_k1)), false);
    } else {
      sb_say(self, sb_str((&sb_k2)), false);
    }
  } else {
    if (sb_eq(sb_num(sb_v0[1].d), a0_0)) {
      sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(a0_0))), false);
    } else {
      sb_say(self, sb_str(sb_str_join((&sb_k4), sb_to_str(a0_0))), false);
    }
  }
}

static void sb_p1_2(SbTarget *self, SbValue a0_0, SbValue a0_1, SbValue a0_2, SbValue a0_3) {
  SB_LAPS(laps);
  if (sb_eq_plain(a0_0, (&sb_k0))) {
    sb_list_clear((&sb_l0[0]));
    sb_v0[1].d = 0.0;
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_2(self, sb_str((&sb_k8)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)));
    SbValue t0 = sb_str((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_2(self, sb_str((&sb_k9)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)));
    SbValue t1 = sb_str((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_2(self, sb_str((&sb_k10)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)));
    SbValue t2 = sb_str((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_2(self, sb_str((&sb_k7)), t0, t1, t2);
    SbValue t3 = sb_str((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_2(self, sb_str((&sb_k6)), t3, sb_str((&sb_str_empty)), sb_str((&sb_str_empty)));
    SbValue t4 = sb_str((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_2(self, sb_str((&sb_k11)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)));
    SbValue t5 = sb_str((&sb_str_empty));
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    sb_p1_2(self, sb_str((&sb_k5)), t4, sb_str((&sb_str_empty)), t5);
    sb_v0[0] = sb_str((&sb_str_empty));
    if (sb_eq_plain(sb_list_get((&sb_l0[0]), 1.0), (&sb_k12))) {
      sb_say(self, sb_str((&sb_k13)), false);
    }
    if (sb_eq_plain(sb_list_get((&sb_l0[0]), 2.0), (&sb_k14))) {
      sb_say(self, sb_str((&sb_k15)), false);
    }
    if (sb_eq_plain(sb_list_get((&sb_l0[0]), 3.0), (&sb_k16))) {
      sb_say(self, sb_str((&sb_k17)), false);
    }
    if (sb_eq_plain(sb_list_get((&sb_l0[0]), 4.0), (&sb_k18))) {
      sb_say(self, sb_str((&sb_k19)), false);
    }
    if (sb_eq_plain(sb_list_get((&sb_l0[0]), 5.0), (&sb_k20))) {
      sb_say(self, sb_str((&sb_k21)), false);
    }
    if (sb_eq_plain(sb_list_get((&sb_l0[0]), 6.0), (&sb_k22))) {
      sb_say(self, sb_str((&sb_k23)), false);
    }
    if (sb_eq_plain(sb_list_get((&sb_l0[0]), 7.0), (&sb_k24))) {
      sb_say(self, sb_str((&sb_k25)), false);
    }
    if (((double)(&sb_l0[0])->len == 7.0)) {
      sb_say(self, sb_str((&sb_k26)), false);
    }
  } else {
    sb_list_push((&sb_l0[0]), sb_str(sb_str_join(sb_num_to_str(sb_v0[1].d), sb_str_join((&sb_k27), sb_to_str(a0_0)))));
  }
}

static double sb_p1_3(SbTarget *self, double a0_0) {
  SB_LAPS(laps);
  if ((a0_0 < 2.0)) {
    double t0 = a0_0;
    return t0;
  } else {
    double t1 = (a0_0 - 1.0);
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    double t2 = sb_p1_3(self, t1);
    double t3 = sb_nan0(t2);
    double t4 = (a0_0 - 2.0);
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    double t5 = sb_p1_3(self, t4);
    double t6 = (t3 + sb_nan0(t5));
    return t6;
  }
  return 0.0;
}

static SbValue sb_p1_4(SbTarget *self, double a0_0) {
  SB_LAPS(laps);
  if ((a0_0 > 0.0)) {
    double t0 = (a0_0 - 1.0);
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
    SbValue t1 = sb_p1_4(self, t0);
    SbValue t2 = t1;
    return t2;
  }
  return sb_str(&sb_str_empty);
}

static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k28)), false);
  sb_v0[1].d = 0.0;
  SbValue t0 = sb_p1_4(self, 8.0);
  sb_v0[0] = t0;
  if ((sb_v0[1].d == 4.0)) {
    sb_say(self, sb_str((&sb_k29)), false);
  }
  sb_v0[1].d = 0.0;
  sb_warp_begin();
  SbValue t1 = sb_p1_0w(self, 8.0);
  sb_v0[0] = t1;
  if ((sb_v0[1].d == 0.0)) {
    sb_say(self, sb_str((&sb_k30)), false);
  }
  sb_v0[1].d = 0.0;
  double t2 = sb_p1_3(self, 7.0);
  sb_v0[0] = sb_num(t2);
  if ((sb_v0[1].d == 20.0)) {
    sb_say(self, sb_str((&sb_k31)), false);
  }
  sb_p1_1(self, sb_str((&sb_k0)));
  sb_p1_2(self, sb_str((&sb_k0)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)), sb_str((&sb_str_empty)));
  sb_stop_other_scripts(self);
  sb_say(self, sb_str((&sb_k32)), false);
}

static void sb_s1_1(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[1].d;
  v0 = 0.0;
  for (;;) {
    v0 += 1.0;
    sb_v0[1].d = v0;
    sb_wait((-1.0), false);
    v0 = sb_v0[1].d;
    if (sb_loop_busy(laps)) {
      sb_v0[1].d = v0;
      sb_yield();
      v0 = sb_v0[1].d;
    }
  }
  sb_v0[1].d = v0;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k33), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k34), {0.0, (&sb_str_empty)}, false},
  {(&sb_k35), {4.0, NULL}, false}
};
static const SbConst sb_items0_0[] = {
  {0.0, (&sb_k12)}, {0.0, (&sb_k14)}, {0.0, (&sb_k16)}, {0.0, (&sb_k18)}, {0.0, (&sb_k20)}, {0.0, (&sb_k22)}, {0.0, (&sb_k24)}
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k36), sb_items0_0, NULL, 7}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k37),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 2,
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
  {(&sb_k38), 1, 2, 44.0, 44.0, 4.000025000156251, 87.99945, 88.00142}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL},
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_1, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k39),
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
static SbString *const sb_broadcast_names[1];
static const int32_t sb_broadcast_ids[] = {-1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k35), .param = (&sb_k35), .opcode = (&sb_k40), .x = 5.0, .y = 32.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k34), .param = (&sb_k34), .opcode = (&sb_k40), .x = 5.0, .y = 59.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k36), .param = (&sb_k36), .opcode = (&sb_k41), .x = 105.0, .y = 86.0, .width = 105.0, .height = 217.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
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
  .title = (&sb_k42),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
