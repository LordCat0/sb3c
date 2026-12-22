#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,49};
static SbString sb_k0 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {102,97,105,108,32};
static SbString sb_k1 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {48};
static SbString sb_k2 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.0, sb_k2_c};
static const uint16_t sb_k3_c[] = {101,110,100};
static SbString sb_k3 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {112,97,115,115,32};
static SbString sb_k4 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {97,100,100,105,110,103,32,109,117,115,116,32,119,111,114,107,32,119,47,32,102,108,111,97,116,105,110,103,32,112,111,105,110,116,32,101,114,114,111,114,115};
static SbString sb_k5 = {41, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {115,117,98,116,114,97,99,116,105,111,110,32,109,117,115,116,32,119,111,114,107,32,119,47,32,102,108,111,97,116,105,110,103,32,112,111,105,110,116,32,101,114,114,111,114,115};
static SbString sb_k6 = {46, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {115,117,98,115,116,114,97,99,116,105,111,110,32,115,104,111,117,108,100,32,105,110,118,101,114,116,32,119,105,116,104,32,101,109,112,116,121,32,114,105,103,104,116,32,115,105,100,101};
static SbString sb_k7 = {48, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {109,117,108,116,105,112,108,105,99,97,116,105,111,110,32,109,117,115,116,32,119,111,114,107};
static SbString sb_k8 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {100,105,118,105,115,105,111,110,32,109,117,115,116,32,119,111,114,107};
static SbString sb_k9 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {73,110,102,105,110,105,116,121};
static SbString sb_k10 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, INFINITY, sb_k10_c};
static const uint16_t sb_k11_c[] = {49,48,48,47,48,32,109,117,115,116,32,101,113,117,97,108,32,73,110,102,105,110,105,116,121};
static SbString sb_k11 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {112,105,99,107,32,114,97,110,100,111,109,32,115,104,111,117,108,100,32,104,97,118,101,32,97,32,108,111,119,101,114,32,98,111,117,110,100,32,40,105,110,99,108,117,115,105,118,101,41};
static SbString sb_k12 = {49, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {112,105,99,107,32,114,97,110,100,111,109,32,115,104,111,117,108,100,32,104,97,118,101,32,97,110,32,117,112,112,101,114,32,98,111,117,110,100,32,40,105,110,99,108,117,115,105,118,101,41};
static SbString sb_k13 = {50, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {112,105,99,107,32,114,97,110,100,111,109,32,111,102,32,114,97,110,103,101,32,48,32,115,104,111,117,108,100,32,114,101,116,117,114,110,32,101,105,116,104,101,114,32,98,111,117,110,100};
static SbString sb_k14 = {49, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {112,105,99,107,32,114,97,110,100,111,109,32,119,47,32,100,101,99,105,109,97,108,32,98,111,117,110,100,115,32,115,104,111,117,108,100,32,114,101,116,117,114,110,32,100,101,99,105,109,97,108,115};
static SbString sb_k15 = {52, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {112,105,99,107,32,114,97,110,100,111,109,32,119,47,32,100,101,99,105,109,97,108,32,40,46,48,41,32,98,111,117,110,100,115,32,115,104,111,117,108,100,32,114,101,116,117,114,110,32,100,101,99,105,109,97,108,115};
static SbString sb_k16 = {57, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {49,32,109,117,115,116,32,98,101,32,103,114,101,97,116,101,114,32,116,104,97,110,32,48};
static SbString sb_k17 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {48,32,109,117,115,116,32,110,111,116,32,98,101,32,103,114,101,97,116,101,114,32,116,104,97,110,32,49};
static SbString sb_k18 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {48,32,109,117,115,116,32,32,98,101,32,108,101,115,115,32,116,104,97,110,32,49};
static SbString sb_k19 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {49,32,109,117,115,116,32,110,111,116,32,98,101,32,103,114,101,97,116,101,114,32,116,104,97,110,32,49};
static SbString sb_k20 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {49,32,109,117,115,116,32,101,113,117,97,108,32,49};
static SbString sb_k21 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {104,101,108,108,111};
static SbString sb_k22 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {119,111,114,108,100};
static SbString sb_k23 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {104,101,108,108,111,32,109,117,115,116,32,110,111,116,32,101,113,117,97,108,32,119,111,114,108,100};
static SbString sb_k24 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {104,101,108,108,111,32,109,117,115,116,32,101,113,117,97,108,32,104,101,108,108,111};
static SbString sb_k25 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {101,109,112,116,121,32,109,117,115,116,32,101,113,117,97,108,32,101,109,112,116,121};
static SbString sb_k26 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {32};
static SbString sb_k27 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.0, sb_k27_c};
static const uint16_t sb_k28_c[] = {115,112,97,99,101,115,32,109,117,115,116,32,110,111,116,32,98,101,32,105,103,110,111,114,101,100,32,105,110,32,101,113,117,97,108};
static SbString sb_k28 = {35, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {55357,56396};
static SbString sb_k29 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {101,113,117,97,108,32,115,104,111,117,108,100,32,115,117,112,112,111,114,116,32,101,109,111,106,105};
static SbString sb_k30 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {110,117,109,98,101,114,32,99,111,109,112,97,114,105,115,111,110,32,109,117,115,116,32,98,101,32,112,114,101,99,105,115,101};
static SbString sb_k31 = {33, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {46,49};
static SbString sb_k32 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.1, sb_k32_c};
static const uint16_t sb_k33_c[] = {46,49,48};
static SbString sb_k33 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.1, sb_k33_c};
static const uint16_t sb_k34_c[] = {110,117,109,98,101,114,32,99,111,109,112,97,114,105,115,111,110,32,115,104,111,117,108,100,32,100,105,115,114,101,103,97,114,100,32,102,111,108,108,111,119,105,110,103,32,122,101,114,111,115};
static SbString sb_k34 = {50, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {110,117,109,98,101,114,32,99,111,109,112,97,114,105,115,111,110,32,115,104,111,117,108,100,32,100,105,115,114,101,103,97,114,100,32,108,101,97,100,105,110,103,32,122,101,114,111,115};
static SbString sb_k35 = {48, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};
static const uint16_t sb_k36_c[] = {110,117,109,98,101,114,32,78,97,78,32,109,117,115,116,32,101,113,117,97,108,32,110,117,109,98,101,114,32,78,97,78};
static SbString sb_k36 = {32, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k36_c};
static const uint16_t sb_k37_c[] = {101,109,112,116,121,32,110,101,103,97,116,101,32,109,117,115,116,32,98,101,32,116,114,117,101};
static SbString sb_k37 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k37_c};
static const uint16_t sb_k38_c[] = {110,101,103,97,116,101,32,116,114,117,101,32,109,117,115,116,32,98,101,32,102,97,108,115,101};
static SbString sb_k38 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k38_c};
static const uint16_t sb_k39_c[] = {110,101,103,97,116,101,115,32,109,117,115,116,32,98,101,32,115,116,97,99,107,97,98,108,101,32,116,111,32,116,104,101,32,109,111,111,110};
static SbString sb_k39 = {37, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k39_c};
static const uint16_t sb_k40_c[] = {97,112,112,108,101,32};
static SbString sb_k40 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k40_c};
static const uint16_t sb_k41_c[] = {98,97,110,97,110,97};
static SbString sb_k41 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k41_c};
static const uint16_t sb_k42_c[] = {97,112,112,108,101,32,98,97,110,97,110,97};
static SbString sb_k42 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k42_c};
static const uint16_t sb_k43_c[] = {106,111,105,110,32,109,117,115,116,32,106,111,105,110,32,115,116,114,105,110,103,115};
static SbString sb_k43 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k43_c};
static const uint16_t sb_k44_c[] = {97,112,112,108,101};
static SbString sb_k44 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k44_c};
static const uint16_t sb_k45_c[] = {97};
static SbString sb_k45 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k45_c};
static const uint16_t sb_k46_c[] = {108,101,116,116,101,114,32,49,32,111,102,32,97,112,112,108,101,32,109,117,115,116,32,98,101,32,97,112,112,108,101};
static SbString sb_k46 = {31, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k46_c};
static const uint16_t sb_k47_c[] = {108,101,116,116,101,114,32,48,32,111,102,32,97,112,112,108,101,32,109,117,115,116,32,98,101,32,101,109,112,116,121};
static SbString sb_k47 = {31, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k47_c};
static const uint16_t sb_k48_c[] = {108,101,116,116,101,114,32,45,49,32,111,102,32,97,112,112,108,101,32,109,117,115,116,32,98,101,32,101,109,112,116,121};
static SbString sb_k48 = {32, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k48_c};
static const uint16_t sb_k49_c[] = {108,101,116,116,101,114,32,57,57,57,57,32,111,102,32,97,112,112,108,101,32,109,117,115,116,32,98,101,32,101,109,112,116,121};
static SbString sb_k49 = {34, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k49_c};
static const uint16_t sb_k50_c[] = {108,101,110,103,116,104,32,111,102,32,97,112,112,108,101,32,109,117,115,116,32,98,101,32,53};
static SbString sb_k50 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k50_c};
static const uint16_t sb_k51_c[] = {108,101,110,103,116,104,32,111,102,32,101,109,112,116,121,32,115,116,114,105,110,103,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k51 = {32, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k51_c};
static const uint16_t sb_k52_c[] = {97,112,112,108,101,32,109,117,115,116,32,99,111,110,116,97,105,110,32,97};
static SbString sb_k52 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k52_c};
static const uint16_t sb_k53_c[] = {98};
static SbString sb_k53 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k53_c};
static const uint16_t sb_k54_c[] = {97,112,112,108,101,32,109,117,115,116,32,110,111,116,32,99,111,110,116,97,105,110,32,98};
static SbString sb_k54 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k54_c};
static const uint16_t sb_k55_c[] = {55357,56399};
static SbString sb_k55 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k55_c};
static const uint16_t sb_k56_c[] = {55357,56396,32,109,117,115,116,32,110,111,116,32,99,111,110,116,97,105,110,32,55357,56399};
static SbString sb_k56 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k56_c};
static const uint16_t sb_k57_c[] = {55357,56396,55357,56396};
static SbString sb_k57 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k57_c};
static const uint16_t sb_k58_c[] = {55357,56396,55357,56396,32,109,117,115,116,32,99,111,110,116,97,105,110,32,55357,56396};
static SbString sb_k58 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k58_c};
static const uint16_t sb_k59_c[] = {51,32,109,111,100,32,52,32,109,117,115,116,32,98,101,32,51};
static SbString sb_k59 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k59_c};
static const uint16_t sb_k60_c[] = {51,32,109,111,100,32,45,52,32,109,117,115,116,32,98,101,32,45,49};
static SbString sb_k60 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k60_c};
static const uint16_t sb_k61_c[] = {45,51,32,109,111,100,32,52,32,109,117,115,116,32,98,101,32,49};
static SbString sb_k61 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k61_c};
static const uint16_t sb_k62_c[] = {97,32,110,117,109,98,101,114,32,109,111,100,32,105,116,115,101,108,102,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k62 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k62_c};
static const uint16_t sb_k63_c[] = {97,32,110,117,109,98,101,114,32,109,111,100,32,105,116,39,115,32,112,111,115,105,116,105,118,101,32,105,110,118,101,114,115,101,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k63 = {44, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k63_c};
static const uint16_t sb_k64_c[] = {97,32,110,117,109,98,101,114,32,109,111,100,32,105,116,39,115,32,110,101,103,97,116,105,118,101,32,105,110,118,101,114,115,101,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k64 = {44, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k64_c};
static const uint16_t sb_k65_c[] = {78,97,78};
static SbString sb_k65 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k65_c};
static const uint16_t sb_k66_c[] = {97,110,121,32,110,117,109,98,101,114,32,109,111,100,32,48,32,109,117,115,116,32,98,101,32,78,97,78};
static SbString sb_k66 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k66_c};
static const uint16_t sb_k67_c[] = {46,53};
static SbString sb_k67 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.5, sb_k67_c};
static const uint16_t sb_k68_c[] = {109,111,100,32,49,32,109,117,115,116,32,114,101,115,117,108,116,32,105,110,32,111,110,108,121,32,100,101,99,105,109,97,108,32,112,97,114,116};
static SbString sb_k68 = {38, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k68_c};
static const uint16_t sb_k69_c[] = {51,46,51,32,109,111,100,32,49,32,109,117,115,116,32,104,97,118,101,32,102,108,111,97,116,105,110,103,32,112,111,105,110,116,32,101,114,114,111,114,115};
static SbString sb_k69 = {41, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k69_c};
static const uint16_t sb_k70_c[] = {114,111,117,110,100,105,110,103,32,48,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k70 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k70_c};
static const uint16_t sb_k71_c[] = {114,111,117,110,100,105,110,103,32,46,49,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k71 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k71_c};
static const uint16_t sb_k72_c[] = {114,111,117,110,100,105,110,103,32,46,57,32,109,117,115,116,32,98,101,32,49};
static SbString sb_k72 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k72_c};
static const uint16_t sb_k73_c[] = {114,111,117,110,100,105,110,103,32,45,46,53,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k73 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k73_c};
static const uint16_t sb_k74_c[] = {114,111,117,100,110,105,110,103,32,45,46,49,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k74 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k74_c};
static const uint16_t sb_k75_c[] = {114,111,117,100,110,105,110,103,32,45,46,53,49,32,109,117,115,116,32,98,101,32,45,49};
static SbString sb_k75 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k75_c};
static const uint16_t sb_k76_c[] = {116,114,117,101,32,109,117,115,116,32,101,113,117,97,108,32,49};
static SbString sb_k76 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k76_c};
static const uint16_t sb_k77_c[] = {102,97,108,115,101,32,109,117,115,116,32,101,113,117,97,108,32,48};
static SbString sb_k77 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k77_c};
static const uint16_t sb_k78_c[] = {109,97,116,104,32,115,104,111,117,108,100,32,115,116,97,114,116,32,98,114,101,97,107,105,110,103,32,97,102,116,101,114,32,57,48,48,55,49,57,57,50,53,52,55,52,48,57,57,49};
static SbString sb_k78 = {49, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k78_c};
static const uint16_t sb_k79_c[] = {97,98,115,111,108,117,116,101,32,118,97,108,117,101,32,111,102,32,97,32,112,111,115,105,116,105,111,110,32,110,117,109,98,101,114,32,115,104,111,117,108,100,32,98,101,32,105,116,115,101,108,102};
static SbString sb_k79 = {52, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k79_c};
static const uint16_t sb_k80_c[] = {97,98,115,111,108,117,116,101,32,118,97,108,117,101,32,111,102,32,97,32,110,101,103,97,116,105,118,101,32,110,117,109,98,101,114,32,115,104,111,117,108,100,32,98,101,32,105,116,115,32,105,110,118,101,114,115,101};
static SbString sb_k80 = {57, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k80_c};
static const uint16_t sb_k81_c[] = {102,108,111,111,114,32,111,102,32,97,32,110,117,109,98,101,114,32,115,104,111,117,108,100,32,114,111,117,110,100,32,105,116,32,100,111,119,110};
static SbString sb_k81 = {38, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k81_c};
static const uint16_t sb_k82_c[] = {99,101,105,108,105,110,103,32,111,102,32,97,32,110,117,109,98,101,114,32,115,104,111,117,108,100,32,114,111,117,110,100,32,105,116,32,117,112};
static SbString sb_k82 = {38, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k82_c};
static const uint16_t sb_k83_c[] = {115,113,114,116,32,111,102,32,52,32,109,117,115,116,32,98,101,32,50};
static SbString sb_k83 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k83_c};
static const uint16_t sb_k84_c[] = {115,113,114,116,32,111,102,32,50,32,109,117,115,116,32,98,101,32,49,46,52,49,52,50,49,51,53,54,50,51,55,51,48,57,53,49};
static SbString sb_k84 = {36, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k84_c};
static const uint16_t sb_k85_c[] = {97,115,105,110,32,111,102,32,46,53,32,109,117,115,116,32,98,101,32,114,111,117,103,104,108,121,32,51,48};
static SbString sb_k85 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k85_c};
static const uint16_t sb_k86_c[] = {108,110,32,49,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k86 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k86_c};
static const uint16_t sb_k87_c[] = {108,110,32,50,32,109,117,115,116,32,98,101,32,48,46,54,57,51,49,52,46,46,46};
static SbString sb_k87 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k87_c};
static const uint16_t sb_k88_c[] = {108,110,32,101,32,109,117,115,116,32,98,101,32,49};
static SbString sb_k88 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k88_c};
static const uint16_t sb_k89_c[] = {108,110,32,101,94,50,32,109,117,115,116,32,98,101,32,50};
static SbString sb_k89 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k89_c};
static const uint16_t sb_k90_c[] = {108,111,103,32,49,32,109,117,115,116,32,98,101,32,48};
static SbString sb_k90 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k90_c};
static const uint16_t sb_k91_c[] = {108,111,103,32,50,32,109,117,115,116,32,98,101,32,48,46,51,48,49,48,46,46,46};
static SbString sb_k91 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k91_c};
static const uint16_t sb_k92_c[] = {108,111,103,32,49,48,32,109,117,115,116,32,98,101,32,49};
static SbString sb_k92 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k92_c};
static const uint16_t sb_k93_c[] = {108,111,103,32,49,48,48,32,109,117,115,116,32,98,101,32,50};
static SbString sb_k93 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k93_c};
static const uint16_t sb_k94_c[] = {101,32,94,32,49,32,109,117,115,116,32,98,101,32,50,46,55,49,56,50,56,49,56,50,56,52,53,57,48,52,53};
static SbString sb_k94 = {31, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k94_c};
static const uint16_t sb_k95_c[] = {101,32,94,32,48,32,109,117,115,116,32,98,101,32,49};
static SbString sb_k95 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k95_c};
static const uint16_t sb_k96_c[] = {49,48,32,94,32,49,32,109,117,115,116,32,98,101,32,49,48};
static SbString sb_k96 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k96_c};
static const uint16_t sb_k97_c[] = {49,48,32,94,32,48,32,109,117,115,116,32,98,101,32,49};
static SbString sb_k97 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k97_c};
static const uint16_t sb_k98_c[] = {49,48,32,94,32,50,32,109,117,115,116,32,98,101,32,49,48,48};
static SbString sb_k98 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k98_c};
static const uint16_t sb_k99_c[] = {114,101,97,108,32,102,97,108,115,101,32,61,32,114,101,97,108,32,102,97,108,115,101};
static SbString sb_k99 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k99_c};
static const uint16_t sb_k100_c[] = {114,101,97,108,32,116,114,117,101,32,61,32,114,101,97,108,32,116,114,117,101};
static SbString sb_k100 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k100_c};
static const uint16_t sb_k101_c[] = {116,114,117,101};
static SbString sb_k101 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k101_c};
static const uint16_t sb_k102_c[] = {115,116,114,105,110,103,32,116,114,117,101,32,61,32,114,101,97,108,32,116,114,117,101};
static SbString sb_k102 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k102_c};
static const uint16_t sb_k103_c[] = {102,97,108,115,101};
static SbString sb_k103 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k103_c};
static const uint16_t sb_k104_c[] = {115,116,114,105,110,103,32,102,97,108,115,101,32,61,32,114,101,97,108,32,102,97,108,115,101};
static SbString sb_k104 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k104_c};
static const uint16_t sb_k105_c[] = {114,101,97,108,32,116,114,117,101,32,61,32,115,116,114,105,110,103,32,116,114,117,101};
static SbString sb_k105 = {23, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k105_c};
static const uint16_t sb_k106_c[] = {114,101,97,108,32,102,97,108,115,101,32,61,32,115,116,114,105,110,103,32,102,97,108,115,101};
static SbString sb_k106 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k106_c};
static const uint16_t sb_k107_c[] = {114,101,97,108,32,102,97,108,115,101,32,61,32,115,116,114,105,110,103,32,48};
static SbString sb_k107 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k107_c};
static const uint16_t sb_k108_c[] = {114,101,97,108,32,116,114,117,101,32,61,32,115,116,114,105,110,103,32,49};
static SbString sb_k108 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k108_c};
static const uint16_t sb_k109_c[] = {114,101,97,108,32,102,97,108,115,101,32,61,32,110,117,109,98,101,114,32,48};
static SbString sb_k109 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k109_c};
static const uint16_t sb_k110_c[] = {114,101,97,108,32,116,114,117,101,32,61,32,110,117,109,98,101,114,32,49};
static SbString sb_k110 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k110_c};
static const uint16_t sb_k111_c[] = {48,120};
static SbString sb_k111 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k111_c};
static const uint16_t sb_k112_c[] = {49,50,102,51};
static SbString sb_k112 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k112_c};
static const uint16_t sb_k113_c[] = {112,111,115,105,116,105,118,101,32,104,101,120};
static SbString sb_k113 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k113_c};
static const uint16_t sb_k114_c[] = {48,111};
static SbString sb_k114 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k114_c};
static const uint16_t sb_k115_c[] = {49,50,55};
static SbString sb_k115 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, 127.0, sb_k115_c};
static const uint16_t sb_k116_c[] = {112,111,115,105,116,105,118,101,32,111,99,116,97,108};
static SbString sb_k116 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k116_c};
static const uint16_t sb_k117_c[] = {48,98};
static SbString sb_k117 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k117_c};
static const uint16_t sb_k118_c[] = {49,48,49,48,49,48,49};
static SbString sb_k118 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, 1010101.0, sb_k118_c};
static const uint16_t sb_k119_c[] = {112,111,115,105,116,105,118,101,32,98,105,110,97,114,121};
static SbString sb_k119 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k119_c};
static const uint16_t sb_k120_c[] = {45,48,120};
static SbString sb_k120 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k120_c};
static const uint16_t sb_k121_c[] = {49,50,51};
static SbString sb_k121 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, 123.0, sb_k121_c};
static const uint16_t sb_k122_c[] = {110,101,103,97,116,105,118,101,32,104,101,120,32,105,115,32,48};
static SbString sb_k122 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k122_c};
static const uint16_t sb_k123_c[] = {45,48,111};
static SbString sb_k123 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k123_c};
static const uint16_t sb_k124_c[] = {110,101,103,97,116,105,118,101,32,111,99,116,97,108,32,105,115,32,48};
static SbString sb_k124 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k124_c};
static const uint16_t sb_k125_c[] = {45,48,98};
static SbString sb_k125 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k125_c};
static const uint16_t sb_k126_c[] = {49,48,49,48,49};
static SbString sb_k126 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, 10101.0, sb_k126_c};
static const uint16_t sb_k127_c[] = {110,101,103,97,116,105,118,101,32,98,105,110,97,114,121,32,105,115,32,48};
static SbString sb_k127 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k127_c};
static const uint16_t sb_k128_c[] = {115,105,110,32,53,55,46,55};
static SbString sb_k128 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k128_c};
static const uint16_t sb_k129_c[] = {115,105,110,32,48};
static SbString sb_k129 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k129_c};
static const uint16_t sb_k130_c[] = {115,105,110,32,57,48};
static SbString sb_k130 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k130_c};
static const uint16_t sb_k131_c[] = {115,105,110,32,49,56,48};
static SbString sb_k131 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k131_c};
static const uint16_t sb_k132_c[] = {115,105,110,32,50,55,48};
static SbString sb_k132 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k132_c};
static const uint16_t sb_k133_c[] = {115,105,110,32,51,54,48};
static SbString sb_k133 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k133_c};
static const uint16_t sb_k134_c[] = {115,105,110,32,52,53,48};
static SbString sb_k134 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k134_c};
static const uint16_t sb_k135_c[] = {115,105,110,32,45,57,48};
static SbString sb_k135 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k135_c};
static const uint16_t sb_k136_c[] = {115,105,110,32,45,49,56,48};
static SbString sb_k136 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k136_c};
static const uint16_t sb_k137_c[] = {115,105,110,32,45,50,55,48};
static SbString sb_k137 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k137_c};
static const uint16_t sb_k138_c[] = {115,105,110,32,45,51,54,48};
static SbString sb_k138 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k138_c};
static const uint16_t sb_k139_c[] = {115,105,110,32,45,52,53,48};
static SbString sb_k139 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k139_c};
static const uint16_t sb_k140_c[] = {99,111,115,32,53,55,46,55};
static SbString sb_k140 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k140_c};
static const uint16_t sb_k141_c[] = {99,111,115,32,48};
static SbString sb_k141 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k141_c};
static const uint16_t sb_k142_c[] = {99,111,115,32,57,48};
static SbString sb_k142 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k142_c};
static const uint16_t sb_k143_c[] = {99,111,115,32,49,56,48};
static SbString sb_k143 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k143_c};
static const uint16_t sb_k144_c[] = {99,111,115,32,50,55,48};
static SbString sb_k144 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k144_c};
static const uint16_t sb_k145_c[] = {99,111,115,32,51,54,48};
static SbString sb_k145 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k145_c};
static const uint16_t sb_k146_c[] = {99,111,115,32,52,53,48};
static SbString sb_k146 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k146_c};
static const uint16_t sb_k147_c[] = {99,111,115,32,45,57,48};
static SbString sb_k147 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k147_c};
static const uint16_t sb_k148_c[] = {99,111,115,32,45,49,56,48};
static SbString sb_k148 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k148_c};
static const uint16_t sb_k149_c[] = {99,111,115,32,45,50,55,48};
static SbString sb_k149 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k149_c};
static const uint16_t sb_k150_c[] = {99,111,115,32,45,51,54,48};
static SbString sb_k150 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k150_c};
static const uint16_t sb_k151_c[] = {99,111,115,32,45,52,53,48};
static SbString sb_k151 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k151_c};
static const uint16_t sb_k152_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k152 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k152_c};
static const uint16_t sb_k153_c[] = {109,121,32,118,97,114,105,97,98,108,101};
static SbString sb_k153 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k153_c};
static const uint16_t sb_k154_c[] = {83,116,97,103,101};
static SbString sb_k154 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k154_c};
static const uint16_t sb_k155_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k155 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k155_c};
static const uint16_t sb_k156_c[] = {83,112,114,105,116,101,49};
static SbString sb_k156 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k156_c};
static const uint16_t sb_k157_c[] = {102,111,114,107,112,104,111,114,117,115,45,111,112,101,114,97,116,111,114,115};
static SbString sb_k157 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k157_c};

