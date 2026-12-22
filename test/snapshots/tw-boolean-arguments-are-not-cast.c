#include "sb.h"

static SbValue sb_v0[1];
static SbList sb_l0[1];
static SbValue sb_v1[1];
static SbList sb_l1[1];

static const uint16_t sb_k0_c[] = {72,97,105,33,33,33};
static SbString sb_k0 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k0_c};
static const uint16_t sb_k1_c[] = {112,97,115,115,32,100,105,100,32,110,111,116,32,99,97,115,116};
static SbString sb_k1 = {17, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k1_c};
static const uint16_t sb_k2_c[] = {102,97,105,108,32,119,97,115,32,99,97,115,116,101,100};
static SbString sb_k2 = {15, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k2_c};
static const uint16_t sb_k3_c[] = {112,108,97,110,32,49};
static SbString sb_k3 = {6, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k3_c};
static const uint16_t sb_k4_c[] = {101,110,100};
static SbString sb_k4 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k4_c};
static const uint16_t sb_k5_c[] = {98,97,99,107,100,114,111,112,49};
static SbString sb_k5 = {9, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k5_c};
static const uint16_t sb_k6_c[] = {112,111,112};
static SbString sb_k6 = {3, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k6_c};
static const uint16_t sb_k7_c[] = {109,121,32,118,97,114,105,97,98,108,101};
static SbString sb_k7 = {11, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k7_c};
static const uint16_t sb_k8_c[] = {83,116,97,103,101};
static SbString sb_k8 = {5, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k8_c};
static const uint16_t sb_k9_c[] = {99,111,115,116,117,109,101,49};
static SbString sb_k9 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k9_c};
static const uint16_t sb_k10_c[] = {99,111,115,116,117,109,101,50};
static SbString sb_k10 = {8, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k10_c};
static const uint16_t sb_k11_c[] = {77,101,111,119};
static SbString sb_k11 = {4, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k11_c};
static const uint16_t sb_k12_c[] = {83,112,114,105,116,101,49};
static SbString sb_k12 = {7, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k12_c};
static const uint16_t sb_k13_c[] = {116,119,45,98,111,111,108,101,97,110,45,97,114,103,117,109,101,110,116,115,45,97,114,101,45,110,111,116,45,99,97,115,116};
static SbString sb_k13 = {33, SB_STR_STATIC | SB_STR_NUM_KNOWN, NAN, sb_k13_c};

static void sb_p1_0(SbTarget *self, SbValue a0_0);

static void sb_p1_0(SbTarget *self, SbValue a0_0) {
  if (sb_eq_plain(a0_0, (&sb_k0))) {
    sb_say(self, sb_str((&sb_k1)), false);
  } else {
    sb_say(self, sb_str((&sb_k2)), false);
  }
}

static void sb_s1_0(SbTarget *self) {
  sb_say(self, sb_str((&sb_k3)), false);
  {
    if (sb_eq_plain(sb_str((&sb_k0)), (&sb_k0))) {
      sb_say(self, sb_str((&sb_k1)), false);
    } else {
      sb_say(self, sb_str((&sb_k2)), false);
    }
  }
  sb_say(self, sb_str((&sb_k4)), false);
}

static const SbCostumeInfo sb_costumes0[] = {
  {(&sb_k5), 0, 2, 241.0, 181.0, 4.0, 2.0, 2.0}
};
static const SbSoundInfo sb_sounds0[] = {
  {(&sb_k6), 1, 3}
};
static const SbVarInfo sb_vars0[] = {
  {(&sb_k7), {0.0, NULL}, false}
};
static const SbListInfo sb_lists0[1];
static const SbScriptInfo sb_scripts0[1];
static const SbSpriteInfo sb_sprite0 = {
  .name = (&sb_k8),
  .is_stage = true,
  .index = 0,
  .costume_count = 1,
  .costumes = sb_costumes0,
  .sound_count = 1,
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
  {(&sb_k9), 2, 2, 47.67898283004761, 49.699999964237215, 4.00298464981129, 95.17898101806641, 100.04156036376953},
  {(&sb_k10), 3, 2, 45.40780506134033, 52.699999964237215, 4.004012305474856, 91.90780944824219, 105.20907897949219}
};
static const SbSoundInfo sb_sounds1[] = {
  {(&sb_k11), 4, 3}
};
static const SbVarInfo sb_vars1[1];
static const SbListInfo sb_lists1[1];
static const SbScriptInfo sb_scripts1[] = {
  {.hat = SB_HAT_FLAG, .restart = true, .edge = false, .match = 0, .fn = sb_s1_0, .predicate = NULL}
};
static const SbSpriteInfo sb_sprite1 = {
  .name = (&sb_k12),
  .is_stage = false,
  .index = 1,
  .costume_count = 2,
  .costumes = sb_costumes1,
  .sound_count = 1,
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
  {71, 560},
  {631, 27413},
  {28044, 27231},
  {55275, 37420},
  {92695, 452608}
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
  .asset_count = 6,
  .assets = sb_assets,
  .asset_data = sb_asset_data,
  .font_asset = 5,
  .framerate = 30.0,
  .stage_width = 480,
  .stage_height = 360,
  .turbo = false,
  .fencing = true,
  .warp_timer = true,
  .misc_limits = true,
  .max_clones = 300,
  .list_limit = 200000,
  .title = (&sb_k13),
  .username = (&sb_str_empty)
};

__attribute__((used)) const char sb_watermark[] = "made with sb3c <version>";

int main(int argc, char **argv) {
  return sb_main(argc, argv);
}
