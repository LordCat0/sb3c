#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[2];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {112,108,97,110,32,48};
static SbString sb_k0 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {101,110,100};
static SbString sb_k1 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k2 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {80,108,97,121,101,114,32,85,73,32,65,115,115,112,101,99,116,115};
static SbString sb_k3 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {66,117,116,116,111,110,32,79,112,116,105,111,110};
static SbString sb_k4 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {77,111,110,115,116,101,114,32,83,101,108,101,99,116,101,100};
static SbString sb_k5 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {77,101,110,117,32,79,112,116,105,111,110};
static SbString sb_k6 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {80,108,97,121,101,114,32,83,116,97,116,117,115};
static SbString sb_k7 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {66,97,116,116,108,101,32,58,32,73,110,32,65,116,116,97,99,107};
static SbString sb_k8 = {18, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {78,97,109,101,32,40,76,111,119,101,114,99,97,115,101,41,32,61,32};
static SbString sb_k9 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {102,114,105,115,107};
static SbString sb_k10 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {75,114,32,111,110,63};
static SbString sb_k11 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {121,101,115};
static SbString sb_k12 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {76,86};
static SbString sb_k13 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};
static const uint16_t sb_k14_c[] = {77,97,120,32,72,80};
static SbString sb_k14 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k14_c};
static const uint16_t sb_k15_c[] = {75,82};
static SbString sb_k15 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k15_c};
static const uint16_t sb_k16_c[] = {72,80};
static SbString sb_k16 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k16_c};
static const uint16_t sb_k17_c[] = {75,82,32,84,105,109,101,114};
static SbString sb_k17 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k17_c};
static const uint16_t sb_k18_c[] = {77,97,120,32,75,82,32,84,105,109,101,114};
static SbString sb_k18 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k18_c};
static const uint16_t sb_k19_c[] = {75,82,32,79,102,102,115,101,116};
static SbString sb_k19 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k19_c};
static const uint16_t sb_k20_c[] = {75,82,32,71,104,111,115,116};
static SbString sb_k20 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k20_c};
static const uint16_t sb_k21_c[] = {75,82,32,66,114,105,103,104,116,110,101,115,115};
static SbString sb_k21 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k21_c};
static const uint16_t sb_k22_c[] = {72,105,116,66,111,120,32,77,97,120,32,84,105,109,101};
static SbString sb_k22 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k22_c};
static const uint16_t sb_k23_c[] = {72,105,116,66,111,120,32,84,105,109,101,114};
static SbString sb_k23 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k23_c};
static const uint16_t sb_k24_c[] = {83,111,117,108,32,84,121,112,101};
static SbString sb_k24 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k24_c};
static const uint16_t sb_k25_c[] = {66,108,117,101};
static SbString sb_k25 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k25_c};
static const uint16_t sb_k26_c[] = {83,111,117,108,32,86,101,108};
static SbString sb_k26 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k26_c};
static const uint16_t sb_k27_c[] = {84,114,117,101,32,83,111,117,108,32,88};
static SbString sb_k27 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k27_c};
static const uint16_t sb_k28_c[] = {84,114,117,101,32,83,111,117,108,32,89};
static SbString sb_k28 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k28_c};
static const uint16_t sb_k29_c[] = {83,111,117,108,32,88,32,68,105,115};
static SbString sb_k29 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k29_c};
static const uint16_t sb_k30_c[] = {83,111,117,108,32,89,32,68,105,115};
static SbString sb_k30 = {10, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k30_c};
static const uint16_t sb_k31_c[] = {80,108,97,121,101,114,32,84,117,114,110,32,102,105,114,115,116,32,116,121,112,101};
static SbString sb_k31 = {22, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k31_c};
static const uint16_t sb_k32_c[] = {77,101,110,117,32,83,111,117,108,32,71,108,105,100,101,32,83,112,101,101,100};
static SbString sb_k32 = {21, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k32_c};
static const uint16_t sb_k33_c[] = {80,108,97,121,101,114,32,87,101,97,112,111,110};
static SbString sb_k33 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k33_c};
static const uint16_t sb_k34_c[] = {83,116,97,114,116,32,117,112,32,109,101,110,117,32,116,101,120,116,32,99,104,101,99,107};
static SbString sb_k34 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k34_c};
static const uint16_t sb_k35_c[] = {76,111,97,100,101,100,32,109,101,110,117,32,116,101,120,116,32,97,108,114,101,97,100,121,63};
static SbString sb_k35 = {25, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k35_c};
static const uint16_t sb_k36_c[] = {89,101,115};
static SbString sb_k36 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k36_c};
static const uint16_t sb_k37_c[] = {76,111,97,100,101,100,32,83,112,101,101,99,104,32,116,101,120,116,32,97,108,114,101,97,100,121,63};
static SbString sb_k37 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k37_c};
static const uint16_t sb_k38_c[] = {65,116,116,97,99,107,32,79,114,100,101,114};
static SbString sb_k38 = {12, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k38_c};
static const uint16_t sb_k39_c[] = {77,97,120,32,76,105,115,116,32,77,101,110,117};
static SbString sb_k39 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k39_c};
static const uint16_t sb_k40_c[] = {66,108,117,101,32,83,111,117,108,32,100,105,114,101,99,116,105,111,110};
static SbString sb_k40 = {19, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k40_c};
static const uint16_t sb_k41_c[] = {100,111,119,110};
static SbString sb_k41 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k41_c};
static const uint16_t sb_k42_c[] = {77,111,118,105,110,103,63};
static SbString sb_k42 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k42_c};
static const uint16_t sb_k43_c[] = {78,111};
static SbString sb_k43 = {2, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k43_c};
static const uint16_t sb_k44_c[] = {71,114,97,100,101,110,116,32,71,104,111,115,116};
static SbString sb_k44 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k44_c};
static const uint16_t sb_k45_c[] = {73,116,101,109,32,80,97,103,101};
static SbString sb_k45 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k45_c};
static const uint16_t sb_k46_c[] = {80,114,101,118,32,73,116,101,109,32,80,97,103,101};
static SbString sb_k46 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k46_c};
static const uint16_t sb_k47_c[] = {65,99,99,117,114,97,99,121};
static SbString sb_k47 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k47_c};
static const uint16_t sb_k48_c[] = {87,101,97,112,111,110,32,68,97,109,97,103,101};
static SbString sb_k48 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k48_c};
static const uint16_t sb_k49_c[] = {80,108,97,116,102,111,114,109,32,68,105,115,32,88};
static SbString sb_k49 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k49_c};
static const uint16_t sb_k50_c[] = {80,108,97,116,102,111,114,109,32,68,105,115,32,89};
static SbString sb_k50 = {14, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k50_c};
static const uint16_t sb_k51_c[] = {83,104,111,119,32,77,111,110,115,116,101,114,32,72,80,32,98,97,114,63};
static SbString sb_k51 = {20, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k51_c};
static const uint16_t sb_k52_c[] = {67,117,114,114,101,110,116,32,73,110,118,105,110,99,105,98,105,108,105,116,121,32,102,114,97,109,101};
static SbString sb_k52 = {27, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k52_c};
static const uint16_t sb_k53_c[] = {73,110,118,105,110,99,105,98,105,108,105,116,121,32,102,114,97,109,101,115,32,77,97,120};
static SbString sb_k53 = {24, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k53_c};
static const uint16_t sb_k54_c[] = {83,116,97,103,101};
static SbString sb_k54 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k54_c};
static const uint16_t sb_k55_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k55 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k55_c};
static const uint16_t sb_k56_c[] = {118,97,114,105,97,98,108,101};
static SbString sb_k56 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k56_c};
static const uint16_t sb_k57_c[] = {40,83,112,114,105,116,101,41,32,68,105,103,105,116,32,50};
static SbString sb_k57 = {16, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k57_c};
static const uint16_t sb_k58_c[] = {84,101,120,116};
static SbString sb_k58 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k58_c};
static const uint16_t sb_k59_c[] = {100,97,116,97,95,108,105,115,116,99,111,110,116,101,110,116,115};
static SbString sb_k59 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k59_c};
static const uint16_t sb_k60_c[] = {115,101,110,115,105,110,103,95,116,105,109,101,114};
static SbString sb_k60 = {13, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k60_c};
static const uint16_t sb_k61_c[] = {116,119,45,114,101,112,101,97,116,45,112,114,111,99,101,100,117,114,101,45,114,101,112,111,114,116,101,114,45,105,110,102,105,110,105,116,101,45,97,110,97,108,121,122,101,114,45,108,111,111,112};
static SbString sb_k61 = {51, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k61_c};

