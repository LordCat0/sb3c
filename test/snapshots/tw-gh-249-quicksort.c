#include "sb.h"

static SbValue sb_v0[6];
static SbList sb_l0[3];
static SbValue sb_v1[4];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {102,97,105,108,32,109,105,115,109,97,116,99,104,32,97,116,32,105,110,100,101,120,32};
static SbString sb_k0 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {112,97,115,115,32,115,111,114,116,101,100};
static SbString sb_k1 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,108,97,110,32,49};
static SbString sb_k2 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {101,110,100};
static SbString sb_k3 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k4 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {112,111,112};
static SbString sb_k5 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {122,95,112,105,118,111,116};
static SbString sb_k6 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {116,109,112};
static SbString sb_k7 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {122,95,104,105,103,104};
static SbString sb_k8 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {122,95,108,111,119};
static SbString sb_k9 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {64};
static SbString sb_k10 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {112,97,115,115,101,100};
static SbString sb_k11 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {108,105,115,116};
static SbString sb_k12 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {111,114,105,103,105,110,97,108};
static SbString sb_k13 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {101,120,112,101,99,116,101,100};
static SbString sb_k14 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {83,116,97,103,101};
static SbString sb_k15 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k16 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {109,101,111,119};
static SbString sb_k17 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {105};
static SbString sb_k18 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {122,95,109,105,110};
static SbString sb_k19 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {122,95,105};
static SbString sb_k20 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {122,95,109,105,110,32,112,111,115};
static SbString sb_k21 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {83,112,114,105,116,101,49};
static SbString sb_k22 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k23 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k24 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {115,101,110,115,105,110,103,95,108,111,117,100,110,101,115,115};
static SbString sb_k25 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {116,119,45,103,104,45,50,52,57,45,113,117,105,99,107,115,111,114,116};
static SbString sb_k26 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};

static void sb_p1_0w(SbTarget *self, double a0_0, double a0_1);
static void sb_p1_1w(SbTarget *self);
static void sb_p1_2w(SbTarget *self);

