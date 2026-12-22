#include "sb.h"

static SbValue sb_v0[7];
static SbList sb_l0[5];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {116,114,117,101};
static SbString sb_k0 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {102,97,108,115,101};
static SbString sb_k1 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {112,108,97,110,32,49};
static SbString sb_k2 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {112,97,115,115,32};
static SbString sb_k3 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {48};
static SbString sb_k4 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.0, sb_k4_c};
static const uint16_t sb_k5_c[] = {101,110,100};
static SbString sb_k5 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {102,97,105,108,32};
static SbString sb_k6 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {49,50,51,51,51,32,109,117,115,116,32,101,110,100,32,119,105,116,104,32,51,51,51};
static SbString sb_k7 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {49,50,51,51,51,32,109,117,115,116,32,101,110,100,32,119,105,116,104,32,51,51};
static SbString sb_k8 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {49,50,51,51,51,32,109,117,115,116,32,101,110,100,32,119,105,116,104,32,101,109,112,116,121,32,115,116,114,105,110,103};
static SbString sb_k9 = {32, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {49,50,51,51,51,32,109,117,115,116,32,110,111,116,32,101,110,100,32,119,105,116,104,32,52};
static SbString sb_k10 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {49,50,51,51,51,32,109,117,115,116,32,110,111,116,32,101,110,100,32,119,105,116,104,32,49,50,51,51,51,52};
static SbString sb_k11 = {30, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {49,50,51,51,51,32,109,117,115,116,32,101,110,100,32,119,105,116,104,32,105,116,115,101,108,102};
static SbString sb_k12 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {97,98,99};
static SbString sb_k13 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {97,98,99,32,109,117,115,116,32,105,110,99,108,117,100,101,32,101,109,112,116,121,32,115,116,114,105,110,103};
static SbString sb_k14 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {101,109,112,116,121,32,115,116,114,105,110,103,32,109,117,115,116,32,105,110,99,108,117,100,101,32,101,109,112,116,121,32,115,116,114,105,110,103};
static SbString sb_k15 = {38, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {97,98,99,32,109,117,115,116,32,105,110,99,108,117,100,101,32,97,98,99};
static SbString sb_k16 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {97};
static SbString sb_k17 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {97,98,99,32,109,117,115,116,32,105,110,99,108,117,100,101,32,97};
static SbString sb_k18 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {98};
static SbString sb_k19 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {97,98,99,32,109,117,115,116,32,105,110,99,108,117,100,101,32,98};
static SbString sb_k20 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {99};
static SbString sb_k21 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {97,98,99,32,109,117,115,116,32,105,110,99,108,117,100,101,32,99};
static SbString sb_k22 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {97,98};
static SbString sb_k23 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {97,98,99,32,109,117,115,116,32,105,110,99,108,117,100,101,32,97,98};
static SbString sb_k24 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {98,99};
static SbString sb_k25 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {97,98,99,32,109,117,115,116,32,105,110,99,108,117,100,101,32,98,99};
static SbString sb_k26 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {97,97};
static SbString sb_k27 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {97,98,99,32,109,117,115,116,32,110,111,116,32,105,110,99,108,117,100,101,32,97,97};
static SbString sb_k28 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {105,110,100,101,120,32,111,102,32,49,32,105,110,32,49,50,51,32,105,115,32,49};
static SbString sb_k29 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {105,110,100,101,120,32,111,102,32,50,32,105,110,32,49,50,51,32,105,115,32,50};
static SbString sb_k30 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {105,110,100,101,120,32,111,102,32,51,32,105,110,32,49,50,51,32,105,115,32,51};
static SbString sb_k31 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {97,97,97,97};
static SbString sb_k32 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k32_c};
static const uint16_t sb_k33_c[] = {105,110,100,101,120,32,111,102,32,97,97,97,97,32,105,110,32,49,50,51,32,105,115,32,45,49};
static SbString sb_k33 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k33_c};
static const uint16_t sb_k34_c[] = {49,50,97,54};
static SbString sb_k34 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {114,101,112,108,97,99,101,32,101,120,112,101,99,116,101,100,32,49,50,97,54};
static SbString sb_k35 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};
static const uint16_t sb_k36_c[] = {114,101,112,108,97,99,101,32,101,120,112,101,99,116,101,100,32,52,53,54};
static SbString sb_k36 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k36_c};
static const uint16_t sb_k37_c[] = {114,101,112,108,97,99,101,32,101,120,112,101,99,116,101,100,32,49,50,51};
static SbString sb_k37 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k37_c};
static const uint16_t sb_k38_c[] = {49,50,51,51,51,32,109,117,115,116,32,115,116,97,114,116,32,119,105,116,104,32,49,50,51,51,51};
static SbString sb_k38 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k38_c};
static const uint16_t sb_k39_c[] = {49,50,51,51,51,32,109,117,115,116,32,115,116,97,114,116,32,119,105,116,104,32,49,50,51,51};
static SbString sb_k39 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k39_c};
static const uint16_t sb_k40_c[] = {49,50,51,51,51,32,109,117,115,116,32,115,116,97,114,116,32,119,105,116,104,32,49,50,51};
static SbString sb_k40 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k40_c};
static const uint16_t sb_k41_c[] = {49,50,51,51,51,32,109,117,115,116,32,115,116,97,114,116,32,119,105,116,104,32,49,50};
static SbString sb_k41 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k41_c};
static const uint16_t sb_k42_c[] = {49,50,51,51,51,32,109,117,115,116,32,115,116,97,114,116,32,119,105,116,104,32,49};
static SbString sb_k42 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k42_c};
static const uint16_t sb_k43_c[] = {49,50,51,51,51,32,109,117,115,116,32,115,116,97,114,116,32,119,105,116,104,32,101,109,112,116,121,32,115,116,114,105,110,103};
static SbString sb_k43 = {34, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k43_c};
static const uint16_t sb_k44_c[] = {49,50,51,51,51,32,109,117,115,116,32,110,111,116,32,115,116,97,114,116,32,119,105,116,104,32,51,51};
static SbString sb_k44 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k44_c};
static const uint16_t sb_k45_c[] = {32,115,101,99,111,110,100,115};
static SbString sb_k45 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k45_c};
static const uint16_t sb_k46_c[] = {98,97,99,107,100,114,111,112,50};
static SbString sb_k46 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k46_c};
static const uint16_t sb_k47_c[] = {64,114,101,116,117,114,110};
static SbString sb_k47 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k47_c};
static const uint16_t sb_k48_c[] = {115,117,116,105,108,115,58,116,101,109,112};
static SbString sb_k48 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k48_c};
static const uint16_t sb_k49_c[] = {115,117,116,105,108,115,58,105,116,101,114,97,116,111,114};
static SbString sb_k49 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k49_c};
static const uint16_t sb_k50_c[] = {117,105,58,65,99,116,105,111,110};
static SbString sb_k50 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k50_c};
static const uint16_t sb_k51_c[] = {89,111,117,114,32,83,116,114,105,110,103};
static SbString sb_k51 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k51_c};
static const uint16_t sb_k52_c[] = {101};
static SbString sb_k52 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k52_c};
static const uint16_t sb_k53_c[] = {82,101,115,117,108,116};
static SbString sb_k53 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k53_c};
static const uint16_t sb_k54_c[] = {117,105,58,97};
static SbString sb_k54 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k54_c};
static const uint16_t sb_k55_c[] = {64,114,101,116,117,114,110,108};
static SbString sb_k55 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k55_c};
static const uint16_t sb_k56_c[] = {115,117,116,105,108,115,58,98,117,102,102,101,114,108};
static SbString sb_k56 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k56_c};
static const uint16_t sb_k57_c[] = {115,117,116,105,108,115,58,116,101,109,112,108};
static SbString sb_k57 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k57_c};
static const uint16_t sb_k58_c[] = {65,99,116,105,111,110,115};
static SbString sb_k58 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k58_c};
static const uint16_t sb_k59_c[] = {83,112,108,105,116,32,40,50,32,97,114,103,115,41};
static SbString sb_k59 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k59_c};
static const uint16_t sb_k60_c[] = {82,101,112,108,97,99,101,32,40,51,32,97,114,103,115,41};
static SbString sb_k60 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k60_c};
static const uint16_t sb_k61_c[] = {73,110,99,108,117,100,101,115,32,40,50,32,97,114,103,115,41};
static SbString sb_k61 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k61_c};
static const uint16_t sb_k62_c[] = {69,110,100,115,32,87,105,116,104,32,40,50,32,97,114,103,115,41};
static SbString sb_k62 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k62_c};
static const uint16_t sb_k63_c[] = {83,116,97,114,116,115,32,87,105,116,104,32,40,50,32,97,114,103,115,41};
static SbString sb_k63 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k63_c};
static const uint16_t sb_k64_c[] = {73,110,100,101,120,32,79,102,32,40,50,32,97,114,103,115,41};
static SbString sb_k64 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k64_c};
static const uint16_t sb_k65_c[] = {73,110,100,101,120,32,79,102,32,70,114,111,109,32,40,51,32,97,114,103,115,41};
static SbString sb_k65 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k65_c};
static const uint16_t sb_k66_c[] = {76,97,115,116,32,73,110,100,101,120,32,79,102,32,40,50,32,97,114,103,115,41};
static SbString sb_k66 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k66_c};
static const uint16_t sb_k67_c[] = {76,97,115,116,32,73,110,100,101,120,32,79,102,32,70,114,111,109,32,40,51,32,97,114,103,115,41};
static SbString sb_k67 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k67_c};
static const uint16_t sb_k68_c[] = {82,101,115,117,108,116,32,40,108,105,115,116,41};
static SbString sb_k68 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k68_c};
static const uint16_t sb_k69_c[] = {83,116,97,103,101};
static SbString sb_k69 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k69_c};
static const uint16_t sb_k70_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k70 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k70_c};
static const uint16_t sb_k71_c[] = {83,112,114,105,116,101,49};
static SbString sb_k71 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k71_c};
static const uint16_t sb_k72_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k72 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k72_c};
static const uint16_t sb_k73_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k73 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k73_c};
static const uint16_t sb_k74_c[] = {102,111,114,107,112,104,111,114,117,115,45,115,116,114,105,110,103,45,102,117,110,99,116,105,111,110,115};
static SbString sb_k74 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k74_c};

