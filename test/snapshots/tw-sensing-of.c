#include "sb.h"

static SbValue sb_v0[3];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];
static SbValue sb_v2[1];
static SbList sb_l2[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,51,50};
static SbString sb_k0 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {95,115,116,97,103,101,95};
static SbString sb_k1 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {98,97,99,107,100,114,111,112,32,35};
static SbString sb_k2 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {112,97,115,115,32,98,97,99,107,100,114,111,112,32,35};
static SbString sb_k3 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {98,97,99,107,100,114,111,112,32,110,97,109,101};
static SbString sb_k4 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {66,97,99,107,100,114,111,112,32,110,97,109,101,32,116,101,115,116};
static SbString sb_k5 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {112,97,115,115,32,98,97,99,107,100,114,111,112,32,110,97,109,101};
static SbString sb_k6 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {118,111,108,117,109,101};
static SbString sb_k7 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {112,97,115,115,32,115,116,97,103,101,32,118,111,108,117,109,101};
static SbString sb_k8 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {86,97,114,105,97,98,108,101,32,105,110,32,115,116,97,103,101};
static SbString sb_k9 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {112,97,115,115,32,115,116,97,103,101,32,118,97,114,105,97,98,108,101};
static SbString sb_k10 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {84,101,115,116,32,115,112,114,105,116,101};
static SbString sb_k11 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {120,32,112,111,115,105,116,105,111,110};
static SbString sb_k12 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {112,97,115,115,32,120};
static SbString sb_k13 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {121,32,112,111,115,105,116,105,111,110};
static SbString sb_k14 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {112,97,115,115,32,121};
static SbString sb_k15 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {100,105,114,101,99,116,105,111,110};
static SbString sb_k16 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {112,97,115,115,32,100,105,114,101,99,116,105,111,110};
static SbString sb_k17 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {99,111,115,116,117,109,101,32,35};
static SbString sb_k18 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {112,97,115,115,32,99,111,115,116,117,109,101,32,35};
static SbString sb_k19 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {99,111,115,116,117,109,101,32,110,97,109,101};
static SbString sb_k20 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {67,111,115,116,117,109,101,32,110,97,109,101,32,116,101,115,116};
static SbString sb_k21 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {112,97,115,115,32,99,111,115,116,117,109,101,32,110,97,109,101};
static SbString sb_k22 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {115,105,122,101};
static SbString sb_k23 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {112,97,115,115,32,115,105,122,101};
static SbString sb_k24 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {112,97,115,115,32,118,111,108,117,109,101};
static SbString sb_k25 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {80,114,105,118,97,116,101,32,118,97,114,105,97,98,108,101,32,118,97,108,117,101};
static SbString sb_k26 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {112,97,115,115,32,112,114,105,118,97,116,101,32,118,97,114,105,97,98,108,101};
static SbString sb_k27 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {112,97,115,115,32,110,111,110,32,101,120,105,115,116,101,110,116,32,118,97,114,105,97,98,108,101};
static SbString sb_k28 = {26, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {112,97,115,115,32,78,69,32,98,97,99,107,100,114,111,112,32,35};
static SbString sb_k29 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {112,97,115,115,32,78,69,32,98,97,99,107,100,114,111,112,32,110,97,109,101};
static SbString sb_k30 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {112,97,115,115,32,78,69,32,118,111,108,117,109,101};
static SbString sb_k31 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {83,116,97,103,101,32,118,97,114,105,97,98,108,101};
static SbString sb_k32 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k32_c};
static const uint16_t sb_k33_c[] = {112,97,115,115,32,78,69,32,115,116,97,103,101,32,118,97,114,105,97,98,108,101};
static SbString sb_k33 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k33_c};
static const uint16_t sb_k34_c[] = {112,97,115,115,32,78,69,32,120};
static SbString sb_k34 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {112,97,115,115,32,78,69,32,121};
static SbString sb_k35 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};
static const uint16_t sb_k36_c[] = {112,97,115,115,32,78,69,32,100,105,114,101,99,116,105,111,110};
static SbString sb_k36 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k36_c};
static const uint16_t sb_k37_c[] = {112,97,115,115,32,78,69,32,99,111,115,116,117,109,101,32,35};
static SbString sb_k37 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k37_c};
static const uint16_t sb_k38_c[] = {112,97,115,115,32,78,69,32,99,111,115,116,117,109,101,32,110,97,109,101};
static SbString sb_k38 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k38_c};
static const uint16_t sb_k39_c[] = {112,97,115,115,32,78,69,32,115,105,122,101};
static SbString sb_k39 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k39_c};
static const uint16_t sb_k40_c[] = {80,114,105,118,97,116,101,32,118,97,114,105,97,98,108,101};
static SbString sb_k40 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k40_c};
static const uint16_t sb_k41_c[] = {112,97,115,115,32,78,69,32,112,114,105,118,97,116,101,32,118,97,114,105,97,98,108,101};
static SbString sb_k41 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k41_c};
static const uint16_t sb_k42_c[] = {101,110,100};
static SbString sb_k42 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k42_c};
static const uint16_t sb_k43_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k43 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k43_c};
static const uint16_t sb_k44_c[] = {109,121,32,118,97,114,105,97,98,108,101};
static SbString sb_k44 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k44_c};
static const uint16_t sb_k45_c[] = {68,121,110,97,109,105,99,32,110,111,110,45,101,120,105,115,116,101,110,116,32,115,112,114,105,116,101,32,110,97,109,101};
static SbString sb_k45 = {32, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k45_c};
static const uint16_t sb_k46_c[] = {83,116,97,103,101};
static SbString sb_k46 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k46_c};
static const uint16_t sb_k47_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k47 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k47_c};
static const uint16_t sb_k48_c[] = {83,112,114,105,116,101,50};
static SbString sb_k48 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k48_c};
static const uint16_t sb_k49_c[] = {99,111,115,116,117,109,101,50};
static SbString sb_k49 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k49_c};
static const uint16_t sb_k50_c[] = {99,111,115,116,117,109,101,51};
static SbString sb_k50 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k50_c};
static const uint16_t sb_k51_c[] = {99,111,115,116,117,109,101,52};
static SbString sb_k51 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k51_c};
static const uint16_t sb_k52_c[] = {100,97,116,97,95,118,97,114,105,97,98,108,101};
static SbString sb_k52 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k52_c};
static const uint16_t sb_k53_c[] = {84,101,115,116,32,115,112,114,105,116,101,58,32,80,114,105,118,97,116,101,32,118,97,114,105,97,98,108,101};
static SbString sb_k53 = {29, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k53_c};
static const uint16_t sb_k54_c[] = {116,119,45,115,101,110,115,105,110,103,45,111,102};
static SbString sb_k54 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k54_c};



