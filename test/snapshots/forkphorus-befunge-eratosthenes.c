#include "sb.h"

static SbValue sb_v0[9];
static SbList sb_l0[10];
static SbValue sb_v1[1];
static SbList sb_l1[1];
static SbValue sb_v2[4];
static SbList sb_l2[1];

static const uint16_t sb_k0_c[] = {69,82,82,79,82,58,32,85,110,107,111,119,110,32,100,105,114,101,99,116,105,111,110,32,40};
static SbString sb_k0 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {41};
static SbString sb_k1 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {62};
static SbString sb_k2 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {60};
static SbString sb_k3 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {94};
static SbString sb_k4 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {118};
static SbString sb_k5 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {63};
static SbString sb_k6 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {64};
static SbString sb_k7 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {115,104,111,117,108,100,32,111,117,116,112,117,116,32,50,50,32,105,116,101,109,115};
static SbString sb_k8 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {112,108,97,110,32,49};
static SbString sb_k9 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {102,97,105,108,32};
static SbString sb_k10 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {48};
static SbString sb_k11 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.0, sb_k11_c};
static const uint16_t sb_k12_c[] = {101,110,100};
static SbString sb_k12 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {105,116,101,109,32};
static SbString sb_k13 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {32,115,104,111,117,108,100,32,109,97,116,99,104,32,101,120,112,101,99,116,101,100,32,111,117,116,112,117,116};
static SbString sb_k14 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {32,115,101,99,111,110,100,115};
static SbString sb_k15 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {112,97,115,115,32};
static SbString sb_k16 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {43};
static SbString sb_k17 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {108,97,115,116};
static SbString sb_k18 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {45};
static SbString sb_k19 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {42};
static SbString sb_k20 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {47};
static SbString sb_k21 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {37};
static SbString sb_k22 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {33};
static SbString sb_k23 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {96};
static SbString sb_k24 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {95};
static SbString sb_k25 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {124};
static SbString sb_k26 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {34};
static SbString sb_k27 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {58};
static SbString sb_k28 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {92};
static SbString sb_k29 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {36};
static SbString sb_k30 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {46};
static SbString sb_k31 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {44};
static SbString sb_k32 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k32_c};
static const uint16_t sb_k33_c[] = {100,105,100,32,110,111,116,32,101,120,112,101,99,116,32,97,115,99,105,105,32,111,117,116,112,117,116,58,32};
static SbString sb_k33 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k33_c};
static const uint16_t sb_k34_c[] = {35};
static SbString sb_k34 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {103};
static SbString sb_k35 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};
static const uint16_t sb_k36_c[] = {112};
static SbString sb_k36 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k36_c};
static const uint16_t sb_k37_c[] = {32};
static SbString sb_k37 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, 0.0, sb_k37_c};
static const uint16_t sb_k38_c[] = {38};
static SbString sb_k38 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k38_c};
static const uint16_t sb_k39_c[] = {117,110,101,120,112,101,99,116,101,100,32,97,115,107,32,102,111,114,32,105,110,116,101,103,101,114,32,105,110,112,117,116};
static SbString sb_k39 = {32, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k39_c};
static const uint16_t sb_k40_c[] = {126};
static SbString sb_k40 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k40_c};
static const uint16_t sb_k41_c[] = {117,110,101,120,112,101,99,116,101,100,32,97,115,107,32,102,111,114,32,97,115,99,105,105,32,105,110,112,117,116};
static SbString sb_k41 = {30, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k41_c};
static const uint16_t sb_k42_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k42 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k42_c};
static const uint16_t sb_k43_c[] = {105};
static SbString sb_k43 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k43_c};
static const uint16_t sb_k44_c[] = {112,120};
static SbString sb_k44 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k44_c};
static const uint16_t sb_k45_c[] = {112,121};
static SbString sb_k45 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k45_c};
static const uint16_t sb_k46_c[] = {100,105,114,101,99,116,105,111,110};
static SbString sb_k46 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k46_c};
static const uint16_t sb_k47_c[] = {99,104,97,114};
static SbString sb_k47 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k47_c};
static const uint16_t sb_k48_c[] = {114,101,115,117,108,116};
static SbString sb_k48 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k48_c};
static const uint16_t sb_k49_c[] = {109,97,120,32,108,101,110,103,116,104};
static SbString sb_k49 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k49_c};
static const uint16_t sb_k50_c[] = {116,101,109,112,49};
static SbString sb_k50 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k50_c};
static const uint16_t sb_k51_c[] = {116,101,109,112,50};
static SbString sb_k51 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k51_c};
static const uint16_t sb_k52_c[] = {105,110,112,117,116};
static SbString sb_k52 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k52_c};
static const uint16_t sb_k53_c[] = {50,62,58,51,103,34,32,34,45,33,118,92,32,32,103,51,48,32,32,32,32,32,32,32,32,32,32,60};
static SbString sb_k53 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k53_c};
static const uint16_t sb_k54_c[] = {32,124,33,96,34,79,34,58,43,49,95,58,46,58,48,51,112,62,48,51,103,43,58,34,79,34,96,124};
static SbString sb_k54 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k54_c};
static const uint16_t sb_k55_c[] = {32,64,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,94,32,32,112,51,92,34,32,34,58,60};
static SbString sb_k55 = {28, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k55_c};
static const uint16_t sb_k56_c[] = {50,32,50,51,52,53,54,55,56,57,48,49,50,51,52,53,54,55,56,57,48,49,50,51,52,53,54,55,56,57,48,49,50,51,52,53,54,55,56,57,48,49,50,51,52,53,54,55,56,57,48,49,50,51,52,53,54,55,56,57,48,49,50,51,52,53,54,55,56,57,48,49,50,51,52,53,54,55,56,57};
static SbString sb_k56 = {80, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k56_c};
static const uint16_t sb_k57_c[] = {109,101,109};
static SbString sb_k57 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k57_c};
static const uint16_t sb_k58_c[] = {80};
static SbString sb_k58 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k58_c};
static const uint16_t sb_k59_c[] = {79,32,50,51,32,53,32,55,32,32,32,49,32,51,32,32,32,55,32,57,32,32,32,51,32,32,32,32,32,57,32,49,32,32,32,32,32,55,32,32,32,49,32,51,32,32,32,55,32,32,32,32,32,51,32,32,32,32,32,57,32,49,32,32,32,32,32,55,32,32,32,49,32,51,32,32,32,32,32,57};
static SbString sb_k59 = {80, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k59_c};
static const uint16_t sb_k60_c[] = {112,111,112};
static SbString sb_k60 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k60_c};
static const uint16_t sb_k61_c[] = {97,115,99,105,105};
static SbString sb_k61 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k61_c};
static const uint16_t sb_k62_c[] = {78,85,76};
static SbString sb_k62 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k62_c};
static const uint16_t sb_k63_c[] = {83,79,72};
static SbString sb_k63 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k63_c};
static const uint16_t sb_k64_c[] = {83,84,88};
static SbString sb_k64 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k64_c};
static const uint16_t sb_k65_c[] = {69,84,88};
static SbString sb_k65 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k65_c};
static const uint16_t sb_k66_c[] = {69,79,84};
static SbString sb_k66 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k66_c};
static const uint16_t sb_k67_c[] = {69,78,81};
static SbString sb_k67 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k67_c};
static const uint16_t sb_k68_c[] = {65,67,75};
static SbString sb_k68 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k68_c};
static const uint16_t sb_k69_c[] = {66,69,76};
static SbString sb_k69 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k69_c};
static const uint16_t sb_k70_c[] = {66,83};
static SbString sb_k70 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k70_c};
static const uint16_t sb_k71_c[] = {84,65,66};
static SbString sb_k71 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k71_c};
static const uint16_t sb_k72_c[] = {76,70};
static SbString sb_k72 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k72_c};
static const uint16_t sb_k73_c[] = {86,84};
static SbString sb_k73 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k73_c};
static const uint16_t sb_k74_c[] = {70,70};
static SbString sb_k74 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k74_c};
static const uint16_t sb_k75_c[] = {67,82};
static SbString sb_k75 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k75_c};
static const uint16_t sb_k76_c[] = {83,79};
static SbString sb_k76 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k76_c};
static const uint16_t sb_k77_c[] = {83,73};
static SbString sb_k77 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k77_c};
static const uint16_t sb_k78_c[] = {68,76,69};
static SbString sb_k78 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k78_c};
static const uint16_t sb_k79_c[] = {68,67,49};
static SbString sb_k79 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k79_c};
static const uint16_t sb_k80_c[] = {68,67,50};
static SbString sb_k80 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k80_c};
static const uint16_t sb_k81_c[] = {68,67,51};
static SbString sb_k81 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k81_c};
static const uint16_t sb_k82_c[] = {68,67,52};
static SbString sb_k82 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k82_c};
static const uint16_t sb_k83_c[] = {78,65,75};
static SbString sb_k83 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k83_c};
static const uint16_t sb_k84_c[] = {83,89,78};
static SbString sb_k84 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k84_c};
static const uint16_t sb_k85_c[] = {69,84,66};
static SbString sb_k85 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k85_c};
static const uint16_t sb_k86_c[] = {67,65,78};
static SbString sb_k86 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k86_c};
static const uint16_t sb_k87_c[] = {69,77};
static SbString sb_k87 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k87_c};
static const uint16_t sb_k88_c[] = {83,85,66};
static SbString sb_k88 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k88_c};
static const uint16_t sb_k89_c[] = {69,83,67};
static SbString sb_k89 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k89_c};
static const uint16_t sb_k90_c[] = {70,83};
static SbString sb_k90 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k90_c};
static const uint16_t sb_k91_c[] = {71,83};
static SbString sb_k91 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k91_c};
static const uint16_t sb_k92_c[] = {82,83};
static SbString sb_k92 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k92_c};
static const uint16_t sb_k93_c[] = {85,83};
static SbString sb_k93 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k93_c};
static const uint16_t sb_k94_c[] = {39};
static SbString sb_k94 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k94_c};
static const uint16_t sb_k95_c[] = {40};
static SbString sb_k95 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k95_c};
static const uint16_t sb_k96_c[] = {59};
static SbString sb_k96 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k96_c};
static const uint16_t sb_k97_c[] = {61};
static SbString sb_k97 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k97_c};
static const uint16_t sb_k98_c[] = {65};
static SbString sb_k98 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k98_c};
static const uint16_t sb_k99_c[] = {66};
static SbString sb_k99 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k99_c};
static const uint16_t sb_k100_c[] = {67};
static SbString sb_k100 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k100_c};
static const uint16_t sb_k101_c[] = {68};
static SbString sb_k101 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k101_c};
static const uint16_t sb_k102_c[] = {69};
static SbString sb_k102 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k102_c};
static const uint16_t sb_k103_c[] = {70};
static SbString sb_k103 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k103_c};
static const uint16_t sb_k104_c[] = {71};
static SbString sb_k104 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k104_c};
static const uint16_t sb_k105_c[] = {72};
static SbString sb_k105 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k105_c};
static const uint16_t sb_k106_c[] = {73};
static SbString sb_k106 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k106_c};
static const uint16_t sb_k107_c[] = {74};
static SbString sb_k107 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k107_c};
static const uint16_t sb_k108_c[] = {75};
static SbString sb_k108 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k108_c};
static const uint16_t sb_k109_c[] = {76};
static SbString sb_k109 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k109_c};
static const uint16_t sb_k110_c[] = {77};
static SbString sb_k110 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k110_c};
static const uint16_t sb_k111_c[] = {78};
static SbString sb_k111 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k111_c};
static const uint16_t sb_k112_c[] = {79};
static SbString sb_k112 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k112_c};
static const uint16_t sb_k113_c[] = {81};
static SbString sb_k113 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k113_c};
static const uint16_t sb_k114_c[] = {82};
static SbString sb_k114 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k114_c};
static const uint16_t sb_k115_c[] = {83};
static SbString sb_k115 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k115_c};
static const uint16_t sb_k116_c[] = {84};
static SbString sb_k116 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k116_c};
static const uint16_t sb_k117_c[] = {85};
static SbString sb_k117 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k117_c};
static const uint16_t sb_k118_c[] = {86};
static SbString sb_k118 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k118_c};
static const uint16_t sb_k119_c[] = {87};
static SbString sb_k119 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k119_c};
static const uint16_t sb_k120_c[] = {88};
static SbString sb_k120 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k120_c};
static const uint16_t sb_k121_c[] = {89};
static SbString sb_k121 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k121_c};
static const uint16_t sb_k122_c[] = {90};
static SbString sb_k122 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k122_c};
static const uint16_t sb_k123_c[] = {91};
static SbString sb_k123 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k123_c};
static const uint16_t sb_k124_c[] = {93};
static SbString sb_k124 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k124_c};
static const uint16_t sb_k125_c[] = {97};
static SbString sb_k125 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k125_c};
static const uint16_t sb_k126_c[] = {98};
static SbString sb_k126 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k126_c};
static const uint16_t sb_k127_c[] = {99};
static SbString sb_k127 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k127_c};
static const uint16_t sb_k128_c[] = {100};
static SbString sb_k128 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k128_c};
static const uint16_t sb_k129_c[] = {101};
static SbString sb_k129 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k129_c};
static const uint16_t sb_k130_c[] = {102};
static SbString sb_k130 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k130_c};
static const uint16_t sb_k131_c[] = {104};
static SbString sb_k131 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k131_c};
static const uint16_t sb_k132_c[] = {106};
static SbString sb_k132 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k132_c};
static const uint16_t sb_k133_c[] = {107};
static SbString sb_k133 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k133_c};
static const uint16_t sb_k134_c[] = {108};
static SbString sb_k134 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k134_c};
static const uint16_t sb_k135_c[] = {109};
static SbString sb_k135 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k135_c};
static const uint16_t sb_k136_c[] = {110};
static SbString sb_k136 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k136_c};
static const uint16_t sb_k137_c[] = {111};
static SbString sb_k137 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k137_c};
static const uint16_t sb_k138_c[] = {113};
static SbString sb_k138 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k138_c};
static const uint16_t sb_k139_c[] = {114};
static SbString sb_k139 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k139_c};
static const uint16_t sb_k140_c[] = {115};
static SbString sb_k140 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k140_c};
static const uint16_t sb_k141_c[] = {116};
static SbString sb_k141 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k141_c};
static const uint16_t sb_k142_c[] = {117};
static SbString sb_k142 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k142_c};
static const uint16_t sb_k143_c[] = {119};
static SbString sb_k143 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k143_c};
static const uint16_t sb_k144_c[] = {120};
static SbString sb_k144 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k144_c};
static const uint16_t sb_k145_c[] = {121};
static SbString sb_k145 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k145_c};
static const uint16_t sb_k146_c[] = {122};
static SbString sb_k146 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k146_c};
static const uint16_t sb_k147_c[] = {123};
static SbString sb_k147 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k147_c};
static const uint16_t sb_k148_c[] = {125};
static SbString sb_k148 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k148_c};
static const uint16_t sb_k149_c[] = {127};
static SbString sb_k149 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k149_c};
static const uint16_t sb_k150_c[] = {110,117,109,98,101,114,115};
static SbString sb_k150 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k150_c};
static const uint16_t sb_k151_c[] = {97,115,99,105,105,50};
static SbString sb_k151 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k151_c};
static const uint16_t sb_k152_c[] = {8709};
static SbString sb_k152 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k152_c};
static const uint16_t sb_k153_c[] = {163};
static SbString sb_k153 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k153_c};
static const uint16_t sb_k154_c[] = {8364};
static SbString sb_k154 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k154_c};
static const uint16_t sb_k155_c[] = {165};
static SbString sb_k155 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k155_c};
static const uint16_t sb_k156_c[] = {402};
static SbString sb_k156 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k156_c};
static const uint16_t sb_k157_c[] = {164};
static SbString sb_k157 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k157_c};
static const uint16_t sb_k158_c[] = {169};
static SbString sb_k158 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k158_c};
static const uint16_t sb_k159_c[] = {174};
static SbString sb_k159 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k159_c};
static const uint16_t sb_k160_c[] = {8482};
static SbString sb_k160 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k160_c};
static const uint16_t sb_k161_c[] = {162};
static SbString sb_k161 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k161_c};
static const uint16_t sb_k162_c[] = {8226};
static SbString sb_k162 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k162_c};
static const uint16_t sb_k163_c[] = {167};
static SbString sb_k163 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k163_c};
static const uint16_t sb_k164_c[] = {8211};
static SbString sb_k164 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k164_c};
static const uint16_t sb_k165_c[] = {8212};
static SbString sb_k165 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k165_c};
static const uint16_t sb_k166_c[] = {182};
static SbString sb_k166 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k166_c};
static const uint16_t sb_k167_c[] = {199};
static SbString sb_k167 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k167_c};
static const uint16_t sb_k168_c[] = {231};
static SbString sb_k168 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k168_c};
static const uint16_t sb_k169_c[] = {171};
static SbString sb_k169 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k169_c};
static const uint16_t sb_k170_c[] = {187};
static SbString sb_k170 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k170_c};
static const uint16_t sb_k171_c[] = {192};
static SbString sb_k171 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k171_c};
static const uint16_t sb_k172_c[] = {339};
static SbString sb_k172 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k172_c};
static const uint16_t sb_k173_c[] = {191};
static SbString sb_k173 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k173_c};
static const uint16_t sb_k174_c[] = {161};
static SbString sb_k174 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k174_c};
static const uint16_t sb_k175_c[] = {200};
static SbString sb_k175 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k175_c};
static const uint16_t sb_k176_c[] = {204};
static SbString sb_k176 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k176_c};
static const uint16_t sb_k177_c[] = {210};
static SbString sb_k177 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k177_c};
static const uint16_t sb_k178_c[] = {217};
static SbString sb_k178 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k178_c};
static const uint16_t sb_k179_c[] = {221};
static SbString sb_k179 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k179_c};
static const uint16_t sb_k180_c[] = {9580};
static SbString sb_k180 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k180_c};
static const uint16_t sb_k181_c[] = {178};
static SbString sb_k181 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k181_c};
static const uint16_t sb_k182_c[] = {179};
static SbString sb_k182 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k182_c};
static const uint16_t sb_k183_c[] = {185};
static SbString sb_k183 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k183_c};
static const uint16_t sb_k184_c[] = {188};
static SbString sb_k184 = {1, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k184_c};
static const uint16_t sb_k185_c[] = {99,111,115,116,117,109,101,115};
static SbString sb_k185 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k185_c};
static const uint16_t sb_k186_c[] = {105,110,116,32,111,117,116,112,117,116};
static SbString sb_k186 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k186_c};
static const uint16_t sb_k187_c[] = {101,120,112,101,99,116,101,100,32,105,110,116,32,111,117,116,112,117,116};
static SbString sb_k187 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k187_c};
static const uint16_t sb_k188_c[] = {83,116,97,103,101};
static SbString sb_k188 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k188_c};
static const uint16_t sb_k189_c[] = {83,112,114,105,116,101,49};
static SbString sb_k189 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k189_c};
static const uint16_t sb_k190_c[] = {82,73,71,72,84};
static SbString sb_k190 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k190_c};
static const uint16_t sb_k191_c[] = {76,69,70,84};
static SbString sb_k191 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k191_c};
static const uint16_t sb_k192_c[] = {68,79,87,78};
static SbString sb_k192 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k192_c};
static const uint16_t sb_k193_c[] = {85,80};
static SbString sb_k193 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k193_c};
static const uint16_t sb_k194_c[] = {100,105,114,101,99,116,105,111,110,115};
static SbString sb_k194 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k194_c};
static const uint16_t sb_k195_c[] = {100,105,114,101,99,116,105,111,110,115,58,32,82,73,71,72,84};
static SbString sb_k195 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k195_c};
static const uint16_t sb_k196_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k196 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k196_c};
static const uint16_t sb_k197_c[] = {100,105,114,101,99,116,105,111,110,115,58,32,76,69,70,84};
static SbString sb_k197 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k197_c};
static const uint16_t sb_k198_c[] = {100,105,114,101,99,116,105,111,110,115,58,32,68,79,87,78};
static SbString sb_k198 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k198_c};
static const uint16_t sb_k199_c[] = {100,105,114,101,99,116,105,111,110,115,58,32,85,80};
static SbString sb_k199 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k199_c};
static const uint16_t sb_k200_c[] = {108,111,111,107,115,95,115,105,122,101};
static SbString sb_k200 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k200_c};
static const uint16_t sb_k201_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k201 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k201_c};
static const uint16_t sb_k202_c[] = {102,111,114,107,112,104,111,114,117,115,45,98,101,102,117,110,103,101,45,101,114,97,116,111,115,116,104,101,110,101,115};
static SbString sb_k202 = {31, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k202_c};