static void sb_p1_1w(SbTarget *self, double a0_0, double a0_1, SbValue a0_2);
static void sb_p1_2w(SbTarget *self, SbValue a0_0, SbValue a0_1);
static void sb_p1_3w(SbTarget *self, double a0_0, SbValue a0_1);
static void sb_p1_4w(SbTarget *self, double a0_0, SbValue a0_1);
static void sb_p1_5w(SbTarget *self, double a0_0, SbValue a0_1);
static void sb_p1_9(SbTarget *self, SbValue a0_0);
static void sb_p1_10(SbTarget *self, SbValue a0_0);
static void sb_p1_11(SbTarget *self, SbValue a0_0, SbValue a0_1);
static void sb_p1_12(SbTarget *self);
static void sb_p1_13(SbTarget *self);
static void sb_p1_14(SbTarget *self);
static void sb_p1_15(SbTarget *self);
static void sb_p1_16(SbTarget *self);
static void sb_p1_17(SbTarget *self);
static void sb_p1_18(SbTarget *self);

static void sb_p1_1w(SbTarget *self, double a0_0, double a0_1, SbValue a0_2) {
  SB_LAPS(laps);
  SbValue v0;
  double v1;
  v0 = sb_v0[0];
  v1 = sb_v0[2].d;
  sb_list_clear((&sb_l0[1]));
  sb_list_clear((&sb_l0[2]));
  v0 = sb_str((&sb_str_empty));
  v1 = 0.0;
  for (int64_t i0 = sb_repeat_count((double)sb_num_to_str(a0_0)->len); i0 > 0; i0--) {
    v1 += 1.0;
    sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(a0_0, v1)));
    if (((double)(&sb_l0[1])->len > (double)sb_num_to_str(a0_1)->len)) {
      sb_list_delete_at((&sb_l0[1]), 1.0);
    }
    sb_list_push((&sb_l0[2]), sb_str(sb_num_letter(a0_0, v1)));
    if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(a0_1))) {
      for (int64_t i1 = sb_repeat_count((double)sb_num_to_str(a0_1)->len); i1 > 0; i1--) {
        sb_list_pop((&sb_l0[2]));
        if (sb_warp_busy(laps)) {
          sb_v0[0] = v0;
          sb_v0[2].d = v1;
          sb_warp_stuck();
          v0 = sb_v0[0];
          v1 = sb_v0[2].d;
        }
      }
      v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
      v0 = sb_str(sb_str_join(sb_to_str(v0), sb_to_str(a0_2)));
      sb_list_clear((&sb_l0[2]));
    }
    if (sb_warp_busy(laps)) {
      sb_v0[0] = v0;
      sb_v0[2].d = v1;
      sb_warp_stuck();
      v0 = sb_v0[0];
      v1 = sb_v0[2].d;
    }
  }
  v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
  sb_v0[0] = v0;
  sb_v0[2].d = v1;
}