static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k0)), false);
  if (sb_eq(sb_sensing_of(sb_str((&sb_k1)), SB_OF_BACKDROP_NUMBER, (&sb_k2)), sb_num(2.0))) {
    sb_say(self, sb_str((&sb_k3)), false);
  }
  if (sb_eq_plain(sb_sensing_of(sb_str((&sb_k1)), SB_OF_BACKDROP_NAME, (&sb_k4)), (&sb_k5))) {
    sb_say(self, sb_str((&sb_k6)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k1)), SB_OF_VOLUME, (&sb_k7)), sb_num(45.0))) {
    sb_say(self, sb_str((&sb_k8)), false);
  }
  if (sb_eq_plain(sb_v0[1], (&sb_k9))) {
    sb_say(self, sb_str((&sb_k10)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k11)), SB_OF_X, (&sb_k12)), sb_num(19.0))) {
    sb_say(self, sb_str((&sb_k13)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k11)), SB_OF_Y, (&sb_k14)), sb_num(20.0))) {
    sb_say(self, sb_str((&sb_k15)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k11)), SB_OF_DIRECTION, (&sb_k16)), sb_num(89.0))) {
    sb_say(self, sb_str((&sb_k17)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k11)), SB_OF_COSTUME_NUMBER, (&sb_k18)), sb_num(3.0))) {
    sb_say(self, sb_str((&sb_k19)), false);
  }
  if (sb_eq_plain(sb_sensing_of(sb_str((&sb_k11)), SB_OF_COSTUME_NAME, (&sb_k20)), (&sb_k21))) {
    sb_say(self, sb_str((&sb_k22)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k11)), SB_OF_SIZE, (&sb_k23)), sb_num(76.01))) {
    sb_say(self, sb_str((&sb_k24)), false);
  }
  if (sb_eq(sb_sensing_of(sb_str((&sb_k11)), SB_OF_VOLUME, (&sb_k7)), sb_num(14.3))) {
    sb_say(self, sb_str((&sb_k25)), false);
  }
  if (sb_eq_plain(sb_v2[0], (&sb_k26))) {
    sb_say(self, sb_str((&sb_k27)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k28)), false);
  }
  sb_v0[2] = sb_str(sb_str_join(sb_num_to_str(sb_random_num(1.0, 9.0, true)), sb_num_to_str(sb_random_num(1.0, 9.0, true))));
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_BACKDROP_NUMBER, (&sb_k2)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k29)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_BACKDROP_NAME, (&sb_k4)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k30)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_VOLUME, (&sb_k7)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k31)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_VARIABLE, (&sb_k32)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k33)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_X, (&sb_k12)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k34)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_Y, (&sb_k14)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k35)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_DIRECTION, (&sb_k16)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k36)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_COSTUME_NUMBER, (&sb_k18)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k37)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_COSTUME_NAME, (&sb_k20)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k38)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_SIZE, (&sb_k23)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k39)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_VOLUME, (&sb_k7)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k31)), false);
  }
  if (sb_eq(sb_sensing_of(sb_v0[2], SB_OF_VARIABLE, (&sb_k40)), sb_num(0.0))) {
    sb_say(self, sb_str((&sb_k41)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k29)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k30)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k31)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k33)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k34)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k35)), false);
  }
  if ((0.0 == 0.0)) {
    sb_say(self, sb_str((&sb_k36)), false);
  }
  sb_say(self, sb_str((&sb_k42)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k43), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0},
  {(&sb_k5), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[] = {
  {(&sb_k44), {0.0, (&sb_k9)}, false},
  {(&sb_k32), {0.0, (&sb_k9)}, false},
  {(&sb_k45), {0.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k46),
  .is_stage = true,
  .index = 0,
  .costume_count = 2,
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
  .volume = 45.0,
  .current_costume = 1,
  .rotation_style = 0,
  .layer_order = 0,
  .visible = true,
  .draggable = false,
  .tempo = 60.0,
  .video_transparency = 50.0
};

static const SbCostumeInfo sb_costumes1[] = {
  {(&sb_k47), -1, 0, 0.0, 0.0, 1.0, 0.0, 0.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k48),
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
  .x = 36.0,
  .y = 28.0,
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

static const SbCostumeInfo sb_costumes2[] = {
  {(&sb_k49), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0},
  {(&sb_k47), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0},
  {(&sb_k21), 1, 1, 44.5, 56.0, 2.0, 74.0, 86.0},
  {(&sb_k50), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0},
  {(&sb_k51), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds2[1];
static const SbVarInfo sb_vars2[] = {
  {(&sb_k40), {0.0, (&sb_k26)}, false}
};
static const SbListInfo sb_lists2[1];
static const SbScriptInfo sb_scripts2[1];
static const SbSpriteInfo sb_sprite2 = {
  .name = (&sb_k11),
  .is_stage = false,
  .index = 2,
  .costume_count = 5,
  .costumes = sb_costumes2,
  .sound_count = 0,
  .sounds = sb_sounds2,
  .var_count = 1,
  .vars = sb_vars2,
  .list_count = 0,
  .lists = sb_lists2,
  .script_count = 0,
  .scripts = sb_scripts2,
  .static_vars = sb_v2,
  .static_lists = sb_l2,
  .x = 19.0,
  .y = 20.0,
  .direction = 89.0,
  .size = 76.01,
  .volume = 14.3,
  .current_costume = 2,
  .rotation_style = 0,
  .layer_order = 1,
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
static const int32_t sb_backdrop_ids[] = {0, 1, -1};
static const SbMonitorInfo sb_monitors[] = {
  {.kind = 0, .sprite = 0, .index = 1, .mode = 0, .label = (&sb_k32), .param = (&sb_k32), .opcode = (&sb_k52), .x = 5.0, .y = 5.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 2, .index = 0, .mode = 0, .label = (&sb_k53), .param = (&sb_k40), .opcode = (&sb_k52), .x = 5.0, .y = 32.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true},
  {.kind = 0, .sprite = 0, .index = 2, .mode = 0, .label = (&sb_k45), .param = (&sb_k45), .opcode = (&sb_k52), .x = 5.0, .y = 59.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = true, .discrete = true}
};
static const SbAssetInfo sb_assets[] = {
  {0, 71},
  {71, 846},
  {917, 452608}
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
  .title = (&sb_k54),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