static void sb_p1_0w(SbTarget *self);
static void sb_p1_1w(SbTarget *self);
static void sb_p1_2(SbTarget *self);
static void sb_p1_3w(SbTarget *self, SbValue a0_0);
static void sb_p1_4(SbTarget *self, SbValue a0_0);
static void sb_p1_5(SbTarget *self, SbValue a0_0);
static void sb_p1_6(SbTarget *self, SbValue a0_0);
static void sb_p1_7w(SbTarget *self, SbValue a0_0, SbValue a0_1, SbValue a0_2);
static void sb_p1_8(SbTarget *self);
static void sb_p1_9(SbTarget *self);
static void sb_p1_10(SbTarget *self, double a0_0);
static void sb_p1_11(SbTarget *self, SbValue a0_0);
static void sb_p1_12(SbTarget *self, SbValue a0_0);
static void sb_p1_13(SbTarget *self);
static void sb_p1_14(SbTarget *self, SbValue a0_0, SbValue a0_1);

static void sb_p1_0w(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[0].d;
  sb_list_clear((&sb_l0[2]));
  v0 = 0.0;
  for (int64_t i0 = sb_repeat_count((double)(&sb_l0[0])->len); i0 > 0; i0--) {
    v0 += 1.0;
    sb_list_push((&sb_l0[2]), sb_list_get((&sb_l0[0]), v0));
    if (sb_warp_busy(laps)) {
      sb_v0[0].d = v0;
      sb_warp_stuck();
      v0 = sb_v0[0].d;
    }
  }
  sb_v0[0].d = v0;
}