static void sb_p1_2w(SbTarget *self, SbValue a0_0, SbValue a0_1) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[2].d;
  v1 = sb_v0[0];
  if (((double)sb_to_str(a0_1)->len == 0.0)) {
    v1 = sb_str((&sb_k0));
    sb_v0[2].d = v0;
    sb_v0[0] = v1;
    return;
  }
  sb_list_clear((&sb_l0[1]));
  v1 = sb_str((&sb_k1));
  v0 = 0.0;
  for (int64_t i0 = sb_repeat_count((double)sb_to_str(a0_0)->len); i0 > 0; i0--) {
    v0 += 1.0;
    sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(a0_0), v0)));
    if (((double)(&sb_l0[1])->len > (double)sb_to_str(a0_1)->len)) {
      sb_list_delete_at((&sb_l0[1]), 1.0);
    }
    if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(a0_1))) {
      v1 = sb_str((&sb_k0));
      sb_v0[2].d = v0;
      sb_v0[0] = v1;
      return;
    }
    if (sb_warp_busy(laps)) {
      sb_v0[2].d = v0;
      sb_v0[0] = v1;
      sb_warp_stuck();
      v0 = sb_v0[2].d;
      v1 = sb_v0[0];
    }
  }
  sb_v0[2].d = v0;
  sb_v0[0] = v1;
}

static void sb_p1_3w(SbTarget *self, double a0_0, SbValue a0_1) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[2].d;
  sb_list_clear((&sb_l0[1]));
  v0 = (double)sb_num_to_str(a0_0)->len;
  for (int64_t i0 = sb_repeat_count((double)sb_to_str(a0_1)->len); i0 > 0; i0--) {
    sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(a0_0, v0)));
    v0 += (-1.0);
    if (sb_warp_busy(laps)) {
      sb_v0[2].d = v0;
      sb_warp_stuck();
      v0 = sb_v0[2].d;
    }
  }
  sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), a0_1));
  sb_v0[2].d = v0;
}

static void sb_p1_4w(SbTarget *self, double a0_0, SbValue a0_1) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[2].d;
  sb_list_clear((&sb_l0[1]));
  v0 = 0.0;
  for (int64_t i0 = sb_repeat_count((double)sb_to_str(a0_1)->len); i0 > 0; i0--) {
    v0 += 1.0;
    sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(a0_0, v0)));
    if (sb_warp_busy(laps)) {
      sb_v0[2].d = v0;
      sb_warp_stuck();
      v0 = sb_v0[2].d;
    }
  }
  sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), a0_1));
  sb_v0[2].d = v0;
}

static void sb_p1_5w(SbTarget *self, double a0_0, SbValue a0_1) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[2].d;
  v1 = sb_v0[0];
  sb_list_clear((&sb_l0[1]));
  v1 = sb_num((-1.0));
  v0 = 0.0;
  for (int64_t i0 = sb_repeat_count((double)sb_num_to_str(a0_0)->len); i0 > 0; i0--) {
    v0 += 1.0;
    sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(a0_0, v0)));
    if (((double)(&sb_l0[1])->len > (double)sb_to_str(a0_1)->len)) {
      sb_list_delete_at((&sb_l0[1]), 1.0);
    }
    if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), a0_1)) {
      v1 = sb_num((v0 - ((double)sb_to_str(a0_1)->len - 1.0)));
      sb_v0[2].d = v0;
      sb_v0[0] = v1;
      return;
    }
    if (sb_warp_busy(laps)) {
      sb_v0[2].d = v0;
      sb_v0[0] = v1;
      sb_warp_stuck();
      v0 = sb_v0[2].d;
      v1 = sb_v0[0];
    }
  }
  sb_v0[2].d = v0;
  sb_v0[0] = v1;
}

static void sb_p1_9(SbTarget *self, SbValue a0_0) {
  sb_say(self, sb_str((&sb_k2)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k3), (&sb_k4))), false);
  sb_say(self, sb_str((&sb_k5)), false);
  sb_stop_all();
}

static void sb_p1_10(SbTarget *self, SbValue a0_0) {
  sb_say(self, sb_str((&sb_k2)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
  sb_say(self, sb_str((&sb_k5)), false);
  sb_stop_all();
}

static void sb_p1_11(SbTarget *self, SbValue a0_0, SbValue a0_1) {
  if (!sb_to_bool(a0_0)) {
    SbValue t0 = a0_1;
    {
      sb_say(self, sb_str((&sb_k2)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
      sb_say(self, sb_str((&sb_k5)), false);
      sb_stop_all();
    }
  }
}

static void sb_p1_12(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[2].d;
  v1 = sb_v0[0];
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = (double)sb_num_to_str(12333.0)->len;
    for (int64_t i0 = sb_repeat_count((double)sb_to_str(sb_num(333.0))->len); i0 > 0; i0--) {
      sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
      v0 += (-1.0);
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(333.0)));
  }
  SbValue t1 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t1)) {
      SbValue t2 = sb_str((&sb_k7));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = (double)sb_num_to_str(12333.0)->len;
    for (int64_t i3 = sb_repeat_count((double)sb_to_str(sb_num(33.0))->len); i3 > 0; i3--) {
      sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
      v0 += (-1.0);
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(33.0)));
  }
  SbValue t4 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t4)) {
      SbValue t5 = sb_str((&sb_k8));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = (double)sb_num_to_str(12333.0)->len;
    for (int64_t i6 = sb_repeat_count((double)sb_to_str(sb_str((&sb_str_empty)))->len); i6 > 0; i6--) {
      sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
      v0 += (-1.0);
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_str((&sb_str_empty))));
  }
  SbValue t7 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t7)) {
      SbValue t8 = sb_str((&sb_k9));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = (double)sb_num_to_str(12333.0)->len;
    for (int64_t i9 = sb_repeat_count((double)sb_to_str(sb_num(4.0))->len); i9 > 0; i9--) {
      sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
      v0 += (-1.0);
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(4.0)));
  }
  SbValue t10 = sb_bool(sb_eq_plain(v1, (&sb_k1)));
  {
    if (!sb_to_bool(t10)) {
      SbValue t11 = sb_str((&sb_k10));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = (double)sb_num_to_str(12333.0)->len;
    for (int64_t i12 = sb_repeat_count((double)sb_to_str(sb_num(123334.0))->len); i12 > 0; i12--) {
      sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
      v0 += (-1.0);
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(123334.0)));
  }
  SbValue t13 = sb_bool(sb_eq_plain(v1, (&sb_k1)));
  {
    if (!sb_to_bool(t13)) {
      SbValue t14 = sb_str((&sb_k11));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = (double)sb_num_to_str(12333.0)->len;
    for (int64_t i15 = sb_repeat_count((double)sb_to_str(sb_num(12333.0))->len); i15 > 0; i15--) {
      sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
      v0 += (-1.0);
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(12333.0)));
  }
  SbValue t16 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t16)) {
      SbValue t17 = sb_str((&sb_k12));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_str_empty)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x20;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i18 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i18 > 0; i18--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_str_empty)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_str_empty))))) {
        v1 = sb_str((&sb_k0));
        goto x20;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x20: ;
  }
  sb_v0[2].d = v0;
  sb_v0[0] = v1;
}