static void sb_p1_0w(SbTarget *self);
static double sb_p1_1w(SbTarget *self);

static void sb_p1_0w(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = self->vars[0].d;
  double r2 = 0.0;
  {
    r2 = 0.0;
    goto x2;
    x2: ;
  }
  for (int64_t i0 = sb_repeat_count(r2); i0 > 0; i0--) {
    v0 += 1.0;
    if (sb_warp_busy(laps)) {
      self->vars[0].d = v0;
      sb_warp_stuck();
      v0 = self->vars[0].d;
    }
  }
  self->vars[0].d = v0;
}

static double sb_p1_1w(SbTarget *self) {
  double t0 = 0.0;
  return t0;
  return 0.0;
}

static void sb_s1_0(SbTarget *self) {
  SB_LAPS(laps);
  double v0;
  v0 = self->vars[0].d;
  sb_say(self, sb_str((&sb_k0)), false);
  sb_warp_begin();
  {
    double r2 = 0.0;
    {
      r2 = 0.0;
      goto x2;
      x2: ;
    }
    for (int64_t i0 = sb_repeat_count(r2); i0 > 0; i0--) {
      v0 += 1.0;
      if (sb_warp_busy(laps)) {
        self->vars[0].d = v0;
        sb_warp_stuck();
        v0 = self->vars[0].d;
      }
    }
  }
  sb_say(self, sb_str((&sb_k1)), false);
  self->vars[0].d = v0;
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k2), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[1];
static const SbVarInfo sb_vars0[1];
static const SbConst sb_items0_0[] = {
  {0.0, (&sb_k4)}, {1.0, NULL}, {0.0, (&sb_k5)}, {1.0, NULL}, {0.0, (&sb_k6)}, {1.0, NULL}, {0.0, (&sb_k7)}, {0.0, (&sb_k8)}, {0.0, (&sb_k9)}, {0.0, (&sb_k10)}, {0.0, (&sb_k11)}, {0.0, (&sb_k12)}, {0.0, (&sb_k13)}, {19.0, NULL}, {0.0, (&sb_k14)}, {92.0, NULL},
  {0.0, (&sb_k15)}, {92.0, NULL}, {0.0, (&sb_k16)}, {92.0, NULL}, {0.0, (&sb_k17)}, {25.0, NULL}, {0.0, (&sb_k18)}, {25.0, NULL}, {0.0, (&sb_k19)}, {0.0, NULL}, {0.0, (&sb_k20)}, {0.0, NULL}, {0.0, (&sb_k21)}, {0.0, NULL}, {0.0, (&sb_k22)}, {0.0, NULL},
  {0.0, (&sb_k23)}, {0.0, NULL}, {0.0, (&sb_k24)}, {0.0, (&sb_k25)}, {0.0, (&sb_k26)}, {0.0, NULL}, {0.0, (&sb_k27)}, {0.0, NULL}, {0.0, (&sb_k28)}, {(-134.0), NULL}, {0.0, (&sb_k29)}, {0.0, NULL}, {0.0, (&sb_k30)}, {57.0, NULL}, {0.0, (&sb_k31)}, {0.0, NULL},
  {0.0, (&sb_k32)}, {1.0, NULL}, {0.0, (&sb_k33)}, {1.0, NULL}, {0.0, (&sb_k34)}, {0.0, NULL}, {0.0, (&sb_k35)}, {0.0, (&sb_k36)}, {0.0, (&sb_k37)}, {0.0, NULL}, {0.0, (&sb_k38)}, {0.0, NULL}, {0.0, (&sb_k39)}, {0.0, NULL}, {0.0, (&sb_k40)}, {0.0, (&sb_k41)},
  {0.0, (&sb_k42)}, {0.0, (&sb_k43)}, {0.0, (&sb_k44)}, {100.0, NULL}, {0.0, (&sb_k45)}, {0.0, NULL}, {0.0, (&sb_k46)}, {0.0, NULL}, {0.0, (&sb_k47)}, {0.0, NULL}, {0.0, (&sb_k48)}, {100.0, NULL}, {0.0, (&sb_k49)}, {0.0, (&sb_str_empty)}, {0.0, (&sb_k50)}, {0.0, (&sb_str_empty)},
  {0.0, (&sb_k51)}, {0.0, (&sb_k43)}, {0.0, (&sb_k52)}, {0.0, NULL}, {0.0, (&sb_k53)}, {0.0, NULL}
};
static const SbListInfo sb_lists0[] = {
  {(&sb_k3), sb_items0_0, NULL, 86}
};
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k54),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 0,
  .sounds = sb_sounds0,
  .var_count = 0,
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
  {(&sb_k55), 0, 2, 1.0, 1.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds1[1];
static const SbVarInfo sb_vars1[] = {
  {(&sb_k56), {0.0, NULL}, false},
  {(&sb_k57), {0.0, NULL}, false}
};
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k58),
  .is_stage = false,
  .index = 1,
  .costume_count = 1,
  .costumes = sb_costumes1,
  .sound_count = 0,
  .sounds = sb_sounds1,
  .var_count = 2,
  .vars = sb_vars1,
  .list_count = 0,
  .lists = sb_lists1,
  .script_count = 1,
  .scripts = sb_scripts1,
  .static_vars = sb_v1,
  .static_lists = sb_l1,
  .x = 0.0,
  .y = 0.0,
  .direction = 0.0,
  .size = 0.0,
  .volume = 40.0,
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
  {.kind = 1, .sprite = 0, .index = 0, .mode = 3, .label = (&sb_k3), .param = (&sb_k3), .opcode = (&sb_k59), .x = 0.0, .y = 0.0, .width = 171.0, .height = 333.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true},
  {.kind = 2, .sprite = 0, .index = 0, .mode = 0, .label = (&sb_str_empty), .param = (&sb_str_empty), .opcode = (&sb_k60), .x = 0.0, .y = 0.0, .width = 0.0, .height = 0.0, .slider_min = 0.0, .slider_max = 100.0, .visible = false, .discrete = true}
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
  .title = (&sb_k61),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