static void sb_p1_1w(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  double v1;
  v0 = sb_v0[0].d;
  v1 = sb_v0[6].d;
  v1 = 0.0;
  v0 = 0.0;
  for (int64_t i0 = sb_repeat_count((double)(&sb_l0[0])->len); i0 > 0; i0--) {
    v0 += 1.0;
    if (((double)sb_to_str(sb_list_get((&sb_l0[0]), v0))->len > v1)) {
      v1 = (double)sb_to_str(sb_list_get((&sb_l0[0]), v0))->len;
    }
    if (sb_warp_busy(laps)) {
      sb_v0[0].d = v0;
      sb_v0[6].d = v1;
      sb_warp_stuck();
      v0 = sb_v0[0].d;
      v1 = sb_v0[6].d;
    }
  }
  sb_v0[0].d = v0;
  sb_v0[6].d = v1;
}

static void sb_p1_2(SbTarget *self) {
  if ((sb_v0[3].d == sb_v2[0].d)) {
    sb_v0[1].d += 1.0;
  } else {
    if ((sb_v0[3].d == sb_v2[1].d)) {
      sb_v0[1].d += (-1.0);
    } else {
      if ((sb_v0[3].d == sb_v2[3].d)) {
        sb_v0[2].d += (-1.0);
      } else {
        if ((sb_v0[3].d == sb_v2[2].d)) {
          sb_v0[2].d += 1.0;
        } else {
          sb_ask(self, sb_str(sb_str_join((&sb_k0), sb_str_join(sb_num_to_str(sb_v0[3].d), (&sb_k1)))), false);
          sb_stop_all();
        }
      }
    }
  }
  if ((sb_v0[2].d > (double)(&sb_l0[2])->len)) {
    sb_v0[2].d = 1.0;
  }
  if ((sb_v0[2].d < 0.0)) {
    sb_v0[2].d = (double)(&sb_l0[2])->len;
  }
  if ((sb_v0[1].d > sb_v0[6].d)) {
    sb_v0[1].d = 1.0;
  }
  if ((sb_v0[1].d < 0.0)) {
    sb_v0[1].d = sb_v0[6].d;
  }
}

static void sb_p1_3w(SbTarget *self, SbValue a0_0) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[0].d;
  v1 = sb_v0[5];
  if (sb_list_contains((&sb_l0[7]), a0_0)) {
    sb_set_costume(self, a0_0);
    if ((sb_costume_number(self) > 26.0)) {
      v1 = sb_num((sb_costume_number(self) + 38.0));
    } else {
      v1 = sb_num((sb_costume_number(self) + 96.0));
    }
  } else {
    v0 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)(&sb_l0[4])->len); i0 > 0; i0--) {
      v0 += 1.0;
      if (sb_eq(sb_list_get((&sb_l0[4]), v0), a0_0)) {
        v1 = sb_num((v0 - 1.0));
        sb_v0[0].d = v0;
        sb_v0[5] = v1;
        return;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[0].d = v0;
        sb_v0[5] = v1;
        sb_warp_stuck();
        v0 = sb_v0[0].d;
        v1 = sb_v0[5];
      }
    }
    v1 = sb_num((-1.0));
  }
  sb_v0[0].d = v0;
  sb_v0[5] = v1;
}

static void sb_p1_4(SbTarget *self, SbValue a0_0) {
  if (sb_to_bool(a0_0)) {
    {
      sb_list_push((&sb_l0[1]), sb_num(1.0));
    }
  } else {
    {
      sb_list_push((&sb_l0[1]), sb_num(0.0));
    }
  }
}

static void sb_p1_5(SbTarget *self, SbValue a0_0) {
  sb_list_push((&sb_l0[1]), a0_0);
}

static void sb_p1_6(SbTarget *self, SbValue a0_0) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[0].d;
  v1 = sb_v0[5];
  if (sb_list_contains((&sb_l0[7]), a0_0)) {
    sb_set_costume(self, a0_0);
    if ((sb_costume_number(self) > 26.0)) {
      v1 = sb_num((sb_costume_number(self) + 38.0));
    } else {
      v1 = sb_num((sb_costume_number(self) + 96.0));
    }
  } else {
    v0 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)(&sb_l0[6])->len); i0 > 0; i0--) {
      v0 += 1.0;
      if (sb_eq(sb_list_get((&sb_l0[6]), v0), a0_0)) {
        v1 = sb_num((v0 - 1.0));
        sb_v0[0].d = v0;
        sb_v0[5] = v1;
        return;
      }
      if (sb_loop_busy(laps)) {
        sb_v0[0].d = v0;
        sb_v0[5] = v1;
        sb_yield();
        v0 = sb_v0[0].d;
        v1 = sb_v0[5];
      }
    }
    v1 = sb_num(0.0);
  }
  sb_v0[0].d = v0;
  sb_v0[5] = v1;
}

static void sb_p1_7w(SbTarget *self, SbValue a0_0, SbValue a0_1, SbValue a0_2) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  v0 = sb_v0[0].d;
  v1 = sb_v0[5];
  v1 = sb_str((&sb_str_empty));
  v0 = 0.0;
  for (int64_t i0 = sb_repeat_count((sb_to_num(a0_1) - 1.0)); i0 > 0; i0--) {
    v0 += 1.0;
    v1 = sb_str(sb_str_join(sb_to_str(v1), sb_str_letter(sb_to_str(a0_0), v0)));
    if (sb_warp_busy(laps)) {
      sb_v0[0].d = v0;
      sb_v0[5] = v1;
      sb_warp_stuck();
      v0 = sb_v0[0].d;
      v1 = sb_v0[5];
    }
  }
  v1 = sb_str(sb_str_join(sb_to_str(v1), sb_to_str(a0_2)));
  v0 += 1.0;
  for (int64_t i1 = sb_repeat_count(((double)sb_to_str(a0_0)->len - v0)); i1 > 0; i1--) {
    v0 += 1.0;
    v1 = sb_str(sb_str_join(sb_to_str(v1), sb_str_letter(sb_to_str(a0_0), v0)));
    if (sb_warp_busy(laps)) {
      sb_v0[0].d = v0;
      sb_v0[5] = v1;
      sb_warp_stuck();
      v0 = sb_v0[0].d;
      v1 = sb_v0[5];
    }
  }
  sb_v0[0].d = v0;
  sb_v0[5] = v1;
}