static void sb_p1_13(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[2].d;
  v1 = sb_v0[0];
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_str_empty)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x2;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i0 > 0; i0--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_str_empty)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_str_empty))))) {
        v1 = sb_str((&sb_k0));
        goto x2;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x2: ;
  }
  SbValue t1 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t1)) {
      SbValue t2 = sb_str((&sb_k14));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_str_empty)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x5;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i3 = sb_repeat_count((double)sb_to_str(sb_str((&sb_str_empty)))->len); i3 > 0; i3--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_str_empty))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_str_empty)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_str_empty))))) {
        v1 = sb_str((&sb_k0));
        goto x5;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x5: ;
  }
  SbValue t4 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t4)) {
      SbValue t5 = sb_str((&sb_k15));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_k13)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x8;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i6 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i6 > 0; i6--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k13)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k13))))) {
        v1 = sb_str((&sb_k0));
        goto x8;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x8: ;
  }
  SbValue t7 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t7)) {
      SbValue t8 = sb_str((&sb_k16));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_k17)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x11;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i9 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i9 > 0; i9--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k17)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k17))))) {
        v1 = sb_str((&sb_k0));
        goto x11;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x11: ;
  }
  SbValue t10 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t10)) {
      SbValue t11 = sb_str((&sb_k18));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_k19)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x14;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i12 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i12 > 0; i12--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k19)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k19))))) {
        v1 = sb_str((&sb_k0));
        goto x14;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x14: ;
  }
  SbValue t13 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t13)) {
      SbValue t14 = sb_str((&sb_k20));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_k21)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x17;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i15 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i15 > 0; i15--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k21)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k21))))) {
        v1 = sb_str((&sb_k0));
        goto x17;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x17: ;
  }
  SbValue t16 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t16)) {
      SbValue t17 = sb_str((&sb_k22));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_k23)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x20;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i18 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i18 > 0; i18--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k23)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k23))))) {
        v1 = sb_str((&sb_k0));
        goto x20;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x20: ;
  }
  SbValue t19 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t19)) {
      SbValue t20 = sb_str((&sb_k24));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_k25)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x23;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i21 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i21 > 0; i21--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k25)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k25))))) {
        v1 = sb_str((&sb_k0));
        goto x23;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x23: ;
  }
  SbValue t22 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
  {
    if (!sb_to_bool(t22)) {
      SbValue t23 = sb_str((&sb_k26));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    if (((double)sb_to_str(sb_str((&sb_k27)))->len == 0.0)) {
      v1 = sb_str((&sb_k0));
      goto x26;
    }
    sb_list_clear((&sb_l0[1]));
    v1 = sb_str((&sb_k1));
    v0 = 0.0;
    for (int64_t i24 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i24 > 0; i24--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k27)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k27))))) {
        v1 = sb_str((&sb_k0));
        goto x26;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x26: ;
  }
  SbValue t25 = sb_bool(sb_eq_plain(v1, (&sb_k1)));
  {
    if (!sb_to_bool(t25)) {
      SbValue t26 = sb_str((&sb_k28));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_v0[2].d = v0;
  sb_v0[0] = v1;
}

static void sb_p1_14(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[2].d;
  v1 = sb_v0[0];
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v1 = sb_num((-1.0));
    v0 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i0 > 0; i0--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_num(1.0))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1.0))) {
        v1 = sb_num((v0 - ((double)sb_to_str(sb_num(1.0))->len - 1.0)));
        goto x2;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x2: ;
  }
  SbValue t1 = sb_bool(sb_eq(v1, sb_num(1.0)));
  {
    if (!sb_to_bool(t1)) {
      SbValue t2 = sb_str((&sb_k29));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v1 = sb_num((-1.0));
    v0 = 0.0;
    for (int64_t i3 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i3 > 0; i3--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_num(2.0))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(2.0))) {
        v1 = sb_num((v0 - ((double)sb_to_str(sb_num(2.0))->len - 1.0)));
        goto x5;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x5: ;
  }
  SbValue t4 = sb_bool(sb_eq(v1, sb_num(2.0)));
  {
    if (!sb_to_bool(t4)) {
      SbValue t5 = sb_str((&sb_k30));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v1 = sb_num((-1.0));
    v0 = 0.0;
    for (int64_t i6 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i6 > 0; i6--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_num(3.0))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(3.0))) {
        v1 = sb_num((v0 - ((double)sb_to_str(sb_num(3.0))->len - 1.0)));
        goto x8;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x8: ;
  }
  SbValue t7 = sb_bool(sb_eq(v1, sb_num(3.0)));
  {
    if (!sb_to_bool(t7)) {
      SbValue t8 = sb_str((&sb_k31));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v1 = sb_num((-1.0));
    v0 = 0.0;
    for (int64_t i9 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i9 > 0; i9--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
      if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k32)))->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_str((&sb_k32)))) {
        v1 = sb_num((v0 - ((double)sb_to_str(sb_str((&sb_k32)))->len - 1.0)));
        goto x11;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
        v1 = sb_v0[0];
      }
    }
    x11: ;
  }
  SbValue t10 = sb_bool(sb_eq(v1, sb_num((-1.0))));
  {
    if (!sb_to_bool(t10)) {
      SbValue t11 = sb_str((&sb_k33));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_v0[0] = v1;
        sb_stop_all();
      }
    }
  }
  sb_v0[2].d = v0;
  sb_v0[0] = v1;
}

static void sb_p1_15(SbTarget *self) {

}