static void sb_p1_0w(SbTarget *self, double a0_0, double a0_1) {
  SB_LAPS(laps);
  double v0;
  double v1;
  double v2;
  SbValue v3;
  SbValue v4;
  double v5;
  double v6;
  SbValue v7;
  v0 = sb_v1[2].d;
  v1 = sb_v0[3].d;
  v2 = sb_v0[2].d;
  v3 = sb_v1[1];
  v4 = sb_v0[0];
  v5 = sb_v1[0].d;
  v6 = sb_v1[3].d;
  v7 = sb_v0[1];
  if ((a0_0 < a0_1)) {
    if (((a0_1 - a0_0) > 7.0)) {
      v4 = sb_list_get((&sb_l0[0]), ((a0_1 + a0_0) / 2.0));
      v1 = a0_0;
      v2 = a0_1;
      for (;;) {
        while (sb_lt(sb_list_get((&sb_l0[0]), v1), v4)) {
          v1 += 1.0;
          if (sb_warp_busy(laps)) {
            sb_v1[2].d = v0;
            sb_v0[3].d = v1;
            sb_v0[2].d = v2;
            sb_v1[1] = v3;
            sb_v0[0] = v4;
            sb_v1[0].d = v5;
            sb_v1[3].d = v6;
            sb_v0[1] = v7;
            sb_warp_stuck();
            v0 = sb_v1[2].d;
            v1 = sb_v0[3].d;
            v2 = sb_v0[2].d;
            v3 = sb_v1[1];
            v4 = sb_v0[0];
            v5 = sb_v1[0].d;
            v6 = sb_v1[3].d;
            v7 = sb_v0[1];
          }
        }
        while (sb_gt(sb_list_get((&sb_l0[0]), v2), v4)) {
          v2 += (-1.0);
          if (sb_warp_busy(laps)) {
            sb_v1[2].d = v0;
            sb_v0[3].d = v1;
            sb_v0[2].d = v2;
            sb_v1[1] = v3;
            sb_v0[0] = v4;
            sb_v1[0].d = v5;
            sb_v1[3].d = v6;
            sb_v0[1] = v7;
            sb_warp_stuck();
            v0 = sb_v1[2].d;
            v1 = sb_v0[3].d;
            v2 = sb_v0[2].d;
            v3 = sb_v1[1];
            v4 = sb_v0[0];
            v5 = sb_v1[0].d;
            v6 = sb_v1[3].d;
            v7 = sb_v0[1];
          }
        }
        if ((v1 > v2)) {
          double t0 = a0_0;
          double t1 = v2;
          sb_v1[2].d = v0;
          sb_v0[3].d = v1;
          sb_v0[2].d = v2;
          sb_v1[1] = v3;
          sb_v0[0] = v4;
          sb_v1[0].d = v5;
          sb_v1[3].d = v6;
          sb_v0[1] = v7;
          sb_p1_0w(self, t0, t1);
          v0 = sb_v1[2].d;
          v1 = sb_v0[3].d;
          v2 = sb_v0[2].d;
          v3 = sb_v1[1];
          v4 = sb_v0[0];
          v5 = sb_v1[0].d;
          v6 = sb_v1[3].d;
          v7 = sb_v0[1];
          double t2 = v1;
          double t3 = a0_1;
          sb_v1[2].d = v0;
          sb_v0[3].d = v1;
          sb_v0[2].d = v2;
          sb_v1[1] = v3;
          sb_v0[0] = v4;
          sb_v1[0].d = v5;
          sb_v1[3].d = v6;
          sb_v0[1] = v7;
          sb_p1_0w(self, t2, t3);
          v0 = sb_v1[2].d;
          v1 = sb_v0[3].d;
          v2 = sb_v0[2].d;
          v3 = sb_v1[1];
          v4 = sb_v0[0];
          v5 = sb_v1[0].d;
          v6 = sb_v1[3].d;
          v7 = sb_v0[1];
          sb_v1[2].d = v0;
          sb_v0[3].d = v1;
          sb_v0[2].d = v2;
          sb_v1[1] = v3;
          sb_v0[0] = v4;
          sb_v1[0].d = v5;
          sb_v1[3].d = v6;
          sb_v0[1] = v7;
          return;
        } else {
          v7 = sb_list_get((&sb_l0[0]), v1);
          sb_list_replace((&sb_l0[0]), v1, sb_list_get((&sb_l0[0]), v2));
          sb_list_replace((&sb_l0[0]), v2, v7);
          v1 += 1.0;
          v2 += (-1.0);
        }
        if (sb_warp_busy(laps)) {
          sb_v1[2].d = v0;
          sb_v0[3].d = v1;
          sb_v0[2].d = v2;
          sb_v1[1] = v3;
          sb_v0[0] = v4;
          sb_v1[0].d = v5;
          sb_v1[3].d = v6;
          sb_v0[1] = v7;
          sb_warp_stuck();
          v0 = sb_v1[2].d;
          v1 = sb_v0[3].d;
          v2 = sb_v0[2].d;
          v3 = sb_v1[1];
          v4 = sb_v0[0];
          v5 = sb_v1[0].d;
          v6 = sb_v1[3].d;
          v7 = sb_v0[1];
        }
      }
    } else {
      v5 = a0_0;
      for (int64_t i4 = sb_repeat_count((a0_1 - a0_0)); i4 > 0; i4--) {
        v6 = v5;
        v3 = sb_list_get((&sb_l0[0]), v5);
        v0 = (v5 + 1.0);
        for (int64_t i5 = sb_repeat_count((a0_1 - v5)); i5 > 0; i5--) {
          if (sb_lt(sb_list_get((&sb_l0[0]), v0), v3)) {
            v3 = sb_list_get((&sb_l0[0]), v0);
            v6 = v0;
          }
          v0 += 1.0;
          if (sb_warp_busy(laps)) {
            sb_v1[2].d = v0;
            sb_v0[3].d = v1;
            sb_v0[2].d = v2;
            sb_v1[1] = v3;
            sb_v0[0] = v4;
            sb_v1[0].d = v5;
            sb_v1[3].d = v6;
            sb_v0[1] = v7;
            sb_warp_stuck();
            v0 = sb_v1[2].d;
            v1 = sb_v0[3].d;
            v2 = sb_v0[2].d;
            v3 = sb_v1[1];
            v4 = sb_v0[0];
            v5 = sb_v1[0].d;
            v6 = sb_v1[3].d;
            v7 = sb_v0[1];
          }
        }
        if ((v6 == v5)) {
        } else {
          v7 = sb_list_get((&sb_l0[0]), v5);
          sb_list_replace((&sb_l0[0]), v5, v3);
          sb_list_replace((&sb_l0[0]), v6, v7);
        }
        v5 += 1.0;
        if (sb_warp_busy(laps)) {
          sb_v1[2].d = v0;
          sb_v0[3].d = v1;
          sb_v0[2].d = v2;
          sb_v1[1] = v3;
          sb_v0[0] = v4;
          sb_v1[0].d = v5;
          sb_v1[3].d = v6;
          sb_v0[1] = v7;
          sb_warp_stuck();
          v0 = sb_v1[2].d;
          v1 = sb_v0[3].d;
          v2 = sb_v0[2].d;
          v3 = sb_v1[1];
          v4 = sb_v0[0];
          v5 = sb_v1[0].d;
          v6 = sb_v1[3].d;
          v7 = sb_v0[1];
        }
      }
    }
  }
  sb_v1[2].d = v0;
  sb_v0[3].d = v1;
  sb_v0[2].d = v2;
  sb_v1[1] = v3;
  sb_v0[0] = v4;
  sb_v1[0].d = v5;
  sb_v1[3].d = v6;
  sb_v0[1] = v7;
}

