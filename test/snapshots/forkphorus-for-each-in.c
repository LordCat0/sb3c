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
static const uint16_t sb_k4_c[] = {110,111,32,99,104,97,110,103,101};
static SbString sb_k4 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {105,32,61,32,49,48,32,40,101,97,99,104,32,49,48,41};
static SbString sb_k5 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {100,117,109,109,121,32,61,32,49,48,32,40,101,97,99,104,32,49,48,41};
static SbString sb_k6 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {105,32,61,32,49,32,40,101,97,99,104,32,49,41};
static SbString sb_k7 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {100,117,109,109,121,32,61,32,49,32,40,101,97,99,104,32,49,41};
static SbString sb_k8 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {105,32,61,32,110,111,32,99,104,97,110,103,101,32,40,101,97,99,104,32,48,41};
static SbString sb_k9 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {100,117,109,109,121,32,61,32,48,32,40,101,97,99,104,32,48,41};
static SbString sb_k10 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {105,32,61,32,110,111,32,99,104,97,110,103,101,32,40,101,97,99,104,32,45,53,41};
static SbString sb_k11 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {100,117,109,109,121,32,61,32,48,32,40,101,97,99,104,32,45,53,41};
static SbString sb_k12 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {105,32,61,32,110,111,32,99,104,97,110,103,101,32,40,101,97,99,104,32,97,97,97,97,97,97,41};
static SbString sb_k13 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {100,117,109,109,121,32,61,32,48,32,40,101,97,99,104,32,97,97,97,97,97,97,41};
static SbString sb_k14 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {105,32,61,32,54,32,40,101,97,99,104,32,53,46,57,41};
static SbString sb_k15 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {100,117,109,109,121,32,61,32,54,32,40,101,97,99,104,32,53,46,57,41};
static SbString sb_k16 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {105,32,61,32,54,32,40,101,97,99,104,32,53,46,49,41};
static SbString sb_k17 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {100,117,109,109,121,32,61,32,54,32,40,101,97,99,104,32,53,46,49,41};
static SbString sb_k18 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {105,32,61,32,110,111,32,99,104,97,110,103,101,32,40,101,97,99,104,32,45,48,46,49,41};
static SbString sb_k19 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {100,117,109,109,121,32,61,32,48,32,40,101,97,99,104,32,45,48,46,49,41};
static SbString sb_k20 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {105,32,61,32,49,32,40,101,97,99,104,32,48,46,49,41};
static SbString sb_k21 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {100,117,109,109,121,32,61,32,49,32,40,101,97,99,104,32,48,46,49,41};
static SbString sb_k22 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {105,32,61,32,56,32,40,101,97,99,104,32,53,32,119,47,115,101,116,41};
static SbString sb_k23 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {100,117,109,109,121,32,61,32,57,32,40,101,97,99,104,32,53,32,119,47,115,101,116,41};
static SbString sb_k24 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {105,32,61,32,100,117,109,109,121,32,40,101,97,99,104,32,53,32,119,47,115,101,116,43,100,117,109,109,121,32,99,104,101,99,107,41};
static SbString sb_k25 = {36, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {105,32,61,32,57,57,57,57,32,40,97,102,116,101,114,32,101,97,99,104,32,53,32,119,47,115,101,116,43,100,117,109,109,121,32,99,104,101,99,107,41};
static SbString sb_k26 = {41, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {100,117,109,109,121,32,61,32,54,32,40,97,102,116,101,114,32,101,97,99,104,32,53,32,119,47,115,101,116,43,100,117,109,109,121,32,99,104,101,99,107,41};
static SbString sb_k27 = {42, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {111,107};
static SbString sb_k28 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k29 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {105};
static SbString sb_k30 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {100,117,109,109,121};
static SbString sb_k31 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {83,116,97,103,101};
static SbString sb_k32 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k32_c};
static const uint16_t sb_k33_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k33 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k33_c};
static const uint16_t sb_k34_c[] = {83,112,114,105,116,101,49};
static SbString sb_k34 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k35 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};
static const uint16_t sb_k36_c[] = {102,111,114,107,112,104,111,114,117,115,45,102,111,114,45,101,97,99,104,45,105,110};
static SbString sb_k36 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k36_c};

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
  SB_LAPS(laps);
  SbValue v0;
  double v1;
  v0 = sb_v0[0];
  v1 = sb_v0[1].d;
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i0 = 0.0;
    for (;;) {
      if (!(i0 < 10.0)) {
        break;
      }
      i0 += 1.0;
      v0 = sb_num(i0);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t1 = sb_bool(sb_eq(v0, sb_num(10.0)));
  {
    if (!sb_to_bool(t1)) {
      SbValue t2 = sb_str((&sb_k5));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t2))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t3 = sb_bool((v1 == 10.0));
  {
    if (!sb_to_bool(t3)) {
      SbValue t4 = sb_str((&sb_k6));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t4))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i5 = 0.0;
    for (;;) {
      if (!(i5 < 1.0)) {
        break;
      }
      i5 += 1.0;
      v0 = sb_num(i5);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t6 = sb_bool(sb_eq(v0, sb_num(1.0)));
  {
    if (!sb_to_bool(t6)) {
      SbValue t7 = sb_str((&sb_k7));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t7))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t8 = sb_bool((v1 == 1.0));
  {
    if (!sb_to_bool(t8)) {
      SbValue t9 = sb_str((&sb_k8));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t9))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i10 = 0.0;
    for (;;) {
      if (!(i10 < 0.0)) {
        break;
      }
      i10 += 1.0;
      v0 = sb_num(i10);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t11 = sb_bool(sb_eq_plain(v0, (&sb_k4)));
  {
    if (!sb_to_bool(t11)) {
      SbValue t12 = sb_str((&sb_k9));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t12))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t13 = sb_bool((v1 == 0.0));
  {
    if (!sb_to_bool(t13)) {
      SbValue t14 = sb_str((&sb_k10));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t14))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i15 = 0.0;
    for (;;) {
      if (!(i15 < (-5.0))) {
        break;
      }
      i15 += 1.0;
      v0 = sb_num(i15);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t16 = sb_bool(sb_eq_plain(v0, (&sb_k4)));
  {
    if (!sb_to_bool(t16)) {
      SbValue t17 = sb_str((&sb_k11));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t17))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t18 = sb_bool((v1 == 0.0));
  {
    if (!sb_to_bool(t18)) {
      SbValue t19 = sb_str((&sb_k12));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t19))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i20 = 0.0;
    for (;;) {
      if (!(i20 < NAN)) {
        break;
      }
      i20 += 1.0;
      v0 = sb_num(i20);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t21 = sb_bool(sb_eq_plain(v0, (&sb_k4)));
  {
    if (!sb_to_bool(t21)) {
      SbValue t22 = sb_str((&sb_k13));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t22))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t23 = sb_bool((v1 == 0.0));
  {
    if (!sb_to_bool(t23)) {
      SbValue t24 = sb_str((&sb_k14));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t24))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i25 = 0.0;
    for (;;) {
      if (!(i25 < 5.9)) {
        break;
      }
      i25 += 1.0;
      v0 = sb_num(i25);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t26 = sb_bool(sb_eq(v0, sb_num(6.0)));
  {
    if (!sb_to_bool(t26)) {
      SbValue t27 = sb_str((&sb_k15));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t27))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t28 = sb_bool((v1 == 6.0));
  {
    if (!sb_to_bool(t28)) {
      SbValue t29 = sb_str((&sb_k16));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t29))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i30 = 0.0;
    for (;;) {
      if (!(i30 < 5.1)) {
        break;
      }
      i30 += 1.0;
      v0 = sb_num(i30);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t31 = sb_bool(sb_eq(v0, sb_num(6.0)));
  {
    if (!sb_to_bool(t31)) {
      SbValue t32 = sb_str((&sb_k17));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t32))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t33 = sb_bool((v1 == 6.0));
  {
    if (!sb_to_bool(t33)) {
      SbValue t34 = sb_str((&sb_k18));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t34))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i35 = 0.0;
    for (;;) {
      if (!(i35 < (-0.1))) {
        break;
      }
      i35 += 1.0;
      v0 = sb_num(i35);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t36 = sb_bool(sb_eq_plain(v0, (&sb_k4)));
  {
    if (!sb_to_bool(t36)) {
      SbValue t37 = sb_str((&sb_k19));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t37))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t38 = sb_bool((v1 == 0.0));
  {
    if (!sb_to_bool(t38)) {
      SbValue t39 = sb_str((&sb_k20));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t39))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 0.0;
  {
    double i40 = 0.0;
    for (;;) {
      if (!(i40 < 0.1)) {
        break;
      }
      i40 += 1.0;
      v0 = sb_num(i40);
      v1 += 1.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t41 = sb_bool(sb_eq(v0, sb_num(1.0)));
  {
    if (!sb_to_bool(t41)) {
      SbValue t42 = sb_str((&sb_k21));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t42))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t43 = sb_bool((v1 == 1.0));
  {
    if (!sb_to_bool(t43)) {
      SbValue t44 = sb_str((&sb_k22));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t44))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  {
    double i45 = 0.0;
    for (;;) {
      if (!(i45 < 5.0)) {
        break;
      }
      i45 += 1.0;
      v0 = sb_num(i45);
      v0 = sb_num(8.0);
      v1 = 9.0;
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t46 = sb_bool(sb_eq(v0, sb_num(8.0)));
  {
    if (!sb_to_bool(t46)) {
      SbValue t47 = sb_str((&sb_k23));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t47))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t48 = sb_bool((v1 == 9.0));
  {
    if (!sb_to_bool(t48)) {
      SbValue t49 = sb_str((&sb_k24));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t49))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  v0 = sb_str((&sb_k4));
  v1 = 1.0;
  {
    double i50 = 0.0;
    for (;;) {
      if (!(i50 < 5.0)) {
        break;
      }
      i50 += 1.0;
      v0 = sb_num(i50);
      SbValue t51 = sb_bool(sb_eq(v0, sb_num(v1)));
      {
        if (!sb_to_bool(t51)) {
          SbValue t52 = sb_str((&sb_k25));
          {
            sb_say(self, sb_str((&sb_k0)), false);
            sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t52))), false);
            sb_say(self, sb_str((&sb_k2)), false);
            sb_v0[0] = v0;
            sb_v0[1].d = v1;
            sb_stop_all();
          }
        }
      }
      v1 += 1.0;
      v0 = sb_num(9999.0);
      if (sb_loop_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_yield();
        v0 = sb_v0[0];
        v1 = sb_v0[1].d;
      }
    }
  }
  SbValue t53 = sb_bool(sb_eq(v0, sb_num(9999.0)));
  {
    if (!sb_to_bool(t53)) {
      SbValue t54 = sb_str((&sb_k26));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t54))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  SbValue t55 = sb_bool((v1 == 6.0));
  {
    if (!sb_to_bool(t55)) {
      SbValue t56 = sb_str((&sb_k27));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k3), sb_to_str(t56))), false);
        sb_say(self, sb_str((&sb_k2)), false);
        sb_v0[0] = v0;
        sb_v0[1].d = v1;
        sb_stop_all();
      }
    }
  }
  {
    sb_say(self, sb_str((&sb_k0)), false);
    sb_say(self, sb_str(sb_str_join((&sb_k1), sb_to_str(sb_str((&sb_k28))))), false);
    sb_say(self, sb_str((&sb_k2)), false);
    sb_v0[0] = v0;
    sb_v0[1].d = v1;
    sb_stop_all();
  }
  sb_v0[0] = v0;
  sb_v0[1].d = v1;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k29), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k30), {9999.0, NULL}, false},
  {(&sb_k31), {6.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k32),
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
  {(&sb_k33), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k34),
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
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k31), .param = (&sb_k31), .opcode = (&sb_k35), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k30), .param = (&sb_k30), .opcode = (&sb_k35), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true}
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
  .monitor_count = 2,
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
  .title = (&sb_k36),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
