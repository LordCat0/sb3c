#include "sb.h"

static SbValue sb_v0[3];
static SbList sb_l0[2];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {48,46,48};
static SbString sb_k0 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.0, sb_k0_c};
static const uint16_t sb_k1_c[] = {45,48,46};
static SbString sb_k1 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, (-0.0), sb_k1_c};
static const uint16_t sb_k2_c[] = {45,48,46,48};
static SbString sb_k2 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, (-0.0), sb_k2_c};
static const uint16_t sb_k3_c[] = {46,49,50,51};
static SbString sb_k3 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.123, sb_k3_c};
static const uint16_t sb_k4_c[] = {45,46,49,50,51};
static SbString sb_k4 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, (-0.123), sb_k4_c};
static const uint16_t sb_k5_c[] = {49,46};
static SbString sb_k5 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1.0, sb_k5_c};
static const uint16_t sb_k6_c[] = {49,101,57,57};
static SbString sb_k6 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1e+99, sb_k6_c};
static const uint16_t sb_k7_c[] = {73,110,102,105,110,105,116,121};
static SbString sb_k7 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, INFINITY, sb_k7_c};
static const uint16_t sb_k8_c[] = {45,73,110,102,105,110,105,116,121};
static SbString sb_k8 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, (-INFINITY), sb_k8_c};
static const uint16_t sb_k9_c[] = {45,105,110,102,105,110,105,116,89};
static SbString sb_k9 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {78,97,78};
static SbString sb_k10 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {110,97,110};
static SbString sb_k11 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {45,78,97,78};
static SbString sb_k12 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {116,114,117,101};
static SbString sb_k13 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {102,97,108,115,101};
static SbString sb_k14 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {66,97,110,97,110,97};
static SbString sb_k15 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {32};
static SbString sb_k16 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.0, sb_k16_c};
static const uint16_t sb_k17_c[] = {55356,57225};
static SbString sb_k17 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {102,97,105,108,32};
static SbString sb_k18 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {32,115,104,111,117,108,100,32,98,101,32,62,32};
static SbString sb_k19 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {32,115,104,111,117,108,100,32,98,101,32,61,32};
static SbString sb_k20 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {32,115,104,111,117,108,100,32,98,101,32,60,32};
static SbString sb_k21 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {112,108,97,110,32,48};
static SbString sb_k22 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {101,110,100};
static SbString sb_k23 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k24 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {105};
static SbString sb_k25 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {106};
static SbString sb_k26 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {110};
static SbString sb_k27 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {118,97,108,117,101,115};
static SbString sb_k28 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {101,120,112,101,99,116,101,100};
static SbString sb_k29 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {83,116,97,103,101};
static SbString sb_k30 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {99,111,115,116,117,109,101,50};
static SbString sb_k31 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {83,112,114,105,116,101,49};
static SbString sb_k32 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k32_c};
static const uint16_t sb_k33_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k33 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k33_c};
static const uint16_t sb_k34_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k34 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {116,119,45,99,111,109,112,97,114,105,115,111,110,45,109,97,116,114,105,120,45,114,117,110,116,105,109,101};
static SbString sb_k35 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};

static void sb_p1_1w(SbTarget *self);
static void sb_p1_2w(SbTarget *self);

static void sb_p1_1w(SbTarget *self) {
  sb_list_clear((&sb_l0[0]));
  sb_list_push((&sb_l0[0]), sb_num(0.0));
  sb_list_push((&sb_l0[0]), sb_num(1.0));
  sb_list_push((&sb_l0[0]), sb_num(2.0));
  sb_list_push((&sb_l0[0]), sb_num((-1.0)));
  sb_list_push((&sb_l0[0]), sb_num((-2.0)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k0)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k1)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k2)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k3)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k4)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k5)));
  sb_list_push((&sb_l0[0]), sb_num((0.0 + 0.0)));
  sb_list_push((&sb_l0[0]), sb_num((1.0 + 0.0)));
  sb_list_push((&sb_l0[0]), sb_num((2.0 + 0.0)));
  sb_list_push((&sb_l0[0]), sb_num(((-1.0) + 0.0)));
  sb_list_push((&sb_l0[0]), sb_num(((-2.0) + 0.0)));
  sb_list_push((&sb_l0[0]), sb_num((0.123 + 0.0)));
  sb_list_push((&sb_l0[0]), sb_num(((-0.123) + 0.0)));
  sb_list_push((&sb_l0[0]), sb_num((1.0 + 0.0)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k6)));
  sb_list_push((&sb_l0[0]), sb_num((1e+99 + 0.0)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k7)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k8)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k9)));
  sb_list_push((&sb_l0[0]), sb_num((1.0 / 0.0)));
  sb_list_push((&sb_l0[0]), sb_num(((-1.0) / 0.0)));
  sb_list_push((&sb_l0[0]), sb_num((0.0 / 0.0)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k10)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k11)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k12)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k13)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k14)));
  sb_list_push((&sb_l0[0]), sb_bool(!false));
  sb_list_push((&sb_l0[0]), sb_bool(!!false));
  sb_list_push((&sb_l0[0]), sb_str((&sb_str_empty)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k15)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k16)));
  sb_list_push((&sb_l0[0]), sb_str((&sb_k17)));
}