static void sb_p1_8(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  SbValue v1;
  double v2;
  double v3;
  double v4;
  double v5;
  v0 = sb_v0[0].d;
  v1 = sb_v0[5];
  v2 = sb_v0[1].d;
  v3 = sb_v0[2].d;
  v4 = sb_v0[3].d;
  v5 = sb_v0[6].d;
  sb_v0[4] = sb_str(sb_str_letter(sb_to_str(sb_list_get((&sb_l0[2]), v3)), v2));
  if (sb_eq_plain(sb_v0[4], (&sb_k2))) {
    v4 = sb_v2[0].d;
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k3))) {
    v4 = sb_v2[1].d;
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k4))) {
    v4 = sb_v2[3].d;
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k5))) {
    v4 = sb_v2[2].d;
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k6))) {
    v4 = sb_random_num(1.0, 4.0, true);
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k7))) {
    {
      SbValue t0 = sb_bool(((double)(&sb_l0[8])->len == 22.0));
      {
        if (!sb_to_bool(t0)) {
          SbValue t1 = sb_str((&sb_k8));
          {
            sb_say(self, sb_str((&sb_k9)), false);
            sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
            sb_say(self, sb_str((&sb_k12)), false);
            sb_v0[0].d = v0;
            sb_v0[5] = v1;
            sb_v0[1].d = v2;
            sb_v0[2].d = v3;
            sb_v0[3].d = v4;
            sb_stop_all();
          }
        }
      }
      v0 = 0.0;
      for (int64_t i2 = sb_repeat_count((double)(&sb_l0[8])->len); i2 > 0; i2--) {
        v0 += 1.0;
        SbValue t3 = sb_bool(sb_eq(sb_list_get((&sb_l0[8]), v0), sb_list_get((&sb_l0[9]), v0)));
        SbValue t4 = sb_str(sb_str_join((&sb_k13), sb_str_join(sb_num_to_str(v0), (&sb_k14))));
        {
          if (!sb_to_bool(t3)) {
            SbValue t5 = t4;
            {
              sb_say(self, sb_str((&sb_k9)), false);
              sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
              sb_say(self, sb_str((&sb_k12)), false);
              sb_v0[0].d = v0;
              sb_v0[5] = v1;
              sb_v0[1].d = v2;
              sb_v0[2].d = v3;
              sb_v0[3].d = v4;
              sb_stop_all();
            }
          }
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
      SbValue t6 = sb_str(sb_str_join(sb_num_to_str(sb_timer()), (&sb_k15)));
      {
        sb_say(self, sb_str((&sb_k9)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k16), (&sb_k11))), false);
        sb_say(self, sb_str((&sb_k12)), false);
        sb_v0[0].d = v0;
        sb_v0[5] = v1;
        sb_v0[1].d = v2;
        sb_v0[2].d = v3;
        sb_v0[3].d = v4;
        sb_stop_all();
      }
      sb_v0[0].d = v0;
      sb_v0[5] = v1;
      sb_v0[1].d = v2;
      sb_v0[2].d = v3;
      sb_v0[3].d = v4;
      sb_stop_all();
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k17))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i7 = sb_repeat_count(2.0); i7 > 0; i7--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t8 = sb_num((sb_list_get_num((&sb_l0[3]), 1.0) + sb_list_get_num((&sb_l0[3]), 2.0)));
    {
      sb_list_push((&sb_l0[1]), t8);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k19))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i9 = sb_repeat_count(2.0); i9 > 0; i9--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t10 = sb_num((sb_list_get_num((&sb_l0[3]), 2.0) - sb_list_get_num((&sb_l0[3]), 1.0)));
    {
      sb_list_push((&sb_l0[1]), t10);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k20))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i11 = sb_repeat_count(2.0); i11 > 0; i11--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t12 = sb_num((sb_list_get_num((&sb_l0[3]), 2.0) * sb_list_get_num((&sb_l0[3]), 1.0)));
    {
      sb_list_push((&sb_l0[1]), t12);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k21))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i13 = sb_repeat_count(2.0); i13 > 0; i13--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t14 = sb_num(floor(sb_nan0((sb_list_get_num((&sb_l0[3]), 2.0) / sb_list_get_num((&sb_l0[3]), 1.0)))));
    {
      sb_list_push((&sb_l0[1]), t14);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k22))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i15 = sb_repeat_count(2.0); i15 > 0; i15--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t16 = sb_num(sb_mod(sb_list_get_num((&sb_l0[3]), 2.0), sb_list_get_num((&sb_l0[3]), 1.0)));
    {
      sb_list_push((&sb_l0[1]), t16);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k23))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i17 = sb_repeat_count(1.0); i17 > 0; i17--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t18 = sb_bool(sb_eq(sb_list_get((&sb_l0[3]), 1.0), sb_num(0.0)));
    {
      if (sb_to_bool(t18)) {
        {
          sb_list_push((&sb_l0[1]), sb_num(1.0));
        }
      } else {
        {
          sb_list_push((&sb_l0[1]), sb_num(0.0));
        }
      }
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k24))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i19 = sb_repeat_count(2.0); i19 > 0; i19--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t20 = sb_bool(sb_gt(sb_list_get((&sb_l0[3]), 2.0), sb_list_get((&sb_l0[3]), 1.0)));
    {
      if (sb_to_bool(t20)) {
        {
          sb_list_push((&sb_l0[1]), sb_num(1.0));
        }
      } else {
        {
          sb_list_push((&sb_l0[1]), sb_num(0.0));
        }
      }
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k25))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i21 = sb_repeat_count(1.0); i21 > 0; i21--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    if ((sb_eq(sb_list_get((&sb_l0[3]), 1.0), sb_num(0.0)) || sb_eq_plain(sb_list_get((&sb_l0[3]), 1.0), (&sb_str_empty)))) {
      v4 = sb_v2[0].d;
    } else {
      v4 = sb_v2[1].d;
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k26))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i22 = sb_repeat_count(1.0); i22 > 0; i22--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    if ((sb_eq(sb_list_get((&sb_l0[3]), 1.0), sb_num(0.0)) || sb_eq_plain(sb_list_get((&sb_l0[3]), 1.0), (&sb_str_empty)))) {
      v4 = sb_v2[2].d;
    } else {
      v4 = sb_v2[3].d;
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k27))) {
    {
      if ((v4 == sb_v2[0].d)) {
        v2 += 1.0;
      } else {
        if ((v4 == sb_v2[1].d)) {
          v2 += (-1.0);
        } else {
          if ((v4 == sb_v2[3].d)) {
            v3 += (-1.0);
          } else {
            if ((v4 == sb_v2[2].d)) {
              v3 += 1.0;
            } else {
              sb_v0[0].d = v0;
              sb_v0[5] = v1;
              sb_v0[1].d = v2;
              sb_v0[2].d = v3;
              sb_v0[3].d = v4;
              sb_ask(self, sb_str(sb_str_join((&sb_k0), sb_str_join(sb_num_to_str(v4), (&sb_k1)))), false);
              v0 = sb_v0[0].d;
              v1 = sb_v0[5];
              v2 = sb_v0[1].d;
              v3 = sb_v0[2].d;
              v4 = sb_v0[3].d;
              v5 = sb_v0[6].d;
              sb_v0[0].d = v0;
              sb_v0[5] = v1;
              sb_v0[1].d = v2;
              sb_v0[2].d = v3;
              sb_v0[3].d = v4;
              sb_stop_all();
            }
          }
        }
      }
      if ((v3 > (double)(&sb_l0[2])->len)) {
        v3 = 1.0;
      }
      if ((v3 < 0.0)) {
        v3 = (double)(&sb_l0[2])->len;
      }
      if ((v2 > v5)) {
        v2 = 1.0;
      }
      if ((v2 < 0.0)) {
        v2 = v5;
      }
    }
    while (!sb_eq_plain(sb_str(sb_str_letter(sb_to_str(sb_list_get((&sb_l0[2]), v3)), v2)), (&sb_k27))) {
      SbValue t23 = sb_str(sb_str_letter(sb_to_str(sb_list_get((&sb_l0[2]), v3)), v2));
      sb_warp_begin();
      {
        if (sb_list_contains((&sb_l0[7]), t23)) {
          sb_set_costume(self, t23);
          if ((sb_costume_number(self) > 26.0)) {
            v1 = sb_num((sb_costume_number(self) + 38.0));
          } else {
            v1 = sb_num((sb_costume_number(self) + 96.0));
          }
        } else {
          v0 = 0.0;
          for (int64_t i24 = sb_repeat_count((double)(&sb_l0[4])->len); i24 > 0; i24--) {
            v0 += 1.0;
            if (sb_eq(sb_list_get((&sb_l0[4]), v0), t23)) {
              v1 = sb_num((v0 - 1.0));
              goto x29;
            }
            if (sb_warp_busy(laps)) {
              sb_v0[0].d = v0;
              sb_v0[5] = v1;
              sb_v0[1].d = v2;
              sb_v0[2].d = v3;
              sb_v0[3].d = v4;
              sb_warp_stuck();
              v0 = sb_v0[0].d;
              v1 = sb_v0[5];
              v2 = sb_v0[1].d;
              v3 = sb_v0[2].d;
              v4 = sb_v0[3].d;
              v5 = sb_v0[6].d;
            }
          }
          v1 = sb_num((-1.0));
        }
        x29: ;
      }
      SbValue t25 = v1;
      {
        sb_list_push((&sb_l0[1]), t25);
      }
      {
        if ((v4 == sb_v2[0].d)) {
          v2 += 1.0;
        } else {
          if ((v4 == sb_v2[1].d)) {
            v2 += (-1.0);
          } else {
            if ((v4 == sb_v2[3].d)) {
              v3 += (-1.0);
            } else {
              if ((v4 == sb_v2[2].d)) {
                v3 += 1.0;
              } else {
                sb_v0[0].d = v0;
                sb_v0[5] = v1;
                sb_v0[1].d = v2;
                sb_v0[2].d = v3;
                sb_v0[3].d = v4;
                sb_ask(self, sb_str(sb_str_join((&sb_k0), sb_str_join(sb_num_to_str(v4), (&sb_k1)))), false);
                v0 = sb_v0[0].d;
                v1 = sb_v0[5];
                v2 = sb_v0[1].d;
                v3 = sb_v0[2].d;
                v4 = sb_v0[3].d;
                v5 = sb_v0[6].d;
                sb_v0[0].d = v0;
                sb_v0[5] = v1;
                sb_v0[1].d = v2;
                sb_v0[2].d = v3;
                sb_v0[3].d = v4;
                sb_stop_all();
              }
            }
          }
        }
        if ((v3 > (double)(&sb_l0[2])->len)) {
          v3 = 1.0;
        }
        if ((v3 < 0.0)) {
          v3 = (double)(&sb_l0[2])->len;
        }
        if ((v2 > v5)) {
          v2 = 1.0;
        }
        if ((v2 < 0.0)) {
          v2 = v5;
        }
      }
      if (sb_loop_busy(laps)) {
        sb_v0[0].d = v0;
        sb_v0[5] = v1;
        sb_v0[1].d = v2;
        sb_v0[2].d = v3;
        sb_v0[3].d = v4;
        sb_yield();
        v0 = sb_v0[0].d;
        v1 = sb_v0[5];
        v2 = sb_v0[1].d;
        v3 = sb_v0[2].d;
        v4 = sb_v0[3].d;
        v5 = sb_v0[6].d;
      } else {
        sb_quick_yield();
      }
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k28))) {
    SbValue t26 = sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18)));
    {
      sb_list_push((&sb_l0[1]), t26);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k29))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i27 = sb_repeat_count(2.0); i27 > 0; i27--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t28 = sb_list_get((&sb_l0[3]), 1.0);
    {
      sb_list_push((&sb_l0[1]), t28);
    }
    SbValue t29 = sb_list_get((&sb_l0[3]), 2.0);
    {
      sb_list_push((&sb_l0[1]), t29);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k30))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i30 = sb_repeat_count(1.0); i30 > 0; i30--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k31))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i31 = sb_repeat_count(1.0); i31 > 0; i31--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    sb_list_push((&sb_l0[8]), sb_list_get((&sb_l0[3]), 1.0));
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k32))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i32 = sb_repeat_count(1.0); i32 > 0; i32--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t33 = sb_str(sb_str_join((&sb_k33), sb_to_str(sb_list_get((&sb_l0[4]), (sb_list_get_num((&sb_l0[3]), 1.0) + 1.0)))));
    {
      sb_say(self, sb_str((&sb_k9)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
      sb_say(self, sb_str((&sb_k12)), false);
      sb_v0[0].d = v0;
      sb_v0[5] = v1;
      sb_v0[1].d = v2;
      sb_v0[2].d = v3;
      sb_v0[3].d = v4;
      sb_stop_all();
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k34))) {
    {
      if ((v4 == sb_v2[0].d)) {
        v2 += 1.0;
      } else {
        if ((v4 == sb_v2[1].d)) {
          v2 += (-1.0);
        } else {
          if ((v4 == sb_v2[3].d)) {
            v3 += (-1.0);
          } else {
            if ((v4 == sb_v2[2].d)) {
              v3 += 1.0;
            } else {
              sb_v0[0].d = v0;
              sb_v0[5] = v1;
              sb_v0[1].d = v2;
              sb_v0[2].d = v3;
              sb_v0[3].d = v4;
              sb_ask(self, sb_str(sb_str_join((&sb_k0), sb_str_join(sb_num_to_str(v4), (&sb_k1)))), false);
              v0 = sb_v0[0].d;
              v1 = sb_v0[5];
              v2 = sb_v0[1].d;
              v3 = sb_v0[2].d;
              v4 = sb_v0[3].d;
              v5 = sb_v0[6].d;
              sb_v0[0].d = v0;
              sb_v0[5] = v1;
              sb_v0[1].d = v2;
              sb_v0[2].d = v3;
              sb_v0[3].d = v4;
              sb_stop_all();
            }
          }
        }
      }
      if ((v3 > (double)(&sb_l0[2])->len)) {
        v3 = 1.0;
      }
      if ((v3 < 0.0)) {
        v3 = (double)(&sb_l0[2])->len;
      }
      if ((v2 > v5)) {
        v2 = 1.0;
      }
      if ((v2 < 0.0)) {
        v2 = v5;
      }
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k35))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i34 = sb_repeat_count(2.0); i34 > 0; i34--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t35 = sb_str(sb_str_letter(sb_to_str(sb_list_get((&sb_l0[2]), (sb_list_get_num((&sb_l0[3]), 1.0) + 1.0))), (sb_list_get_num((&sb_l0[3]), 2.0) + 1.0)));
    {
      if (sb_list_contains((&sb_l0[7]), t35)) {
        sb_set_costume(self, t35);
        if ((sb_costume_number(self) > 26.0)) {
          v1 = sb_num((sb_costume_number(self) + 38.0));
        } else {
          v1 = sb_num((sb_costume_number(self) + 96.0));
        }
      } else {
        v0 = 0.0;
        for (int64_t i36 = sb_repeat_count((double)(&sb_l0[6])->len); i36 > 0; i36--) {
          v0 += 1.0;
          if (sb_eq(sb_list_get((&sb_l0[6]), v0), t35)) {
            v1 = sb_num((v0 - 1.0));
            goto x42;
          }
          if (sb_loop_busy(laps)) {
            sb_v0[0].d = v0;
            sb_v0[5] = v1;
            sb_v0[1].d = v2;
            sb_v0[2].d = v3;
            sb_v0[3].d = v4;
            sb_yield();
            v0 = sb_v0[0].d;
            v1 = sb_v0[5];
            v2 = sb_v0[1].d;
            v3 = sb_v0[2].d;
            v4 = sb_v0[3].d;
            v5 = sb_v0[6].d;
          } else {
            sb_quick_yield();
          }
        }
        v1 = sb_num(0.0);
      }
      x42: ;
    }
    SbValue t37 = v1;
    {
      sb_list_push((&sb_l0[1]), t37);
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k36))) {
    {
      sb_list_clear((&sb_l0[3]));
      for (int64_t i38 = sb_repeat_count(3.0); i38 > 0; i38--) {
        if (((double)(&sb_l0[1])->len > 0.0)) {
          sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
          sb_list_pop((&sb_l0[1]));
        } else {
          sb_list_push((&sb_l0[3]), sb_num(0.0));
        }
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    sb_list_replace((&sb_l0[3]), 1.0, sb_num((sb_list_get_num((&sb_l0[3]), 1.0) + 1.0)));
    sb_list_replace((&sb_l0[3]), 2.0, sb_num((sb_list_get_num((&sb_l0[3]), 2.0) + 1.0)));
    if (sb_lt(sb_num((double)(&sb_l0[2])->len), sb_list_get((&sb_l0[3]), 1.0))) {
      while (!sb_eq(sb_num((double)(&sb_l0[2])->len), sb_list_get((&sb_l0[3]), 1.0))) {
        sb_list_push((&sb_l0[2]), sb_str((&sb_str_empty)));
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    if (sb_lt(sb_num((double)sb_to_str(sb_list_get_any((&sb_l0[2]), sb_list_get((&sb_l0[3]), 1.0)))->len), sb_list_get((&sb_l0[3]), 2.0))) {
      while (!sb_eq(sb_num((double)sb_to_str(sb_list_get_any((&sb_l0[2]), sb_list_get((&sb_l0[3]), 1.0)))->len), sb_list_get((&sb_l0[3]), 2.0))) {
        sb_list_replace_any((&sb_l0[2]), sb_list_get((&sb_l0[3]), 1.0), sb_str(sb_str_join(sb_to_str(sb_list_get_any((&sb_l0[2]), sb_list_get((&sb_l0[3]), 1.0))), (&sb_k37))));
        if (sb_loop_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_yield();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        } else {
          sb_quick_yield();
        }
      }
    }
    SbValue t39 = sb_list_get_any((&sb_l0[2]), sb_list_get((&sb_l0[3]), 1.0));
    SbValue t40 = sb_list_get((&sb_l0[3]), 2.0);
    SbValue t41 = sb_list_get((&sb_l0[6]), (sb_list_get_num((&sb_l0[3]), 3.0) + 1.0));
    sb_warp_begin();
    {
      v1 = sb_str((&sb_str_empty));
      v0 = 0.0;
      for (int64_t i42 = sb_repeat_count((sb_to_num(t40) - 1.0)); i42 > 0; i42--) {
        v0 += 1.0;
        v1 = sb_str(sb_str_join(sb_to_str(v1), sb_str_letter(sb_to_str(t39), v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_warp_stuck();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        }
      }
      v1 = sb_str(sb_str_join(sb_to_str(v1), sb_to_str(t41)));
      v0 += 1.0;
      for (int64_t i43 = sb_repeat_count(((double)sb_to_str(t39)->len - v0)); i43 > 0; i43--) {
        v0 += 1.0;
        v1 = sb_str(sb_str_join(sb_to_str(v1), sb_str_letter(sb_to_str(t39), v0)));
        if (sb_warp_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[5] = v1;
          sb_v0[1].d = v2;
          sb_v0[2].d = v3;
          sb_v0[3].d = v4;
          sb_warp_stuck();
          v0 = sb_v0[0].d;
          v1 = sb_v0[5];
          v2 = sb_v0[1].d;
          v3 = sb_v0[2].d;
          v4 = sb_v0[3].d;
          v5 = sb_v0[6].d;
        }
      }
    }
    sb_list_replace_any((&sb_l0[2]), sb_list_get((&sb_l0[3]), 1.0), v1);
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k38))) {
    {
      sb_say(self, sb_str((&sb_k9)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
      sb_say(self, sb_str((&sb_k12)), false);
      sb_v0[0].d = v0;
      sb_v0[5] = v1;
      sb_v0[1].d = v2;
      sb_v0[2].d = v3;
      sb_v0[3].d = v4;
      sb_stop_all();
    }
  }
  if (sb_eq_plain(sb_v0[4], (&sb_k40))) {
    {
      sb_say(self, sb_str((&sb_k9)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
      sb_say(self, sb_str((&sb_k12)), false);
      sb_v0[0].d = v0;
      sb_v0[5] = v1;
      sb_v0[1].d = v2;
      sb_v0[2].d = v3;
      sb_v0[3].d = v4;
      sb_stop_all();
    }
  }
  if (sb_list_contains((&sb_l0[5]), sb_v0[4])) {
    SbValue t44 = sb_v0[4];
    {
      sb_list_push((&sb_l0[1]), t44);
    }
  }
  {
    if ((v4 == sb_v2[0].d)) {
      v2 += 1.0;
    } else {
      if ((v4 == sb_v2[1].d)) {
        v2 += (-1.0);
      } else {
        if ((v4 == sb_v2[3].d)) {
          v3 += (-1.0);
        } else {
          if ((v4 == sb_v2[2].d)) {
            v3 += 1.0;
          } else {
            sb_v0[0].d = v0;
            sb_v0[5] = v1;
            sb_v0[1].d = v2;
            sb_v0[2].d = v3;
            sb_v0[3].d = v4;
            sb_ask(self, sb_str(sb_str_join((&sb_k0), sb_str_join(sb_num_to_str(v4), (&sb_k1)))), false);
            v0 = sb_v0[0].d;
            v1 = sb_v0[5];
            v2 = sb_v0[1].d;
            v3 = sb_v0[2].d;
            v4 = sb_v0[3].d;
            v5 = sb_v0[6].d;
            sb_v0[0].d = v0;
            sb_v0[5] = v1;
            sb_v0[1].d = v2;
            sb_v0[2].d = v3;
            sb_v0[3].d = v4;
            sb_stop_all();
          }
        }
      }
    }
    if ((v3 > (double)(&sb_l0[2])->len)) {
      v3 = 1.0;
    }
    if ((v3 < 0.0)) {
      v3 = (double)(&sb_l0[2])->len;
    }
    if ((v2 > v5)) {
      v2 = 1.0;
    }
    if ((v2 < 0.0)) {
      v2 = v5;
    }
  }
  sb_v0[0].d = v0;
  sb_v0[5] = v1;
  sb_v0[1].d = v2;
  sb_v0[2].d = v3;
  sb_v0[3].d = v4;
}

static void sb_p1_9(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  double v1;
  v0 = sb_v0[0].d;
  v1 = sb_v0[6].d;
  sb_v0[1].d = 1.0;
  sb_v0[2].d = 1.0;
  sb_v0[3].d = sb_v2[0].d;
  sb_list_clear((&sb_l0[1]));
  sb_list_clear((&sb_l0[8]));
  sb_warp_begin();
  {
    v1 = 0.0;
    v0 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)(&sb_l0[0])->len); i0 > 0; i0--) {
      v0 += 1.0;
      if (((double)sb_to_str(sb_list_get((&sb_l0[0]), v0))->len > v1)) {
        v1 = (double)sb_to_str(sb_list_get((&sb_l0[0]), v0))->len;
      }
      if (sb_warp_busy(laps)) {
        sb_v0[0].d = v0;
        sb_v0[6].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[0].d;
        v1 = sb_v0[6].d;
      }
    }
  }
  for (;;) {
    sb_v0[0].d = v0;
    sb_v0[6].d = v1;
    sb_p1_8(self);
    v0 = sb_v0[0].d;
    v1 = sb_v0[6].d;
    if (sb_loop_busy(laps)) {
      sb_v0[0].d = v0;
      sb_v0[6].d = v1;
      sb_yield();
      v0 = sb_v0[0].d;
      v1 = sb_v0[6].d;
    } else {
      sb_quick_yield();
    }
  }
  sb_v0[0].d = v0;
  sb_v0[6].d = v1;
}

static void sb_p1_10(SbTarget *self, double a0_0) {
  SB_LAPS(laps);
  sb_list_clear((&sb_l0[3]));
  for (int64_t i0 = sb_repeat_count(a0_0); i0 > 0; i0--) {
    if (((double)(&sb_l0[1])->len > 0.0)) {
      sb_list_push((&sb_l0[3]), sb_list_get_any((&sb_l0[1]), sb_str((&sb_k18))));
      sb_list_pop((&sb_l0[1]));
    } else {
      sb_list_push((&sb_l0[3]), sb_num(0.0));
    }
    if (sb_loop_busy(laps)) {
      sb_yield();
    }
  }
}

static void sb_p1_11(SbTarget *self, SbValue a0_0) {
  sb_say(self, sb_str((&sb_k9)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k16), (&sb_k11))), false);
  sb_say(self, sb_str((&sb_k12)), false);
  sb_stop_all();
}

static void sb_p1_12(SbTarget *self, SbValue a0_0) {
  sb_say(self, sb_str((&sb_k9)), false);
  sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
  sb_say(self, sb_str((&sb_k12)), false);
  sb_stop_all();
}

static void sb_p1_13(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = sb_v0[0].d;
  SbValue t0 = sb_bool(((double)(&sb_l0[8])->len == 22.0));
  {
    if (!sb_to_bool(t0)) {
      SbValue t1 = sb_str((&sb_k8));
      {
        sb_say(self, sb_str((&sb_k9)), false);
        sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
        sb_say(self, sb_str((&sb_k12)), false);
        sb_v0[0].d = v0;
        sb_stop_all();
      }
    }
  }
  v0 = 0.0;
  for (int64_t i2 = sb_repeat_count((double)(&sb_l0[8])->len); i2 > 0; i2--) {
    v0 += 1.0;
    SbValue t3 = sb_bool(sb_eq(sb_list_get((&sb_l0[8]), v0), sb_list_get((&sb_l0[9]), v0)));
    SbValue t4 = sb_str(sb_str_join((&sb_k13), sb_str_join(sb_num_to_str(v0), (&sb_k14))));
    {
      if (!sb_to_bool(t3)) {
        SbValue t5 = t4;
        {
          sb_say(self, sb_str((&sb_k9)), false);
          sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
          sb_say(self, sb_str((&sb_k12)), false);
          sb_v0[0].d = v0;
          sb_stop_all();
        }
      }
    }
    if (sb_loop_busy(laps)) {
      sb_v0[0].d = v0;
      sb_yield();
      v0 = sb_v0[0].d;
    }
  }
  SbValue t6 = sb_str(sb_str_join(sb_num_to_str(sb_timer()), (&sb_k15)));
  {
    sb_say(self, sb_str((&sb_k9)), false);
    sb_say(self, sb_str(sb_str_join((&sb_k16), (&sb_k11))), false);
    sb_say(self, sb_str((&sb_k12)), false);
    sb_v0[0].d = v0;
    sb_stop_all();
  }
  sb_v0[0].d = v0;
  sb_stop_all();
  sb_v0[0].d = v0;
}

static void sb_p1_14(SbTarget *self, SbValue a0_0, SbValue a0_1) {
  if (!sb_to_bool(a0_0)) {
    SbValue t0 = a0_1;
    {
      sb_say(self, sb_str((&sb_k9)), false);
      sb_say(self, sb_str(sb_str_join((&sb_k10), (&sb_k11))), false);
      sb_say(self, sb_str((&sb_k12)), false);
      sb_stop_all();
    }
  }
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  double v1;
  v0 = sb_v0[0].d;
  v1 = sb_v0[6].d;
  sb_warp_begin();
  {
    sb_list_clear((&sb_l0[2]));
    v0 = 0.0;
    for (int64_t i0 = sb_repeat_count((double)(&sb_l0[0])->len); i0 > 0; i0--) {
      v0 += 1.0;
      sb_list_push((&sb_l0[2]), sb_list_get((&sb_l0[0]), v0));
      if (sb_warp_busy(laps)) {
        sb_v0[0].d = v0;
        sb_v0[6].d = v1;
        sb_warp_stuck();
        v0 = sb_v0[0].d;
        v1 = sb_v0[6].d;
      }
    }
  }
  {
    sb_v0[1].d = 1.0;
    sb_v0[2].d = 1.0;
    sb_v0[3].d = sb_v2[0].d;
    sb_list_clear((&sb_l0[1]));
    sb_list_clear((&sb_l0[8]));
    sb_warp_begin();
    {
      v1 = 0.0;
      v0 = 0.0;
      for (int64_t i1 = sb_repeat_count((double)(&sb_l0[0])->len); i1 > 0; i1--) {
        v0 += 1.0;
        if (((double)sb_to_str(sb_list_get((&sb_l0[0]), v0))->len > v1)) {
          v1 = (double)sb_to_str(sb_list_get((&sb_l0[0]), v0))->len;
        }
        if (sb_warp_busy(laps)) {
          sb_v0[0].d = v0;
          sb_v0[6].d = v1;
          sb_warp_stuck();
          v0 = sb_v0[0].d;
          v1 = sb_v0[6].d;
        }
      }
    }
    for (;;) {
      sb_v0[0].d = v0;
      sb_v0[6].d = v1;
      sb_p1_8(self);
      v0 = sb_v0[0].d;
      v1 = sb_v0[6].d;
      if (sb_loop_busy(laps)) {
        sb_v0[0].d = v0;
        sb_v0[6].d = v1;
        sb_yield();
        v0 = sb_v0[0].d;
        v1 = sb_v0[6].d;
      } else {
        sb_quick_yield();
      }
    }
  }
  sb_v0[0].d = v0;
  sb_v0[6].d = v1;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k42), 0, 1, 240.0, 180.0, 2.0, 480.0, 360.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k43), {22.0, NULL}, false},
  {(&sb_k44), {2.0, NULL}, false},
  {(&sb_k45), {3.0, NULL}, false},
  {(&sb_k46), {4.0, NULL}, false},
  {(&sb_k47), {0.0, (&sb_k7)}, false},
  {(&sb_k48), {79.0, NULL}, false},
  {(&sb_k49), {80.0, NULL}, false},
  {(&sb_k50), {0.0, NULL}, false},
  {(&sb_k51), {0.0, NULL}, false}
};
static const SbConst sb_items0_0[] = {
  {0.0, (&sb_k53)}, {0.0, (&sb_k54)}, {0.0, (&sb_k55)}, {0.0, (&sb_k56)}
};
static const double sb_items0_1[] = {
  80.0
};
static const SbConst sb_items0_2[] = {
  {0.0, (&sb_k53)}, {0.0, (&sb_k54)}, {0.0, (&sb_k55)}, {0.0, (&sb_k59)}
};
static const double sb_items0_3[] = {
  0.0
};
static const SbConst sb_items0_4[] = {
  {0.0, (&sb_k62)}, {0.0, (&sb_k63)}, {0.0, (&sb_k64)}, {0.0, (&sb_k65)}, {0.0, (&sb_k66)}, {0.0, (&sb_k67)}, {0.0, (&sb_k68)}, {0.0, (&sb_k69)}, {0.0, (&sb_k70)}, {0.0, (&sb_k71)}, {0.0, (&sb_k72)}, {0.0, (&sb_k73)}, {0.0, (&sb_k74)}, {0.0, (&sb_k75)}, {0.0, (&sb_k76)}, {0.0, (&sb_k77)},
  {0.0, (&sb_k78)}, {0.0, (&sb_k79)}, {0.0, (&sb_k80)}, {0.0, (&sb_k81)}, {0.0, (&sb_k82)}, {0.0, (&sb_k83)}, {0.0, (&sb_k84)}, {0.0, (&sb_k85)}, {0.0, (&sb_k86)}, {0.0, (&sb_k87)}, {0.0, (&sb_k88)}, {0.0, (&sb_k89)}, {0.0, (&sb_k90)}, {0.0, (&sb_k91)}, {0.0, (&sb_k92)}, {0.0, (&sb_k93)},
  {0.0, (&sb_k37)}, {0.0, (&sb_k23)}, {0.0, (&sb_k27)}, {0.0, (&sb_k34)}, {0.0, (&sb_k30)}, {0.0, (&sb_k22)}, {0.0, (&sb_k38)}, {0.0, (&sb_k94)}, {0.0, (&sb_k95)}, {0.0, (&sb_k1)}, {0.0, (&sb_k20)}, {0.0, (&sb_k17)}, {0.0, (&sb_k32)}, {0.0, (&sb_k19)}, {0.0, (&sb_k31)}, {0.0, (&sb_k21)},
  {0.0, NULL}, {1.0, NULL}, {2.0, NULL}, {3.0, NULL}, {4.0, NULL}, {5.0, NULL}, {6.0, NULL}, {7.0, NULL}, {8.0, NULL}, {9.0, NULL}, {0.0, (&sb_k28)}, {0.0, (&sb_k96)}, {0.0, (&sb_k3)}, {0.0, (&sb_k97)}, {0.0, (&sb_k2)}, {0.0, (&sb_k6)},
  {0.0, (&sb_k7)}, {0.0, (&sb_k98)}, {0.0, (&sb_k99)}, {0.0, (&sb_k100)}, {0.0, (&sb_k101)}, {0.0, (&sb_k102)}, {0.0, (&sb_k103)}, {0.0, (&sb_k104)}, {0.0, (&sb_k105)}, {0.0, (&sb_k106)}, {0.0, (&sb_k107)}, {0.0, (&sb_k108)}, {0.0, (&sb_k109)}, {0.0, (&sb_k110)}, {0.0, (&sb_k111)}, {0.0, (&sb_k112)},
  {0.0, (&sb_k58)}, {0.0, (&sb_k113)}, {0.0, (&sb_k114)}, {0.0, (&sb_k115)}, {0.0, (&sb_k116)}, {0.0, (&sb_k117)}, {0.0, (&sb_k118)}, {0.0, (&sb_k119)}, {0.0, (&sb_k120)}, {0.0, (&sb_k121)}, {0.0, (&sb_k122)}, {0.0, (&sb_k123)}, {0.0, (&sb_k29)}, {0.0, (&sb_k124)}, {0.0, (&sb_k4)}, {0.0, (&sb_k25)},
  {0.0, (&sb_k24)}, {0.0, (&sb_k125)}, {0.0, (&sb_k126)}, {0.0, (&sb_k127)}, {0.0, (&sb_k128)}, {0.0, (&sb_k129)}, {0.0, (&sb_k130)}, {0.0, (&sb_k35)}, {0.0, (&sb_k131)}, {0.0, (&sb_k43)}, {0.0, (&sb_k132)}, {0.0, (&sb_k133)}, {0.0, (&sb_k134)}, {0.0, (&sb_k135)}, {0.0, (&sb_k136)}, {0.0, (&sb_k137)},
  {0.0, (&sb_k36)}, {0.0, (&sb_k138)}, {0.0, (&sb_k139)}, {0.0, (&sb_k140)}, {0.0, (&sb_k141)}, {0.0, (&sb_k142)}, {0.0, (&sb_k5)}, {0.0, (&sb_k143)}, {0.0, (&sb_k144)}, {0.0, (&sb_k145)}, {0.0, (&sb_k146)}, {0.0, (&sb_k147)}, {0.0, (&sb_k26)}, {0.0, (&sb_k148)}, {0.0, (&sb_k40)}, {0.0, (&sb_k149)}
};
static const double sb_items0_5[] = {
  0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0
};
static const SbConst sb_items0_6[] = {
  {0.0, (&sb_k152)}, {0.0, (&sb_k153)}, {0.0, (&sb_k154)}, {0.0, (&sb_k155)}, {0.0, (&sb_k156)}, {0.0, (&sb_k157)}, {0.0, (&sb_k158)}, {0.0, (&sb_k159)}, {0.0, (&sb_k160)}, {0.0, (&sb_k161)}, {0.0, (&sb_k162)}, {0.0, (&sb_k163)}, {0.0, (&sb_k164)}, {0.0, (&sb_k165)}, {0.0, (&sb_k166)}, {0.0, (&sb_k167)},
  {0.0, (&sb_k168)}, {0.0, (&sb_k169)}, {0.0, (&sb_k170)}, {0.0, (&sb_k171)}, {0.0, (&sb_k172)}, {0.0, (&sb_k173)}, {0.0, (&sb_k174)}, {0.0, (&sb_k175)}, {0.0, (&sb_k176)}, {0.0, (&sb_k177)}, {0.0, (&sb_k178)}, {0.0, (&sb_k179)}, {0.0, (&sb_k180)}, {0.0, (&sb_k181)}, {0.0, (&sb_k182)}, {0.0, (&sb_k183)},
  {0.0, (&sb_k37)}, {0.0, (&sb_k23)}, {0.0, (&sb_k27)}, {0.0, (&sb_k34)}, {0.0, (&sb_k30)}, {0.0, (&sb_k22)}, {0.0, (&sb_k38)}, {0.0, (&sb_k94)}, {0.0, (&sb_k95)}, {0.0, (&sb_k1)}, {0.0, (&sb_k20)}, {0.0, (&sb_k17)}, {0.0, (&sb_k32)}, {0.0, (&sb_k19)}, {0.0, (&sb_k31)}, {0.0, (&sb_k21)},
  {0.0, NULL}, {1.0, NULL}, {2.0, NULL}, {3.0, NULL}, {4.0, NULL}, {5.0, NULL}, {6.0, NULL}, {7.0, NULL}, {8.0, NULL}, {9.0, NULL}, {0.0, (&sb_k28)}, {0.0, (&sb_k96)}, {0.0, (&sb_k3)}, {0.0, (&sb_k97)}, {0.0, (&sb_k2)}, {0.0, (&sb_k6)},
  {0.0, (&sb_k7)}, {0.0, (&sb_k98)}, {0.0, (&sb_k99)}, {0.0, (&sb_k100)}, {0.0, (&sb_k101)}, {0.0, (&sb_k102)}, {0.0, (&sb_k103)}, {0.0, (&sb_k104)}, {0.0, (&sb_k105)}, {0.0, (&sb_k106)}, {0.0, (&sb_k107)}, {0.0, (&sb_k108)}, {0.0, (&sb_k109)}, {0.0, (&sb_k110)}, {0.0, (&sb_k111)}, {0.0, (&sb_k112)},
  {0.0, (&sb_k58)}, {0.0, (&sb_k113)}, {0.0, (&sb_k114)}, {0.0, (&sb_k115)}, {0.0, (&sb_k116)}, {0.0, (&sb_k117)}, {0.0, (&sb_k118)}, {0.0, (&sb_k119)}, {0.0, (&sb_k120)}, {0.0, (&sb_k121)}, {0.0, (&sb_k122)}, {0.0, (&sb_k123)}, {0.0, (&sb_k29)}, {0.0, (&sb_k124)}, {0.0, (&sb_k4)}, {0.0, (&sb_k25)},
  {0.0, (&sb_k24)}, {0.0, (&sb_k125)}, {0.0, (&sb_k126)}, {0.0, (&sb_k127)}, {0.0, (&sb_k128)}, {0.0, (&sb_k129)}, {0.0, (&sb_k130)}, {0.0, (&sb_k35)}, {0.0, (&sb_k131)}, {0.0, (&sb_k43)}, {0.0, (&sb_k132)}, {0.0, (&sb_k133)}, {0.0, (&sb_k134)}, {0.0, (&sb_k135)}, {0.0, (&sb_k136)}, {0.0, (&sb_k137)},
  {0.0, (&sb_k36)}, {0.0, (&sb_k138)}, {0.0, (&sb_k139)}, {0.0, (&sb_k140)}, {0.0, (&sb_k141)}, {0.0, (&sb_k142)}, {0.0, (&sb_k5)}, {0.0, (&sb_k143)}, {0.0, (&sb_k144)}, {0.0, (&sb_k145)}, {0.0, (&sb_k146)}, {0.0, (&sb_k147)}, {0.0, (&sb_k26)}, {0.0, (&sb_k148)}, {0.0, (&sb_k40)}, {0.0, (&sb_k184)}
};
static const SbConst sb_items0_7[] = {
  {0.0, (&sb_k125)}, {0.0, (&sb_k126)}, {0.0, (&sb_k127)}, {0.0, (&sb_k128)}, {0.0, (&sb_k129)}, {0.0, (&sb_k130)}, {0.0, (&sb_k35)}, {0.0, (&sb_k131)}, {0.0, (&sb_k43)}, {0.0, (&sb_k132)}, {0.0, (&sb_k133)}, {0.0, (&sb_k134)}, {0.0, (&sb_k135)}, {0.0, (&sb_k136)}, {0.0, (&sb_k137)}, {0.0, (&sb_k36)},
  {0.0, (&sb_k138)}, {0.0, (&sb_k139)}, {0.0, (&sb_k140)}, {0.0, (&sb_k141)}, {0.0, (&sb_k142)}, {0.0, (&sb_k5)}, {0.0, (&sb_k143)}, {0.0, (&sb_k144)}, {0.0, (&sb_k145)}, {0.0, (&sb_k146)}, {0.0, (&sb_k98)}, {0.0, (&sb_k99)}, {0.0, (&sb_k100)}, {0.0, (&sb_k101)}, {0.0, (&sb_k102)}, {0.0, (&sb_k103)},
  {0.0, (&sb_k104)}, {0.0, (&sb_k105)}, {0.0, (&sb_k106)}, {0.0, (&sb_k107)}, {0.0, (&sb_k108)}, {0.0, (&sb_k109)}, {0.0, (&sb_k110)}, {0.0, (&sb_k111)}, {0.0, (&sb_k112)}, {0.0, (&sb_k58)}, {0.0, (&sb_k113)}, {0.0, (&sb_k114)}, {0.0, (&sb_k115)}, {0.0, (&sb_k116)}, {0.0, (&sb_k117)}, {0.0, (&sb_k118)},
  {0.0, (&sb_k119)}, {0.0, (&sb_k120)}, {0.0, (&sb_k121)}, {0.0, (&sb_k122)}
};
static const double sb_items0_8[] = {
  2.0, 3.0, 5.0, 7.0, 11.0, 13.0, 17.0, 19.0, 23.0, 29.0, 31.0, 37.0, 41.0, 43.0, 47.0, 53.0,
  59.0, 61.0, 67.0, 71.0, 73.0, 79.0
};
static const double sb_items0_9[] = {
  2.0, 3.0, 5.0, 7.0, 11.0, 13.0, 17.0, 19.0, 23.0, 29.0, 31.0, 37.0, 41.0, 43.0, 47.0, 53.0,
  59.0, 61.0, 67.0, 71.0, 73.0, 79.0
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k52), sb_items0_0, NULL, 4},
  {(&sb_k57), NULL, sb_items0_1, 1},
  {(&sb_k58), sb_items0_2, NULL, 4},
  {(&sb_k60), NULL, sb_items0_3, 1},
  {(&sb_k61), sb_items0_4, NULL, 128},
  {(&sb_k150), NULL, sb_items0_5, 10},
  {(&sb_k151), sb_items0_6, NULL, 128},
  {(&sb_k185), sb_items0_7, NULL, 52},
  {(&sb_k186), NULL, sb_items0_8, 22},
  {(&sb_k187), NULL, sb_items0_9, 22}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k188),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 9,
  .vars = sb_vars0,
  .list_count = 10,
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
  {(&sb_k125), 1, 1, 0.0, 0.0, 2.0, 1.0, 1.0},
  {(&sb_k126), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k127), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k128), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k129), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k130), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k35), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k131), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k43), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k132), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k133), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k134), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k135), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k136), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k137), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k36), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k138), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k139), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k140), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k141), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k142), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k5), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k143), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k144), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k145), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k146), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k98), 1, 1, 0.0, 0.0, 2.0, 1.0, 1.0},
  {(&sb_k99), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k100), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k101), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k102), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k103), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k104), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k105), 1, 1, 0.0, 0.0, 2.0, 1.0, 1.0},
  {(&sb_k106), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k107), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k108), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k109), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k110), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k111), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k112), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k58), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k113), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k114), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k115), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k116), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k117), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k118), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k119), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k120), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k121), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0},
  {(&sb_k122), 2, 1, 0.0, 0.0, 2.0, 240.0, 180.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k189),
  .is_stage = false,
  .index = 1,
  .costume_count = 52,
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
  .current_costume = 40,
  .rotation_style = 0,
  .layer_order = 1,
  .visible = false,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbCostumeInfo sb_costumes2[] = {
  {(&sb_k125), 1, 1, 0.0, 0.0, 2.0, 1.0, 1.0}
};
static const SbSoundInfo sb_sounds2[1];
static const SbVarInfo sb_vars2[] = {
  {(&sb_k190), {1.0, NULL}, false},
  {(&sb_k191), {2.0, NULL}, false},
  {(&sb_k192), {4.0, NULL}, false},
  {(&sb_k193), {3.0, NULL}, false}
};
static const SbListInfo sb_lists2[1];
static const SbScriptInfo sb_scripts2[1];
static const SbSpriteInfo sb_sprite2 = {
  .name = (&sb_k194),
  .is_stage = false,
  .index = 2,
  .costume_count = 1,
  .costumes = sb_costumes2,
  .sound_count = 0,
  .sounds = sb_sounds2,
  .var_count = 4,
  .vars = sb_vars2,
  .list_count = 0,
  .lists = sb_lists2,
  .script_count = 0,
  .scripts = sb_scripts2,
  .static_vars = sb_v2,
  .static_lists = sb_l2,
  .x = (-83.0),
  .y = 1.0,
  .direction = 90.0,
  .size = 100.0,
  .volume = 100.0,
  .current_costume = 0,
  .rotation_style = 0,
  .layer_order = 2,
  .visible = true,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbSpriteInfo *const sb_sprites[] = {
  &sb_sprite0,
  &sb_sprite1,
  &sb_sprite2
};
static SbString *const sb_broadcast_names[1];
static const int32_t sb_broadcast_ids[] = {-1};
static const int32_t sb_backdrop_ids[] = {0, -1};
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 0, .sprite = 2, .index = 0, .mode = 0, .label = (&sb_k195), .param = (&sb_k190), .opcode = (&sb_k196), .x = 65.0, .y = 22.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 2, .index = 1, .mode = 0, .label = (&sb_k197), .param = (&sb_k191), .opcode = (&sb_k196), .x = 333.0, .y = 133.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 2, .index = 2, .mode = 0, .label = (&sb_k198), .param = (&sb_k192), .opcode = (&sb_k196), .x = 229.0, .y = 285.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 2, .index = 3, .mode = 0, .label = (&sb_k199), .param = (&sb_k193), .opcode = (&sb_k196), .x = 87.0, .y = 73.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_k43), .param = (&sb_k43), .opcode = (&sb_k196), .x = 80.0, .y = 315.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 5, .mode = 0, .label = (&sb_k48), .param = (&sb_k48), .opcode = (&sb_k196), .x = 222.0, .y = 241.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 7, .mode = 0, .label = (&sb_k50), .param = (&sb_k50), .opcode = (&sb_k196), .x = 213.0, .y = 246.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 8, .mode = 0, .label = (&sb_k51), .param = (&sb_k51), .opcode = (&sb_k196), .x = 404.0, .y = 45.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 2, .sprite = 1, .index = 0, .mode = 0, .label = (&sb_str_empty), .param = (&sb_str_empty), .opcode = (&sb_k200), .x = 312.0, .y = 296.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 3, .mode = 0, .label = (&sb_k46), .param = (&sb_k46), .opcode = (&sb_k196), .x = 368.0, .y = 333.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 6, .mode = 0, .label = (&sb_k49), .param = (&sb_k49), .opcode = (&sb_k196), .x = 354.0, .y = 219.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 2, .mode = 0, .label = (&sb_k45), .param = (&sb_k45), .opcode = (&sb_k196), .x = 401.0, .y = 307.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k44), .param = (&sb_k44), .opcode = (&sb_k196), .x = 211.0, .y = 306.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 4, .mode = 0, .label = (&sb_k47), .param = (&sb_k47), .opcode = (&sb_k196), .x = 389.0, .y = 250.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k52), .param = (&sb_k52), .opcode = (&sb_k201), .x = 0.0, .y = 3.0, .width = 478.0, .height = 269.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 1, .mode = 3, .label = (&sb_k57), .param = (&sb_k57), .opcode = (&sb_k201), .x = 290.0, .y = 1.0, .width = 132.0, .height = 266.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 2, .mode = 3, .label = (&sb_k58), .param = (&sb_k58), .opcode = (&sb_k201), .x = 0.0, .y = 0.0, .width = 284.0, .height = 266.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 3, .mode = 3, .label = (&sb_k60), .param = (&sb_k60), .opcode = (&sb_k201), .x = 294.0, .y = 50.0, .width = 146.0, .height = 246.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 4, .mode = 3, .label = (&sb_k61), .param = (&sb_k61), .opcode = (&sb_k201), .x = 92.0, .y = 116.0, .width = 146.0, .height = 246.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 5, .mode = 3, .label = (&sb_k150), .param = (&sb_k150), .opcode = (&sb_k201), .x = 293.0, .y = 159.0, .width = 135.0, .height = 124.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 6, .mode = 3, .label = (&sb_k151), .param = (&sb_k151), .opcode = (&sb_k201), .x = 194.0, .y = 135.0, .width = 146.0, .height = 229.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 7, .mode = 3, .label = (&sb_k185), .param = (&sb_k185), .opcode = (&sb_k201), .x = 337.0, .y = 122.0, .width = 144.0, .height = 242.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 8, .mode = 3, .label = (&sb_k186), .param = (&sb_k186), .opcode = (&sb_k201), .x = 273.0, .y = 197.0, .width = 199.0, .height = 207.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 1, .sprite = 0, .index = 9, .mode = 3, .label = (&sb_k187), .param = (&sb_k187), .opcode = (&sb_k201), .x = 11.0, .y = 113.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 4313},
  {4313, 128},
  {4441, 1263},
  {5704, 452608}
};
extern const uint8_t sb_asset_data[];
const SbProjectInfo sb_project = {
  .sprite_count = 3,
  .sprites = sb_sprites,
  .broadcast_count = 0,
  .broadcast_names = sb_broadcast_names,
  .broadcast_ids = sb_broadcast_ids,
  .backdrop_ids = sb_backdrop_ids,
  .has_edge_hats = false,
  .monitor_count = 24,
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
  .title = (&sb_k202),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