static void sb_p1_1w(SbTarget *self) {
  SB_LAPS(laps);
  sb_list_clear((&sb_l0[0]));
  for (int64_t i0 = 100; i0 > 0; i0--) {
    sb_list_push((&sb_l0[0]), sb_list_get((&sb_l0[1]), ((double)(&sb_l0[0])->len + 1.0)));
    if (sb_warp_busy(laps)) {
      sb_warp_stuck();
    }
  }
  double t1 = (double)(&sb_l0[0])->len;
  sb_p1_0w(self, 1.0, t1);
}

static void sb_p1_2w(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  double v1;
  v0 = sb_v0[4].d;
  v1 = sb_v0[5].d;
  v1 = 1.0;
  v0 = 1.0;
  for (int64_t i0 = sb_repeat_count((double)(&sb_l0[0])->len); i0 > 0; i0--) {
    if (!sb_eq(sb_list_get((&sb_l0[0]), v0), sb_list_get((&sb_l0[2]), v0))) {
      v1 = 0.0;
      sb_say(self, sb_str(sb_str_join((&sb_k0), sb_num_to_str(v0))), false);
    }
    v0 += 1.0;
    if (sb_warp_busy(laps)) {
      sb_v0[4].d = v0;
      sb_v0[5].d = v1;
      sb_warp_stuck();
      v0 = sb_v0[4].d;
      v1 = sb_v0[5].d;
    }
  }
  if ((v1 == 1.0)) {
    sb_say(self, sb_str((&sb_k1)), false);
  }
  sb_v0[4].d = v0;
  sb_v0[5].d = v1;
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  double v1;
  v0 = sb_v0[4].d;
  v1 = sb_v0[5].d;
  sb_say(self, sb_str((&sb_k2)), false);
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[0]));
    for (int64_t i0 = 100; i0 > 0; i0--) {
      sb_list_push((&sb_l0[0]), sb_list_get((&sb_l0[1]), ((double)(&sb_l0[0])->len + 1.0)));
      if (sb_warp_busy(laps)) {
        sb_v0[4].d = v0;
        sb_v0[5].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[4].d;
        v1 = sb_v0[5].d;
      }
    }
    double t1 = (double)(&sb_l0[0])->len;
    sb_v0[4].d = v0;
    sb_v0[5].d = v1;
    sb_p1_0w(self, 1.0, t1);
    v0 = sb_v0[4].d;
    v1 = sb_v0[5].d;
  }
  sb_warp_begin();
  {
    v1 = 1.0;
    v0 = 1.0;
    for (int64_t i2 = sb_repeat_count((double)(&sb_l0[0])->len); i2 > 0; i2--) {
      if (!sb_eq(sb_list_get((&sb_l0[0]), v0), sb_list_get((&sb_l0[2]), v0))) {
        v1 = 0.0;
        sb_say(self, sb_str(sb_str_join((&sb_k0), sb_num_to_str(v0))), false);
      }
      v0 += 1.0;
      if (sb_warp_busy(laps)) {
        sb_v0[4].d = v0;
        sb_v0[5].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[4].d;
        v1 = sb_v0[5].d;
      }
    }
    if ((v1 == 1.0)) {
      sb_say(self, sb_str((&sb_k1)), false);
    }
  }
  sb_say(self, sb_str((&sb_k3)), false);
  sb_v0[4].d = v0;
  sb_v0[5].d = v1;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k4), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[] = {
  {(&sb_k5), 1, 3}
};
static const SbVarInfo sb_vars0[] = {
  {(&sb_k6), {87.0, NULL}, false},
  {(&sb_k7), {95.0, NULL}, false},
  {(&sb_k8), {93.0, NULL}, false},
  {(&sb_k9), {94.0, NULL}, false},
  {(&sb_k10), {101.0, NULL}, false},
  {(&sb_k11), {1.0, NULL}, false}
};
static const double sb_items0_0[] = {
  1.0, 1.0, 1.0, 3.0, 4.0, 4.0, 5.0, 5.0, 5.0, 6.0, 6.0, 7.0, 8.0, 9.0, 10.0, 10.0,
  11.0, 12.0, 12.0, 12.0, 12.0, 12.0, 13.0, 13.0, 14.0, 16.0, 17.0, 17.0, 18.0, 19.0, 20.0, 20.0,
  21.0, 22.0, 23.0, 23.0, 25.0, 30.0, 30.0, 31.0, 34.0, 34.0, 34.0, 34.0, 35.0, 36.0, 36.0, 37.0,
  41.0, 42.0, 42.0, 42.0, 43.0, 46.0, 48.0, 49.0, 49.0, 49.0, 49.0, 52.0, 54.0, 55.0, 56.0, 56.0,
  56.0, 58.0, 59.0, 59.0, 59.0, 62.0, 63.0, 64.0, 65.0, 66.0, 67.0, 68.0, 76.0, 76.0, 76.0, 76.0,
  77.0, 78.0, 80.0, 80.0, 81.0, 84.0, 84.0, 84.0, 85.0, 85.0, 86.0, 86.0, 87.0, 87.0, 89.0, 89.0,
  94.0, 94.0, 95.0, 96.0
};
static const double sb_items0_1[] = {
  59.0, 87.0, 10.0, 8.0, 34.0, 46.0, 34.0, 1.0, 5.0, 23.0, 84.0, 48.0, 76.0, 66.0, 96.0, 17.0,
  36.0, 14.0, 49.0, 85.0, 62.0, 11.0, 94.0, 84.0, 80.0, 36.0, 1.0, 59.0, 42.0, 10.0, 77.0, 49.0,
  35.0, 19.0, 22.0, 12.0, 87.0, 59.0, 94.0, 42.0, 67.0, 31.0, 1.0, 64.0, 5.0, 89.0, 25.0, 7.0,
  56.0, 89.0, 49.0, 12.0, 12.0, 76.0, 21.0, 16.0, 4.0, 84.0, 52.0, 12.0, 23.0, 9.0, 76.0, 86.0,
  42.0, 58.0, 63.0, 34.0, 55.0, 43.0, 3.0, 81.0, 20.0, 68.0, 13.0, 30.0, 34.0, 17.0, 78.0, 54.0,
  80.0, 4.0, 56.0, 56.0, 20.0, 41.0, 95.0, 6.0, 5.0, 13.0, 6.0, 12.0, 18.0, 85.0, 49.0, 30.0,
  37.0, 86.0, 65.0, 76.0
};
static const double sb_items0_2[] = {
  1.0, 1.0, 1.0, 3.0, 4.0, 4.0, 5.0, 5.0, 5.0, 6.0, 6.0, 7.0, 8.0, 9.0, 10.0, 10.0,
  11.0, 12.0, 12.0, 12.0, 12.0, 12.0, 13.0, 13.0, 14.0, 16.0, 17.0, 17.0, 18.0, 19.0, 20.0, 20.0,
  21.0, 22.0, 23.0, 23.0, 25.0, 30.0, 30.0, 31.0, 34.0, 34.0, 34.0, 34.0, 35.0, 36.0, 36.0, 37.0,
  41.0, 42.0, 42.0, 42.0, 43.0, 46.0, 48.0, 49.0, 49.0, 49.0, 49.0, 52.0, 54.0, 55.0, 56.0, 56.0,
  56.0, 58.0, 59.0, 59.0, 59.0, 62.0, 63.0, 64.0, 65.0, 66.0, 67.0, 68.0, 76.0, 76.0, 76.0, 76.0,
  77.0, 78.0, 80.0, 80.0, 81.0, 84.0, 84.0, 84.0, 85.0, 85.0, 86.0, 86.0, 87.0, 87.0, 89.0, 89.0,
  94.0, 94.0, 95.0, 96.0
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k12), NULL, sb_items0_0, 100},
  {(&sb_k13), NULL, sb_items0_1, 100},
  {(&sb_k14), NULL, sb_items0_2, 100}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k15),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 1,
  .sounds = sb_sounds0,
  .var_count = 6,
  .vars = sb_vars0,
  .list_count = 3,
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
static const SbSoundInfo sb_sounds1[] = {
  {(&sb_k17), 2, 3}
};
static const SbVarInfo sb_vars1[] = {
  {(&sb_k18), {100.0, NULL}, false},
  {(&sb_k19), {95.0, NULL}, false},
  {(&sb_k20), {101.0, NULL}, false},
  {(&sb_k21), {99.0, NULL}, false}
};
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k22),
  .is_stage = false,
  .index = 1,
  .costume_count = 1,
  .costumes = sb_costumes1,
  .sound_count = 1,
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
  {.kind = 0, .sprite = 0, .index = 2, .mode = 0, .label = (&sb_k8), .param = (&sb_k8), .opcode = (&sb_k23), .x = 211.0, .y = 140.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 3, .mode = 0, .label = (&sb_k9), .param = (&sb_k9), .opcode = (&sb_k23), .x = 211.0, .y = 167.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k6), .param = (&sb_k6), .opcode = (&sb_k23), .x = 211.0, .y = 32.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k7), .param = (&sb_k7), .opcode = (&sb_k23), .x = 211.0, .y = 59.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k12), .param = (&sb_k12), .opcode = (&sb_k24), .x = 10.0, .y = 2.0, .width = 146.0, .height = 276.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 2, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_str_empty), .param = (&sb_str_empty), .opcode = (&sb_k25), .x = 5.0, .y = 212.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 1, .mode = 3, .label = (&sb_k13), .param = (&sb_k13), .opcode = (&sb_k24), .x = 162.0, .y = 5.0, .width = 148.0, .height = 280.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 2, .mode = 3, .label = (&sb_k14), .param = (&sb_k14), .opcode = (&sb_k24), .x = 315.0, .y = 7.0, .width = 154.0, .height = 280.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 4, .mode = 0, .label = (&sb_k10), .param = (&sb_k10), .opcode = (&sb_k23), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 5, .mode = 0, .label = (&sb_k11), .param = (&sb_k11), .opcode = (&sb_k23), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 71},
  {71, 560},
  {631, 37420},
  {38051, 452608}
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
  .monitor_count = 10,
  .monitors = sb_monitors,
  .asset_count = 4,
  .assets = sb_assets,
  .asset_data = sb_asset_data,
  .font_asset = 3,
  .framerate = 30.0,
  .stage_width = 480,
  .stage_height = 360,
  .turbo = false,
  .fencing = true,
  .warp_timer = true,
  .misc_limits = true,
  .max_clones = 300,
  .list_limit = 200000,
  .title = (&sb_k26),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