static void sb_p1_16(SbTarget *self) {
  SB_LAPS(laps);
  SbValue v0;
  double v1;
  v0 = sb_v0[0];
  v1 = sb_v0[2].d;
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    sb_list_clear((&sb_l0[2]));
    v0 = sb_str((&sb_str_empty));
    v1 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)sb_num_to_str(123456.0)->len); i0 > 0; i0--) {
      v1 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123456.0, v1)));
      if (((double)(&sb_l0[1])->len > (double)sb_num_to_str(345.0)->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      sb_list_push((&sb_l0[2]), sb_str(sb_num_letter(123456.0, v1)));
      if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(345.0))) {
        for (int64_t i1 = sb_repeat_count((double)sb_num_to_str(345.0)->len); i1 > 0; i1--) {
          sb_list_pop((&sb_l0[2]));
          if (sb_warp_busy(laps)) {
            sb_v0[0] = v0;
            sb_v0[2].d = v1;
            sb_warp_stuck();
            v0 = sb_v0[0];
            v1 = sb_v0[2].d;
          }
        }
        v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
        v0 = sb_str(sb_str_join(sb_to_str(v0), sb_to_str(sb_str((&sb_k17)))));
        sb_list_clear((&sb_l0[2]));
      }
      if (sb_warp_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[2].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[0];
        v1 = sb_v0[2].d;
      }
    }
    v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
  }
  SbValue t2 = sb_bool(sb_eq_plain(v0, (&sb_k34)));
  {
    if (!sb_to_bool(t2)) {
      SbValue t3 = sb_str((&sb_k35));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[0] = v0;
        sb_v0[2].d = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    sb_list_clear((&sb_l0[2]));
    v0 = sb_str((&sb_str_empty));
    v1 = 0.0;
    for (int64_t i4 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i4 > 0; i4--) {
      v1 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v1)));
      if (((double)(&sb_l0[1])->len > (double)sb_num_to_str(123.0)->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      sb_list_push((&sb_l0[2]), sb_str(sb_num_letter(123.0, v1)));
      if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(123.0))) {
        for (int64_t i5 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i5 > 0; i5--) {
          sb_list_pop((&sb_l0[2]));
          if (sb_warp_busy(laps)) {
            sb_v0[0] = v0;
            sb_v0[2].d = v1;
            sb_warp_stuck();
            v0 = sb_v0[0];
            v1 = sb_v0[2].d;
          }
        }
        v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
        v0 = sb_str(sb_str_join(sb_to_str(v0), sb_to_str(sb_num(456.0))));
        sb_list_clear((&sb_l0[2]));
      }
      if (sb_warp_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[2].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[0];
        v1 = sb_v0[2].d;
      }
    }
    v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
  }
  SbValue t6 = sb_bool(sb_eq(v0, sb_num(456.0)));
  {
    if (!sb_to_bool(t6)) {
      SbValue t7 = sb_str((&sb_k36));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[0] = v0;
        sb_v0[2].d = v1;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    sb_list_clear((&sb_l0[2]));
    v0 = sb_str((&sb_str_empty));
    v1 = 0.0;
    for (int64_t i8 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i8 > 0; i8--) {
      v1 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v1)));
      if (((double)(&sb_l0[1])->len > (double)sb_num_to_str(1234.0)->len)) {
        sb_list_delete_at((&sb_l0[1]), 1.0);
      }
      sb_list_push((&sb_l0[2]), sb_str(sb_num_letter(123.0, v1)));
      if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1234.0))) {
        for (int64_t i9 = sb_repeat_count((double)sb_num_to_str(1234.0)->len); i9 > 0; i9--) {
          sb_list_pop((&sb_l0[2]));
          if (sb_warp_busy(laps)) {
            sb_v0[0] = v0;
            sb_v0[2].d = v1;
            sb_warp_stuck();
            v0 = sb_v0[0];
            v1 = sb_v0[2].d;
          }
        }
        v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
        v0 = sb_str(sb_str_join(sb_to_str(v0), sb_to_str(sb_num(456.0))));
        sb_list_clear((&sb_l0[2]));
      }
      if (sb_warp_busy(laps)) {
        sb_v0[0] = v0;
        sb_v0[2].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[0];
        v1 = sb_v0[2].d;
      }
    }
    v0 = sb_str(sb_str_join(sb_to_str(v0), sb_list_contents((&sb_l0[2]))));
  }
  SbValue t10 = sb_bool(sb_eq(v0, sb_num(123.0)));
  {
    if (!sb_to_bool(t10)) {
      SbValue t11 = sb_str((&sb_k37));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[0] = v0;
        sb_v0[2].d = v1;
        sb_stop_all();
      }
    }
  }
  sb_v0[0] = v0;
  sb_v0[2].d = v1;
}

static void sb_p1_17(SbTarget *self) {

}