static void sb_p1_0(SbTarget *self, SbValue a0_0);
static void sb_p1_1(SbTarget *self);
static void sb_p1_2(SbTarget *self, SbValue a0_0, SbValue a0_1);

static void sb_p1_0(SbTarget *self, SbValue a0_0) {
  sb_say(self, sb_str((&sb_k0)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
  sb_say(self, sb_str((&sb_k3)), false);
  sb_stop_all();
}

static void sb_p1_1(SbTarget *self) {
  sb_say(self, sb_str((&sb_k0)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k4), (&sb_k2))), false);
  sb_say(self, sb_str((&sb_k3)), false);
  sb_stop_all();
}

static void sb_p1_2(SbTarget *self, SbValue a0_0, SbValue a0_1) {
  if (!sb_to_bool(a0_0)) {
    SbValue t0 = a0_1;
    {
      sb_say(self, sb_str((&sb_k0)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
      sb_say(self, sb_str((&sb_k3)), false);
      sb_stop_all();
    }
  }
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  SbValue t0 = sb_bool(((0.1 + 0.2) == 0.30000000000000004));
  {
    if (!sb_to_bool(t0)) {
      SbValue t1 = sb_str((&sb_k5));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t2 = sb_bool(((0.2 - (-0.1)) == 0.30000000000000004));
  {
    if (!sb_to_bool(t2)) {
      SbValue t3 = sb_str((&sb_k6));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t4 = sb_bool(((0.0 - 5.0) == (-5.0)));
  {
    if (!sb_to_bool(t4)) {
      SbValue t5 = sb_str((&sb_k7));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t6 = sb_bool(((222.0 * 2.0) == 444.0));
  {
    if (!sb_to_bool(t6)) {
      SbValue t7 = sb_str((&sb_k8));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t8 = sb_bool(((222.0 / 2.0) == 111.0));
  {
    if (!sb_to_bool(t8)) {
      SbValue t9 = sb_str((&sb_k9));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t10 = sb_bool(sb_eq(sb_num((100.0 / 0.0)), sb_str((&sb_k10))));
  {
    if (!sb_to_bool(t10)) {
      SbValue t11 = sb_str((&sb_k11));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  for (int64_t i12 = 5; i12 > 0; i12--) {
    SbValue t13 = sb_bool(!(sb_random_num(1.0, 10.0, true) < 1.0));
    {
      if (!sb_to_bool(t13)) {
        SbValue t14 = sb_str((&sb_k12));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    SbValue t15 = sb_bool(!(sb_random_num(1.0, 10.0, true) > 10.0));
    {
      if (!sb_to_bool(t15)) {
        SbValue t16 = sb_str((&sb_k13));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    SbValue t17 = sb_bool((sb_random_num(1.0, 1.0, true) == 1.0));
    {
      if (!sb_to_bool(t17)) {
        SbValue t18 = sb_str((&sb_k14));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    SbValue t19 = sb_bool(!(sb_mod(sb_random_num(1.0, 2.0, false), 1.0) == 0.0));
    {
      if (!sb_to_bool(t19)) {
        SbValue t20 = sb_str((&sb_k15));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    SbValue t21 = sb_bool(!(sb_mod(sb_random_num(1.0, 2.0, false), 1.0) == 0.0));
    {
      if (!sb_to_bool(t21)) {
        SbValue t22 = sb_str((&sb_k16));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    SbValue t23 = sb_bool(!(sb_mod(sb_random_num(1.0, 2.0, false), 1.0) == 0.0));
    {
      if (!sb_to_bool(t23)) {
        SbValue t24 = sb_str((&sb_k16));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    SbValue t25 = sb_bool(!sb_eq(sb_num(sb_mod(sb_nan0(sb_random_num(1.1, 2.0, false)), 1.0)), sb_num(0.0)));
    {
      if (!sb_to_bool(t25)) {
        SbValue t26 = sb_str((&sb_k15));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    SbValue t27 = sb_bool(!sb_eq(sb_num(sb_mod(sb_nan0(sb_random_num(1.0, 2.1, false)), 1.0)), sb_num(0.0)));
    {
      if (!sb_to_bool(t27)) {
        SbValue t28 = sb_str((&sb_k15));
        {
          sb_say(self, sb_str((&sb_k0)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
          sb_say(self, sb_str((&sb_k3)), false);
          sb_stop_all();
        }
      }
    }
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
  }
  SbValue t29 = sb_bool((1.0 > 0.0));
  {
    if (!sb_to_bool(t29)) {
      SbValue t30 = sb_str((&sb_k17));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t31 = sb_bool(!(0.0 > 1.0));
  {
    if (!sb_to_bool(t31)) {
      SbValue t32 = sb_str((&sb_k18));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t33 = sb_bool((0.0 < 1.0));
  {
    if (!sb_to_bool(t33)) {
      SbValue t34 = sb_str((&sb_k19));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t35 = sb_bool(!(1.0 < 0.0));
  {
    if (!sb_to_bool(t35)) {
      SbValue t36 = sb_str((&sb_k20));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t37 = sb_bool((1.0 == 1.0));
  {
    if (!sb_to_bool(t37)) {
      SbValue t38 = sb_str((&sb_k21));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t39 = sb_bool(!sb_eq_plain(sb_str((&sb_k22)), (&sb_k23)));
  {
    if (!sb_to_bool(t39)) {
      SbValue t40 = sb_str((&sb_k24));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t41 = sb_bool(sb_eq_plain(sb_str((&sb_k22)), (&sb_k22)));
  {
    if (!sb_to_bool(t41)) {
      SbValue t42 = sb_str((&sb_k25));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t43 = sb_bool(sb_eq_plain(sb_str((&sb_str_empty)), (&sb_str_empty)));
  {
    if (!sb_to_bool(t43)) {
      SbValue t44 = sb_str((&sb_k26));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t45 = sb_bool(!sb_eq_plain(sb_str((&sb_k27)), (&sb_str_empty)));
  {
    if (!sb_to_bool(t45)) {
      SbValue t46 = sb_str((&sb_k28));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t47 = sb_bool(sb_str_eq_ci((&sb_k29), (&sb_k29)));
  {
    if (!sb_to_bool(t47)) {
      SbValue t48 = sb_str((&sb_k30));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t49 = sb_bool(!(0.30000000000000004 == 0.3));
  {
    if (!sb_to_bool(t49)) {
      SbValue t50 = sb_str((&sb_k31));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t51 = sb_bool(sb_eq(sb_str((&sb_k32)), sb_str((&sb_k33))));
  {
    if (!sb_to_bool(t51)) {
      SbValue t52 = sb_str((&sb_k34));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t53 = sb_bool(sb_eq(sb_num(0.1), sb_str((&sb_k33))));
  {
    if (!sb_to_bool(t53)) {
      SbValue t54 = sb_str((&sb_k35));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t55 = sb_bool(sb_eq(sb_num((0.0 / 0.0)), sb_num((0.0 / 0.0))));
  {
    if (!sb_to_bool(t55)) {
      SbValue t56 = sb_str((&sb_k36));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t57 = sb_bool(!false);
  {
    if (!sb_to_bool(t57)) {
      SbValue t58 = sb_str((&sb_k37));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t59 = sb_bool(!!!false);
  {
    if (!sb_to_bool(t59)) {
      SbValue t60 = sb_str((&sb_k38));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t61 = sb_bool(!!!!!!!false);
  {
    if (!sb_to_bool(t61)) {
      SbValue t62 = sb_str((&sb_k39));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t63 = sb_bool(sb_eq_plain(sb_str(sb_str_join((&sb_k40), (&sb_k41))), (&sb_k42)));
  {
    if (!sb_to_bool(t63)) {
      SbValue t64 = sb_str((&sb_k43));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t65 = sb_bool(sb_eq_plain(sb_str(sb_str_letter((&sb_k44), 1.0)), (&sb_k45)));
  {
    if (!sb_to_bool(t65)) {
      SbValue t66 = sb_str((&sb_k46));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t67 = sb_bool(sb_eq_plain(sb_str(sb_str_letter((&sb_k44), 0.0)), (&sb_str_empty)));
  {
    if (!sb_to_bool(t67)) {
      SbValue t68 = sb_str((&sb_k47));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t69 = sb_bool(sb_eq_plain(sb_str(sb_str_letter((&sb_k44), (0.0 - 1.0))), (&sb_str_empty)));
  {
    if (!sb_to_bool(t69)) {
      SbValue t70 = sb_str((&sb_k48));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t71 = sb_bool(sb_eq_plain(sb_str(sb_str_letter((&sb_k44), 9999.0)), (&sb_str_empty)));
  {
    if (!sb_to_bool(t71)) {
      SbValue t72 = sb_str((&sb_k49));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t73 = sb_bool(((double)(&sb_k44)->len == 5.0));
  {
    if (!sb_to_bool(t73)) {
      SbValue t74 = sb_str((&sb_k50));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t75 = sb_bool(((double)(&sb_str_empty)->len == 0.0));
  {
    if (!sb_to_bool(t75)) {
      SbValue t76 = sb_str((&sb_k51));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t77 = sb_bool(sb_str_contains_ci((&sb_k44), (&sb_k45)));
  {
    if (!sb_to_bool(t77)) {
      SbValue t78 = sb_str((&sb_k52));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t79 = sb_bool(!sb_str_contains_ci((&sb_k44), (&sb_k53)));
  {
    if (!sb_to_bool(t79)) {
      SbValue t80 = sb_str((&sb_k54));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t81 = sb_bool(!sb_str_contains_ci((&sb_k29), (&sb_k55)));
  {
    if (!sb_to_bool(t81)) {
      SbValue t82 = sb_str((&sb_k56));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t83 = sb_bool(sb_str_contains_ci((&sb_k57), (&sb_k29)));
  {
    if (!sb_to_bool(t83)) {
      SbValue t84 = sb_str((&sb_k58));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t85 = sb_bool((sb_mod(3.0, 4.0) == 3.0));
  {
    if (!sb_to_bool(t85)) {
      SbValue t86 = sb_str((&sb_k59));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t87 = sb_bool((sb_mod(3.0, (-4.0)) == (-1.0)));
  {
    if (!sb_to_bool(t87)) {
      SbValue t88 = sb_str((&sb_k60));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t89 = sb_bool((sb_mod((-3.0), 4.0) == 1.0));
  {
    if (!sb_to_bool(t89)) {
      SbValue t90 = sb_str((&sb_k61));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t91 = sb_bool((sb_mod(3.0, 3.0) == 0.0));
  {
    if (!sb_to_bool(t91)) {
      SbValue t92 = sb_str((&sb_k62));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t93 = sb_bool((sb_mod((-3.0), 3.0) == 0.0));
  {
    if (!sb_to_bool(t93)) {
      SbValue t94 = sb_str((&sb_k63));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t95 = sb_bool((sb_mod(3.0, (-3.0)) == 0.0));
  {
    if (!sb_to_bool(t95)) {
      SbValue t96 = sb_str((&sb_k64));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t97 = sb_bool(sb_eq_plain(sb_num(sb_mod(3.0, 0.0)), (&sb_k65)));
  {
    if (!sb_to_bool(t97)) {
      SbValue t98 = sb_str((&sb_k66));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t99 = sb_bool(sb_eq(sb_num(sb_mod(1.5, 1.0)), sb_str((&sb_k67))));
  {
    if (!sb_to_bool(t99)) {
      SbValue t100 = sb_str((&sb_k68));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t101 = sb_bool((sb_mod(3.3, 1.0) == 0.2999999999999998));
  {
    if (!sb_to_bool(t101)) {
      SbValue t102 = sb_str((&sb_k69));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t103 = sb_bool((sb_round(0.0) == 0.0));
  {
    if (!sb_to_bool(t103)) {
      SbValue t104 = sb_str((&sb_k70));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t105 = sb_bool((sb_round(0.1) == 0.0));
  {
    if (!sb_to_bool(t105)) {
      SbValue t106 = sb_str((&sb_k71));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t107 = sb_bool((sb_round(0.9) == 1.0));
  {
    if (!sb_to_bool(t107)) {
      SbValue t108 = sb_str((&sb_k72));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t109 = sb_bool((sb_round((-0.5)) == 0.0));
  {
    if (!sb_to_bool(t109)) {
      SbValue t110 = sb_str((&sb_k73));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t111 = sb_bool((sb_round((-0.1)) == 0.0));
  {
    if (!sb_to_bool(t111)) {
      SbValue t112 = sb_str((&sb_k74));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t113 = sb_bool((sb_round((-0.51)) == (-1.0)));
  {
    if (!sb_to_bool(t113)) {
      SbValue t114 = sb_str((&sb_k75));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t115 = sb_bool(sb_eq(sb_bool(!false), sb_num(1.0)));
  {
    if (!sb_to_bool(t115)) {
      SbValue t116 = sb_str((&sb_k76));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t117 = sb_bool(sb_eq(sb_bool(!!false), sb_num(0.0)));
  {
    if (!sb_to_bool(t117)) {
      SbValue t118 = sb_str((&sb_k77));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t119 = sb_bool(((9007199254740992.0 + 1.0) == 9007199254740992.0));
  {
    if (!sb_to_bool(t119)) {
      SbValue t120 = sb_str((&sb_k78));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t121 = sb_bool((fabs(5.0) == 5.0));
  {
    if (!sb_to_bool(t121)) {
      SbValue t122 = sb_str((&sb_k79));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t123 = sb_bool((fabs((-5.0)) == 5.0));
  {
    if (!sb_to_bool(t123)) {
      SbValue t124 = sb_str((&sb_k80));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t125 = sb_bool((floor(5.9) == 5.0));
  {
    if (!sb_to_bool(t125)) {
      SbValue t126 = sb_str((&sb_k81));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t127 = sb_bool((ceil(5.9) == 6.0));
  {
    if (!sb_to_bool(t127)) {
      SbValue t128 = sb_str((&sb_k82));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t129 = sb_bool((sqrt(4.0) == 2.0));
  {
    if (!sb_to_bool(t129)) {
      SbValue t130 = sb_str((&sb_k83));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t131 = sb_bool((sqrt(2.0) == 1.4142135623730951));
  {
    if (!sb_to_bool(t131)) {
      SbValue t132 = sb_str((&sb_k84));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t133 = sb_bool((sb_round(sb_nan0(((asin(0.5) * 180.0) / 3.141592653589793))) == 30.0));
  {
    if (!sb_to_bool(t133)) {
      SbValue t134 = sb_str((&sb_k85));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t135 = sb_bool((log(1.0) == 0.0));
  {
    if (!sb_to_bool(t135)) {
      SbValue t136 = sb_str((&sb_k86));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t137 = sb_bool((log(2.0) == 0.6931471805599453));
  {
    if (!sb_to_bool(t137)) {
      SbValue t138 = sb_str((&sb_k87));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t139 = sb_bool((log(2.718281828459045) == 1.0));
  {
    if (!sb_to_bool(t139)) {
      SbValue t140 = sb_str((&sb_k88));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t141 = sb_bool((log(exp(2.0)) == 2.0));
  {
    if (!sb_to_bool(t141)) {
      SbValue t142 = sb_str((&sb_k89));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t143 = sb_bool(((log(1.0) / 2.302585092994046) == 0.0));
  {
    if (!sb_to_bool(t143)) {
      SbValue t144 = sb_str((&sb_k90));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t145 = sb_bool(((log(2.0) / 2.302585092994046) == 0.30102999566398114));
  {
    if (!sb_to_bool(t145)) {
      SbValue t146 = sb_str((&sb_k91));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t147 = sb_bool(((log(10.0) / 2.302585092994046) == 1.0));
  {
    if (!sb_to_bool(t147)) {
      SbValue t148 = sb_str((&sb_k92));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t149 = sb_bool(((log(100.0) / 2.302585092994046) == 2.0));
  {
    if (!sb_to_bool(t149)) {
      SbValue t150 = sb_str((&sb_k93));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t151 = sb_bool((exp(1.0) == 2.718281828459045));
  {
    if (!sb_to_bool(t151)) {
      SbValue t152 = sb_str((&sb_k94));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t153 = sb_bool((exp(0.0) == 1.0));
  {
    if (!sb_to_bool(t153)) {
      SbValue t154 = sb_str((&sb_k95));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t155 = sb_bool((pow(10.0, 1.0) == 10.0));
  {
    if (!sb_to_bool(t155)) {
      SbValue t156 = sb_str((&sb_k96));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t157 = sb_bool((pow(10.0, 0.0) == 1.0));
  {
    if (!sb_to_bool(t157)) {
      SbValue t158 = sb_str((&sb_k97));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t159 = sb_bool((pow(10.0, 2.0) == 100.0));
  {
    if (!sb_to_bool(t159)) {
      SbValue t160 = sb_str((&sb_k98));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t161 = sb_bool(sb_eq(sb_bool(sb_eq_plain(sb_num(50.0), (&sb_str_empty))), sb_bool(sb_eq_plain(sb_num(50.0), (&sb_str_empty)))));
  {
    if (!sb_to_bool(t161)) {
      SbValue t162 = sb_str((&sb_k99));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t163 = sb_bool(sb_eq(sb_bool(sb_eq_plain(sb_str((&sb_str_empty)), (&sb_str_empty))), sb_bool(sb_eq_plain(sb_str((&sb_str_empty)), (&sb_str_empty)))));
  {
    if (!sb_to_bool(t163)) {
      SbValue t164 = sb_str((&sb_k100));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t165 = sb_bool(sb_eq_plain(sb_bool(sb_eq_plain(sb_str((&sb_str_empty)), (&sb_str_empty))), (&sb_k101)));
  {
    if (!sb_to_bool(t165)) {
      SbValue t166 = sb_str((&sb_k102));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t167 = sb_bool(sb_eq_plain(sb_bool(sb_eq_plain(sb_num(50.0), (&sb_str_empty))), (&sb_k103)));
  {
    if (!sb_to_bool(t167)) {
      SbValue t168 = sb_str((&sb_k104));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t169 = sb_bool(sb_eq_plain(sb_bool(sb_eq_plain(sb_str((&sb_str_empty)), (&sb_str_empty))), (&sb_k101)));
  {
    if (!sb_to_bool(t169)) {
      SbValue t170 = sb_str((&sb_k105));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t171 = sb_bool(sb_eq_plain(sb_bool(sb_eq_plain(sb_num(50.0), (&sb_str_empty))), (&sb_k103)));
  {
    if (!sb_to_bool(t171)) {
      SbValue t172 = sb_str((&sb_k106));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t173 = sb_bool(sb_eq(sb_bool((0.0 == 1.0)), sb_num(0.0)));
  {
    if (!sb_to_bool(t173)) {
      SbValue t174 = sb_str((&sb_k107));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t175 = sb_bool(sb_eq(sb_bool((0.0 == 0.0)), sb_num(1.0)));
  {
    if (!sb_to_bool(t175)) {
      SbValue t176 = sb_str((&sb_k108));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t177 = sb_bool(sb_eq(sb_bool((0.0 == 1.0)), sb_num((0.0 + 0.0))));
  {
    if (!sb_to_bool(t177)) {
      SbValue t178 = sb_str((&sb_k109));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t179 = sb_bool(sb_eq(sb_bool((0.0 == 0.0)), sb_num((1.0 + 0.0))));
  {
    if (!sb_to_bool(t179)) {
      SbValue t180 = sb_str((&sb_k110));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t181 = sb_bool(((sb_str_to_num(sb_str_join((&sb_k111), (&sb_k112))) + 0.0) == 4851.0));
  {
    if (!sb_to_bool(t181)) {
      SbValue t182 = sb_str((&sb_k113));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t183 = sb_bool(((sb_str_to_num(sb_str_join((&sb_k114), (&sb_k115))) + 0.0) == 87.0));
  {
    if (!sb_to_bool(t183)) {
      SbValue t184 = sb_str((&sb_k116));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t185 = sb_bool(((sb_str_to_num(sb_str_join((&sb_k117), (&sb_k118))) + 0.0) == 85.0));
  {
    if (!sb_to_bool(t185)) {
      SbValue t186 = sb_str((&sb_k119));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t187 = sb_bool(((sb_str_to_num(sb_str_join((&sb_k120), (&sb_k121))) + 0.0) == 0.0));
  {
    if (!sb_to_bool(t187)) {
      SbValue t188 = sb_str((&sb_k122));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t189 = sb_bool(((sb_str_to_num(sb_str_join((&sb_k123), (&sb_k121))) + 0.0) == 0.0));
  {
    if (!sb_to_bool(t189)) {
      SbValue t190 = sb_str((&sb_k124));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t191 = sb_bool(((sb_str_to_num(sb_str_join((&sb_k125), (&sb_k126))) + 0.0) == 0.0));
  {
    if (!sb_to_bool(t191)) {
      SbValue t192 = sb_str((&sb_k127));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t193 = sb_bool((sb_sin(57.7) == 0.8452618332));
  {
    if (!sb_to_bool(t193)) {
      SbValue t194 = sb_str((&sb_k128));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t195 = sb_bool((sb_sin(0.0) == 0.0));
  {
    if (!sb_to_bool(t195)) {
      SbValue t196 = sb_str((&sb_k129));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t197 = sb_bool((sb_sin(90.0) == 1.0));
  {
    if (!sb_to_bool(t197)) {
      SbValue t198 = sb_str((&sb_k130));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t199 = sb_bool((sb_sin(180.0) == 0.0));
  {
    if (!sb_to_bool(t199)) {
      SbValue t200 = sb_str((&sb_k131));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t201 = sb_bool((sb_sin(270.0) == (-1.0)));
  {
    if (!sb_to_bool(t201)) {
      SbValue t202 = sb_str((&sb_k132));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t203 = sb_bool((sb_sin(360.0) == 0.0));
  {
    if (!sb_to_bool(t203)) {
      SbValue t204 = sb_str((&sb_k133));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t205 = sb_bool((sb_sin(450.0) == 1.0));
  {
    if (!sb_to_bool(t205)) {
      SbValue t206 = sb_str((&sb_k134));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t207 = sb_bool((sb_sin((-90.0)) == (-1.0)));
  {
    if (!sb_to_bool(t207)) {
      SbValue t208 = sb_str((&sb_k135));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t209 = sb_bool((sb_sin((-180.0)) == 0.0));
  {
    if (!sb_to_bool(t209)) {
      SbValue t210 = sb_str((&sb_k136));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t211 = sb_bool((sb_sin((-270.0)) == 1.0));
  {
    if (!sb_to_bool(t211)) {
      SbValue t212 = sb_str((&sb_k137));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t213 = sb_bool((sb_sin((-360.0)) == 0.0));
  {
    if (!sb_to_bool(t213)) {
      SbValue t214 = sb_str((&sb_k138));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t215 = sb_bool((sb_sin((-450.0)) == (-1.0)));
  {
    if (!sb_to_bool(t215)) {
      SbValue t216 = sb_str((&sb_k139));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t217 = sb_bool((sb_cos(57.7) == 0.5343523494));
  {
    if (!sb_to_bool(t217)) {
      SbValue t218 = sb_str((&sb_k140));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t219 = sb_bool((sb_cos(0.0) == 1.0));
  {
    if (!sb_to_bool(t219)) {
      SbValue t220 = sb_str((&sb_k141));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t221 = sb_bool((sb_cos(90.0) == 0.0));
  {
    if (!sb_to_bool(t221)) {
      SbValue t222 = sb_str((&sb_k142));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t223 = sb_bool((sb_cos(180.0) == (-1.0)));
  {
    if (!sb_to_bool(t223)) {
      SbValue t224 = sb_str((&sb_k143));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t225 = sb_bool((sb_cos(270.0) == 0.0));
  {
    if (!sb_to_bool(t225)) {
      SbValue t226 = sb_str((&sb_k144));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t227 = sb_bool((sb_cos(360.0) == 1.0));
  {
    if (!sb_to_bool(t227)) {
      SbValue t228 = sb_str((&sb_k145));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t229 = sb_bool((sb_cos(450.0) == 0.0));
  {
    if (!sb_to_bool(t229)) {
      SbValue t230 = sb_str((&sb_k146));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t231 = sb_bool((sb_cos((-90.0)) == 0.0));
  {
    if (!sb_to_bool(t231)) {
      SbValue t232 = sb_str((&sb_k147));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t233 = sb_bool((sb_cos((-180.0)) == (-1.0)));
  {
    if (!sb_to_bool(t233)) {
      SbValue t234 = sb_str((&sb_k148));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t235 = sb_bool((sb_cos((-270.0)) == 0.0));
  {
    if (!sb_to_bool(t235)) {
      SbValue t236 = sb_str((&sb_k149));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t237 = sb_bool((sb_cos((-360.0)) == 1.0));
  {
    if (!sb_to_bool(t237)) {
      SbValue t238 = sb_str((&sb_k150));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  SbValue t239 = sb_bool((sb_cos((-450.0)) == 0.0));
  {
    if (!sb_to_bool(t239)) {
      SbValue t240 = sb_str((&sb_k151));
      {
        sb_say(self, sb_str((&sb_k0)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k1), (&sb_k2))), false);
        sb_say(self, sb_str((&sb_k3)), false);
        sb_stop_all();
      }
    }
  }
  {
    sb_say(self, sb_str((&sb_k0)), false);
    sb_say(self, sb_str(sb_str_join((&sb_k4), (&sb_k2))), false);
    sb_say(self, sb_str((&sb_k3)), false);
    sb_stop_all();
  }
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k152), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k153), {0.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k154),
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
  {(&sb_k155), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k156),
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
static const SbMonitorInfo sb_monitors[1];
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
  .monitor_count = 0,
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
  .title = (&sb_k157),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