static void sb_p1_2w(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  double v1;
  double v2;
  v0 = sb_v0[1].d;
  v1 = sb_v0[0].d;
  v2 = sb_v0[2].d;
  sb_p1_1w(self);
  v2 = 0.0;
  v1 = 0.0;
  for (int64_t i0 = sb_repeat_count((double)(&sb_l0[0])->len); i0 > 0; i0--) {
    v1 += 1.0;
    v0 = 0.0;
    for (int64_t i1 = sb_repeat_count((double)(&sb_l0[0])->len); i1 > 0; i1--) {
      v0 += 1.0;
      v2 += 1.0;
      if (!sb_eq(sb_bool(sb_gt(sb_list_get((&sb_l0[0]), v1), sb_list_get((&sb_l0[0]), v0))), sb_list_get((&sb_l0[1]), v2))) {
        sb_say(self, sb_str(sb_str_join((&sb_k18), sb_str_join(sb_to_str(sb_list_get((&sb_l0[0]), v1)), sb_str_join((&sb_k19), sb_to_str(sb_list_get((&sb_l0[0]), v0)))))), false);
      }
      v2 = v2 + 1.0;
      if (!sb_eq(sb_bool(sb_eq(sb_list_get((&sb_l0[0]), v1), sb_list_get((&sb_l0[0]), v0))), sb_list_get((&sb_l0[1]), v2))) {
        sb_say(self, sb_str(sb_str_join((&sb_k18), sb_str_join(sb_to_str(sb_list_get((&sb_l0[0]), v1)), sb_str_join((&sb_k20), sb_to_str(sb_list_get((&sb_l0[0]), v0)))))), false);
      }
      v2 = v2 + 1.0;
      if (!sb_eq(sb_bool(sb_lt(sb_list_get((&sb_l0[0]), v1), sb_list_get((&sb_l0[0]), v0))), sb_list_get((&sb_l0[1]), v2))) {
        sb_say(self, sb_str(sb_str_join((&sb_k18), sb_str_join(sb_to_str(sb_list_get((&sb_l0[0]), v1)), sb_str_join((&sb_k21), sb_to_str(sb_list_get((&sb_l0[0]), v0)))))), false);
      }
      if (sb_warp_busy(laps)) {
        sb_v0[1].d = v0;
        sb_v0[0].d = v1;
        sb_v0[2].d = v2;
        sb_warp_stuck();
        v0 = sb_v0[1].d;
        v1 = sb_v0[0].d;
        v2 = sb_v0[2].d;
      }
    }
    if (sb_warp_busy(laps)) {
      sb_v0[1].d = v0;
      sb_v0[0].d = v1;
      sb_v0[2].d = v2;
      sb_warp_stuck();
      v0 = sb_v0[1].d;
      v1 = sb_v0[0].d;
      v2 = sb_v0[2].d;
    }
  }
  sb_v0[1].d = v0;
  sb_v0[0].d = v1;
  sb_v0[2].d = v2;
}

static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k22)), false);
  sb_warp_begin();
  sb_p1_2w(self);
  sb_say(self, sb_str((&sb_k23)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k24), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k25), {38.0, NULL}, false},
  {(&sb_k26), {38.0, NULL}, false},
  {(&sb_k27), {4332.0, NULL}, false}
};
static const SbConst sb_items0_0[] = {
  {0.0, NULL}, {1.0, NULL}, {2.0, NULL}, {(-1.0), NULL}, {(-2.0), NULL}, {0.0, (&sb_k0)}, {0.0, (&sb_k1)}, {0.0, (&sb_k2)}, {0.0, (&sb_k3)}, {0.0, (&sb_k4)}, {0.0, (&sb_k5)}, {0.0, NULL}, {1.0, NULL}, {2.0, NULL}, {(-1.0), NULL}, {(-2.0), NULL},
  {0.123, NULL}, {(-0.123), NULL}, {1.0, NULL}, {0.0, (&sb_k6)}, {1e+99, NULL}, {0.0, (&sb_k7)}, {0.0, (&sb_k8)}, {0.0, (&sb_k9)}, {0.0, NULL}, {0.0, NULL}, {0.0, NULL}, {0.0, (&sb_k10)}, {0.0, (&sb_k11)}, {0.0, (&sb_k12)}, {0.0, (&sb_k13)}, {0.0, (&sb_k14)},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, (&sb_str_empty)}, {0.0, (&sb_k15)}, {0.0, (&sb_k16)}, {0.0, (&sb_k17)}
};
static const SbConst sb_items0_1[] = {
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true},
  {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false},
  {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false},
  {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_false}, {0.0, &sb_const_true}, {0.0, &sb_const_false}
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k28), sb_items0_0, NULL, 38},
  {(&sb_k29), sb_items0_1, NULL, 4332}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k30),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 3,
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
  {(&sb_k31), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k32),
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
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k25), .param = (&sb_k25), .opcode = (&sb_k33), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k28), .param = (&sb_k28), .opcode = (&sb_k34), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k26), .param = (&sb_k26), .opcode = (&sb_k33), .x = 5.0, .y = 212.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 2, .mode = 0, .label = (&sb_k27), .param = (&sb_k27), .opcode = (&sb_k33), .x = 5.0, .y = 239.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 1, .mode = 3, .label = (&sb_k29), .param = (&sb_k29), .opcode = (&sb_k34), .x = 378.0, .y = 0.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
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
  .monitor_count = 5,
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
  .title = (&sb_k35),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