static void sb_p1_18(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[2].d;
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)sb_to_str(sb_num(12333.0))->len); i0 > 0; i0--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
      }
    }
    sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(12333.0)));
  }
  SbValue t1 = sb_bool(sb_eq_plain(sb_v0[0], (&sb_k0)));
  {
    if (!sb_to_bool(t1)) {
      SbValue t2 = sb_str((&sb_k38));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = 0.0;
    for (int64_t i3 = sb_repeat_count((double)sb_to_str(sb_num(1233.0))->len); i3 > 0; i3--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
      }
    }
    sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1233.0)));
  }
  SbValue t4 = sb_bool(sb_eq_plain(sb_v0[0], (&sb_k0)));
  {
    if (!sb_to_bool(t4)) {
      SbValue t5 = sb_str((&sb_k39));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = 0.0;
    for (int64_t i6 = sb_repeat_count((double)sb_to_str(sb_num(123.0))->len); i6 > 0; i6--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
      }
    }
    sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(123.0)));
  }
  SbValue t7 = sb_bool(sb_eq_plain(sb_v0[0], (&sb_k0)));
  {
    if (!sb_to_bool(t7)) {
      SbValue t8 = sb_str((&sb_k40));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = 0.0;
    for (int64_t i9 = sb_repeat_count((double)sb_to_str(sb_num(12.0))->len); i9 > 0; i9--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
      }
    }
    sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(12.0)));
  }
  SbValue t10 = sb_bool(sb_eq_plain(sb_v0[0], (&sb_k0)));
  {
    if (!sb_to_bool(t10)) {
      SbValue t11 = sb_str((&sb_k41));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = 0.0;
    for (int64_t i12 = sb_repeat_count((double)sb_to_str(sb_num(1.0))->len); i12 > 0; i12--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
      }
    }
    sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1.0)));
  }
  SbValue t13 = sb_bool(sb_eq_plain(sb_v0[0], (&sb_k0)));
  {
    if (!sb_to_bool(t13)) {
      SbValue t14 = sb_str((&sb_k42));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = 0.0;
    for (int64_t i15 = sb_repeat_count((double)sb_to_str(sb_str((&sb_str_empty)))->len); i15 > 0; i15--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
      }
    }
    sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_str((&sb_str_empty))));
  }
  SbValue t16 = sb_bool(sb_eq_plain(sb_v0[0], (&sb_k0)));
  {
    if (!sb_to_bool(t16)) {
      SbValue t17 = sb_str((&sb_k43));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[1]));
    v0 = 0.0;
    for (int64_t i18 = sb_repeat_count((double)sb_to_str(sb_num(33.0))->len); i18 > 0; i18--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
      if (sb_warp_busy(laps)) {
        sb_v0[2].d = v0;
        sb_warp_stuck();
        v0 = sb_v0[2].d;
      }
    }
    sb_v0[0] = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(33.0)));
  }
  SbValue t19 = sb_bool(sb_eq_plain(sb_v0[0], (&sb_k1)));
  {
    if (!sb_to_bool(t19)) {
      SbValue t20 = sb_str((&sb_k44));
      {
        sb_say(self, sb_str((&sb_k2)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
        sb_say(self, sb_str((&sb_k5)), false);
        sb_v0[2].d = v0;
        sb_stop_all();
      }
    }
  }
  sb_v0[2].d = v0;
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[2].d;
  v1 = sb_v0[0];
  {
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = (double)sb_num_to_str(12333.0)->len;
      for (int64_t i0 = sb_repeat_count((double)sb_to_str(sb_num(333.0))->len); i0 > 0; i0--) {
        sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
        v0 += (-1.0);
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(333.0)));
    }
    SbValue t1 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t1)) {
        SbValue t2 = sb_str((&sb_k7));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = (double)sb_num_to_str(12333.0)->len;
      for (int64_t i3 = sb_repeat_count((double)sb_to_str(sb_num(33.0))->len); i3 > 0; i3--) {
        sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
        v0 += (-1.0);
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(33.0)));
    }
    SbValue t4 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t4)) {
        SbValue t5 = sb_str((&sb_k8));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = (double)sb_num_to_str(12333.0)->len;
      for (int64_t i6 = sb_repeat_count((double)sb_to_str(sb_str((&sb_str_empty)))->len); i6 > 0; i6--) {
        sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
        v0 += (-1.0);
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_str((&sb_str_empty))));
    }
    SbValue t7 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t7)) {
        SbValue t8 = sb_str((&sb_k9));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = (double)sb_num_to_str(12333.0)->len;
      for (int64_t i9 = sb_repeat_count((double)sb_to_str(sb_num(4.0))->len); i9 > 0; i9--) {
        sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
        v0 += (-1.0);
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(4.0)));
    }
    SbValue t10 = sb_bool(sb_eq_plain(v1, (&sb_k1)));
    {
      if (!sb_to_bool(t10)) {
        SbValue t11 = sb_str((&sb_k10));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = (double)sb_num_to_str(12333.0)->len;
      for (int64_t i12 = sb_repeat_count((double)sb_to_str(sb_num(123334.0))->len); i12 > 0; i12--) {
        sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
        v0 += (-1.0);
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(123334.0)));
    }
    SbValue t13 = sb_bool(sb_eq_plain(v1, (&sb_k1)));
    {
      if (!sb_to_bool(t13)) {
        SbValue t14 = sb_str((&sb_k11));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = (double)sb_num_to_str(12333.0)->len;
      for (int64_t i15 = sb_repeat_count((double)sb_to_str(sb_num(12333.0))->len); i15 > 0; i15--) {
        sb_list_insert((&sb_l0[1]), sb_num(1.0), sb_str(sb_num_letter(12333.0, v0)));
        v0 += (-1.0);
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(12333.0)));
    }
    SbValue t16 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t16)) {
        SbValue t17 = sb_str((&sb_k12));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_str_empty)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x20;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i18 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i18 > 0; i18--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_str_empty)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_str_empty))))) {
          v1 = sb_str((&sb_k0));
          goto x20;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x20: ;
    }
  }
  {
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = 0.0;
      for (int64_t i19 = sb_repeat_count((double)sb_to_str(sb_num(12333.0))->len); i19 > 0; i19--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(12333.0)));
    }
    SbValue t20 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t20)) {
        SbValue t21 = sb_str((&sb_k38));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = 0.0;
      for (int64_t i22 = sb_repeat_count((double)sb_to_str(sb_num(1233.0))->len); i22 > 0; i22--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1233.0)));
    }
    SbValue t23 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t23)) {
        SbValue t24 = sb_str((&sb_k39));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = 0.0;
      for (int64_t i25 = sb_repeat_count((double)sb_to_str(sb_num(123.0))->len); i25 > 0; i25--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(123.0)));
    }
    SbValue t26 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t26)) {
        SbValue t27 = sb_str((&sb_k40));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = 0.0;
      for (int64_t i28 = sb_repeat_count((double)sb_to_str(sb_num(12.0))->len); i28 > 0; i28--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(12.0)));
    }
    SbValue t29 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t29)) {
        SbValue t30 = sb_str((&sb_k41));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = 0.0;
      for (int64_t i31 = sb_repeat_count((double)sb_to_str(sb_num(1.0))->len); i31 > 0; i31--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1.0)));
    }
    SbValue t32 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t32)) {
        SbValue t33 = sb_str((&sb_k42));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = 0.0;
      for (int64_t i34 = sb_repeat_count((double)sb_to_str(sb_str((&sb_str_empty)))->len); i34 > 0; i34--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_str((&sb_str_empty))));
    }
    SbValue t35 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t35)) {
        SbValue t36 = sb_str((&sb_k43));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v0 = 0.0;
      for (int64_t i37 = sb_repeat_count((double)sb_to_str(sb_num(33.0))->len); i37 > 0; i37--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(12333.0, v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_bool(sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(33.0)));
    }
    SbValue t38 = sb_bool(sb_eq_plain(v1, (&sb_k1)));
    {
      if (!sb_to_bool(t38)) {
        SbValue t39 = sb_str((&sb_k44));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
  }
  {
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_str_empty)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x44;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i40 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i40 > 0; i40--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_str_empty)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_str_empty))))) {
          v1 = sb_str((&sb_k0));
          goto x44;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x44: ;
    }
    SbValue t41 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t41)) {
        SbValue t42 = sb_str((&sb_k14));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_str_empty)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x47;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i43 = sb_repeat_count((double)sb_to_str(sb_str((&sb_str_empty)))->len); i43 > 0; i43--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_str_empty))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_str_empty)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_str_empty))))) {
          v1 = sb_str((&sb_k0));
          goto x47;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x47: ;
    }
    SbValue t44 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t44)) {
        SbValue t45 = sb_str((&sb_k15));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_k13)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x50;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i46 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i46 > 0; i46--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k13)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k13))))) {
          v1 = sb_str((&sb_k0));
          goto x50;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x50: ;
    }
    SbValue t47 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t47)) {
        SbValue t48 = sb_str((&sb_k16));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_k17)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x53;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i49 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i49 > 0; i49--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k17)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k17))))) {
          v1 = sb_str((&sb_k0));
          goto x53;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x53: ;
    }
    SbValue t50 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t50)) {
        SbValue t51 = sb_str((&sb_k18));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_k19)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x56;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i52 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i52 > 0; i52--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k19)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k19))))) {
          v1 = sb_str((&sb_k0));
          goto x56;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x56: ;
    }
    SbValue t53 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t53)) {
        SbValue t54 = sb_str((&sb_k20));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_k21)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x59;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i55 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i55 > 0; i55--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k21)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k21))))) {
          v1 = sb_str((&sb_k0));
          goto x59;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x59: ;
    }
    SbValue t56 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t56)) {
        SbValue t57 = sb_str((&sb_k22));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_k23)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x62;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i58 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i58 > 0; i58--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k23)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k23))))) {
          v1 = sb_str((&sb_k0));
          goto x62;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x62: ;
    }
    SbValue t59 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t59)) {
        SbValue t60 = sb_str((&sb_k24));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_k25)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x65;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i61 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i61 > 0; i61--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k25)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k25))))) {
          v1 = sb_str((&sb_k0));
          goto x65;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x65: ;
    }
    SbValue t62 = sb_bool(sb_eq_plain(v1, (&sb_k0)));
    {
      if (!sb_to_bool(t62)) {
        SbValue t63 = sb_str((&sb_k26));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      if (((double)sb_to_str(sb_str((&sb_k27)))->len == 0.0)) {
        v1 = sb_str((&sb_k0));
        goto x68;
      }
      sb_list_clear((&sb_l0[1]));
      v1 = sb_str((&sb_k1));
      v0 = 0.0;
      for (int64_t i64 = sb_repeat_count((double)sb_to_str(sb_str((&sb_k13)))->len); i64 > 0; i64--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_str_letter(sb_to_str(sb_str((&sb_k13))), v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k27)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_str_eq_ci(sb_list_contents((&sb_l0[1])), sb_to_str(sb_str((&sb_k27))))) {
          v1 = sb_str((&sb_k0));
          goto x68;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x68: ;
    }
    SbValue t65 = sb_bool(sb_eq_plain(v1, (&sb_k1)));
    {
      if (!sb_to_bool(t65)) {
        SbValue t66 = sb_str((&sb_k28));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
  }
  {
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v1 = sb_num((-1.0));
      v0 = 0.0;
      for (int64_t i67 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i67 > 0; i67--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_num(1.0))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1.0))) {
          v1 = sb_num((v0 - ((double)sb_to_str(sb_num(1.0))->len - 1.0)));
          goto x72;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x72: ;
    }
    SbValue t68 = sb_bool(sb_eq(v1, sb_num(1.0)));
    {
      if (!sb_to_bool(t68)) {
        SbValue t69 = sb_str((&sb_k29));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v1 = sb_num((-1.0));
      v0 = 0.0;
      for (int64_t i70 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i70 > 0; i70--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_num(2.0))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(2.0))) {
          v1 = sb_num((v0 - ((double)sb_to_str(sb_num(2.0))->len - 1.0)));
          goto x75;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x75: ;
    }
    SbValue t71 = sb_bool(sb_eq(v1, sb_num(2.0)));
    {
      if (!sb_to_bool(t71)) {
        SbValue t72 = sb_str((&sb_k30));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v1 = sb_num((-1.0));
      v0 = 0.0;
      for (int64_t i73 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i73 > 0; i73--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_num(3.0))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(3.0))) {
          v1 = sb_num((v0 - ((double)sb_to_str(sb_num(3.0))->len - 1.0)));
          goto x78;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x78: ;
    }
    SbValue t74 = sb_bool(sb_eq(v1, sb_num(3.0)));
    {
      if (!sb_to_bool(t74)) {
        SbValue t75 = sb_str((&sb_k31));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      v1 = sb_num((-1.0));
      v0 = 0.0;
      for (int64_t i76 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i76 > 0; i76--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_to_str(sb_str((&sb_k32)))->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_str((&sb_k32)))) {
          v1 = sb_num((v0 - ((double)sb_to_str(sb_str((&sb_k32)))->len - 1.0)));
          goto x81;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      x81: ;
    }
    SbValue t77 = sb_bool(sb_eq(v1, sb_num((-1.0))));
    {
      if (!sb_to_bool(t77)) {
        SbValue t78 = sb_str((&sb_k33));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
  }
  {
  }
  {
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      sb_list_clear((&sb_l0[2]));
      v1 = sb_str((&sb_str_empty));
      v0 = 0.0;
      for (int64_t i79 = sb_repeat_count((double)sb_num_to_str(123456.0)->len); i79 > 0; i79--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123456.0, v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_num_to_str(345.0)->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        sb_list_push((&sb_l0[2]), sb_str(sb_num_letter(123456.0, v0)));
        if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(345.0))) {
          for (int64_t i80 = sb_repeat_count((double)sb_num_to_str(345.0)->len); i80 > 0; i80--) {
            sb_list_pop((&sb_l0[2]));
            if (sb_warp_busy(laps)) {
              sb_v0[2].d = v0;
              sb_v0[0] = v1;
              sb_warp_stuck();
              v0 = sb_v0[2].d;
              v1 = sb_v0[0];
            }
          }
          v1 = sb_str(sb_str_join(sb_to_str(v1), sb_list_contents((&sb_l0[2]))));
          v1 = sb_str(sb_str_join(sb_to_str(v1), sb_to_str(sb_str((&sb_k17)))));
          sb_list_clear((&sb_l0[2]));
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_str(sb_str_join(sb_to_str(v1), sb_list_contents((&sb_l0[2]))));
    }
    SbValue t81 = sb_bool(sb_eq_plain(v1, (&sb_k34)));
    {
      if (!sb_to_bool(t81)) {
        SbValue t82 = sb_str((&sb_k35));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      sb_list_clear((&sb_l0[2]));
      v1 = sb_str((&sb_str_empty));
      v0 = 0.0;
      for (int64_t i83 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i83 > 0; i83--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_num_to_str(123.0)->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        sb_list_push((&sb_l0[2]), sb_str(sb_num_letter(123.0, v0)));
        if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(123.0))) {
          for (int64_t i84 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i84 > 0; i84--) {
            sb_list_pop((&sb_l0[2]));
            if (sb_warp_busy(laps)) {
              sb_v0[2].d = v0;
              sb_v0[0] = v1;
              sb_warp_stuck();
              v0 = sb_v0[2].d;
              v1 = sb_v0[0];
            }
          }
          v1 = sb_str(sb_str_join(sb_to_str(v1), sb_list_contents((&sb_l0[2]))));
          v1 = sb_str(sb_str_join(sb_to_str(v1), sb_to_str(sb_num(456.0))));
          sb_list_clear((&sb_l0[2]));
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_str(sb_str_join(sb_to_str(v1), sb_list_contents((&sb_l0[2]))));
    }
    SbValue t85 = sb_bool(sb_eq(v1, sb_num(456.0)));
    {
      if (!sb_to_bool(t85)) {
        SbValue t86 = sb_str((&sb_k36));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
    sb_warp_begin();
    {
      sb_list_clear((&sb_l0[1]));
      sb_list_clear((&sb_l0[2]));
      v1 = sb_str((&sb_str_empty));
      v0 = 0.0;
      for (int64_t i87 = sb_repeat_count((double)sb_num_to_str(123.0)->len); i87 > 0; i87--) {
        v0 += 1.0;
        sb_list_push((&sb_l0[1]), sb_str(sb_num_letter(123.0, v0)));
        if (((double)(&sb_l0[1])->len > (double)sb_num_to_str(1234.0)->len)) {
          sb_list_delete_at((&sb_l0[1]), 1.0);
        }
        sb_list_push((&sb_l0[2]), sb_str(sb_num_letter(123.0, v0)));
        if (sb_eq(sb_str(sb_list_contents((&sb_l0[1]))), sb_num(1234.0))) {
          for (int64_t i88 = sb_repeat_count((double)sb_num_to_str(1234.0)->len); i88 > 0; i88--) {
            sb_list_pop((&sb_l0[2]));
            if (sb_warp_busy(laps)) {
              sb_v0[2].d = v0;
              sb_v0[0] = v1;
              sb_warp_stuck();
              v0 = sb_v0[2].d;
              v1 = sb_v0[0];
            }
          }
          v1 = sb_str(sb_str_join(sb_to_str(v1), sb_list_contents((&sb_l0[2]))));
          v1 = sb_str(sb_str_join(sb_to_str(v1), sb_to_str(sb_num(456.0))));
          sb_list_clear((&sb_l0[2]));
        }
        if (sb_warp_busy(laps)) {
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_warp_stuck();
          v0 = sb_v0[2].d;
          v1 = sb_v0[0];
        }
      }
      v1 = sb_str(sb_str_join(sb_to_str(v1), sb_list_contents((&sb_l0[2]))));
    }
    SbValue t89 = sb_bool(sb_eq(v1, sb_num(123.0)));
    {
      if (!sb_to_bool(t89)) {
        SbValue t90 = sb_str((&sb_k37));
        {
          sb_say(self, sb_str((&sb_k2)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k6), (&sb_k4))), false);
          sb_say(self, sb_str((&sb_k5)), false);
          sb_v0[2].d = v0;
          sb_v0[0] = v1;
          sb_stop_all();
        }
      }
    }
  }
  {
  }
  SbValue t91 = sb_str(sb_str_join(sb_num_to_str(sb_timer()), (&sb_k45)));
  {
    sb_say(self, sb_str((&sb_k2)), false);
    sb_say(self, sb_str(sb_str_join((&sb_k3), (&sb_k4))), false);
    sb_say(self, sb_str((&sb_k5)), false);
    sb_v0[2].d = v0;
    sb_v0[0] = v1;
    sb_stop_all();
  }
  sb_v0[2].d = v0;
  sb_v0[0] = v1;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k46), 0, 2, 240.5, 180.5, 2.0, 481.0, 361.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k47), {(-1.0), NULL}, false},
  {(&sb_k48), {6.0, NULL}, false},
  {(&sb_k49), {3.0, NULL}, false},
  {(&sb_k50), {4.0, NULL}, false},
  {(&sb_k51), {0.0, (&sb_k52)}, false},
  {(&sb_k53), {0.0, &sb_const_true}, false},
  {(&sb_k54), {2.0, NULL}, false}
};
static const SbConst sb_items0_0[] = {
  {6.0, NULL}, {0.0, (&sb_str_empty)}, {0.0, (&sb_str_empty)}, {0.0, (&sb_str_empty)}
};
static const double sb_items0_1[] = {
  3.0
};
static const double sb_items0_2[] = {
  1.0, 2.0, 3.0
};
static const SbConst sb_items0_3[] = {
  {0.0, (&sb_k59)}, {0.0, (&sb_k60)}, {0.0, (&sb_k61)}, {0.0, (&sb_k62)}, {0.0, (&sb_k63)}, {0.0, (&sb_k64)}, {0.0, (&sb_k65)}, {0.0, (&sb_k66)}, {0.0, (&sb_k67)}
};
static const SbConst sb_items0_4[] = {
  {6.0, NULL}, {0.0, (&sb_str_empty)}, {0.0, (&sb_str_empty)}, {0.0, (&sb_str_empty)}
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k55), sb_items0_0, NULL, 4},
  {(&sb_k56), NULL, sb_items0_1, 1},
  {(&sb_k57), NULL, sb_items0_2, 3},
  {(&sb_k58), sb_items0_3, NULL, 9},
  {(&sb_k68), sb_items0_4, NULL, 4}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k69),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 7,
  .vars = sb_vars0,
  .list_count = 5,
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
  {(&sb_k70), 1, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k71),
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
  .visible = false,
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
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k48), .param = (&sb_k48), .opcode = (&sb_k72), .x = 5.0, .y = 212.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 2, .mode = 0, .label = (&sb_k49), .param = (&sb_k49), .opcode = (&sb_k72), .x = 5.0, .y = 239.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k47), .param = (&sb_k47), .opcode = (&sb_k72), .x = 143.0, .y = 294.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 3, .mode = 0, .label = (&sb_k50), .param = (&sb_k50), .opcode = (&sb_k72), .x = 5.0, .y = 266.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 6, .mode = 0, .label = (&sb_k54), .param = (&sb_k54), .opcode = (&sb_k72), .x = 252.0, .y = 313.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 4, .mode = 0, .label = (&sb_k51), .param = (&sb_k51), .opcode = (&sb_k72), .x = 69.0, .y = 271.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 5, .mode = 0, .label = (&sb_k53), .param = (&sb_k53), .opcode = (&sb_k72), .x = 260.0, .y = 269.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k55), .param = (&sb_k55), .opcode = (&sb_k73), .x = 5.0, .y = 5.0, .width = 122.0, .height = 222.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 1, .mode = 3, .label = (&sb_k56), .param = (&sb_k56), .opcode = (&sb_k73), .x = 370.0, .y = 53.0, .width = 112.0, .height = 222.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 2, .mode = 3, .label = (&sb_k57), .param = (&sb_k57), .opcode = (&sb_k73), .x = 0.0, .y = 47.0, .width = 122.0, .height = 222.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 4, .mode = 3, .label = (&sb_k68), .param = (&sb_k68), .opcode = (&sb_k73), .x = 121.0, .y = 4.0, .width = 214.0, .height = 292.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 3, .mode = 3, .label = (&sb_k58), .param = (&sb_k58), .opcode = (&sb_k73), .x = 121.0, .y = 7.0, .width = 233.0, .height = 262.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 5679},
  {5679, 71},
  {5750, 452608}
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
  .monitor_count = 12,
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
  .title = (&sb_k74),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
