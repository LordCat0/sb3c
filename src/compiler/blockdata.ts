import type { RuntimeSpec } from "./ir";
import { Ty } from "./types";

const POS_NUM = Ty.POS_INT | Ty.POS_FRAC | Ty.ZERO;

interface BlockInfo {
  spec: RuntimeSpec;
  inputs: string[];
}

interface BlockData {
  commands: Record<string, BlockInfo>;
  reporters: Record<string, BlockInfo>;
  effects: Record<string, number>;
  rotationStyles: Record<string, number>;
  ofProperties: Record<string, string>;
  currentUnits: Record<string, string>;
  ignored: string[];
}

export const blockData: BlockData = {
  // stack blocks whose inputs map one to one onto runtime arguments
  "commands": {
    "motion_movesteps": {
      "spec": { "fn": "sb_move_steps", "params": "Tn" },
      "inputs": ["STEPS"]
    },
    "motion_turnright": {
      "spec": { "fn": "sb_turn", "params": "Tn" },
      "inputs": ["DEGREES"]
    },
    "motion_turnleft": {
      "spec": { "fn": "sb_turn_left", "params": "Tn" },
      "inputs": ["DEGREES"]
    },
    "motion_goto": {
      "spec": { "fn": "sb_goto", "params": "Tv" },
      "inputs": ["TO"]
    },
    "motion_gotoxy": {
      "spec": { "fn": "sb_set_xy", "params": "Tnn" },
      "inputs": ["X", "Y"]
    },
    "motion_glideto": {
      "spec": { "fn": "sb_glide_to", "params": "TnvW", "yields": true },
      "inputs": ["SECS", "TO"]
    },
    "motion_glidesecstoxy": {
      "spec": { "fn": "sb_glide", "params": "TnnnW", "yields": true },
      "inputs": ["SECS", "X", "Y"]
    },
    "motion_pointindirection": {
      "spec": { "fn": "sb_set_direction", "params": "Tn" },
      "inputs": ["DIRECTION"]
    },
    "motion_pointtowards": {
      "spec": { "fn": "sb_point_towards", "params": "Tv" },
      "inputs": ["TOWARDS"]
    },
    "motion_changexby": {
      "spec": { "fn": "sb_change_x", "params": "Tn" },
      "inputs": ["DX"]
    },
    "motion_setx": {
      "spec": { "fn": "sb_set_x", "params": "Tn" },
      "inputs": ["X"]
    },
    "motion_changeyby": {
      "spec": { "fn": "sb_change_y", "params": "Tn" },
      "inputs": ["DY"]
    },
    "motion_sety": {
      "spec": { "fn": "sb_set_y", "params": "Tn" },
      "inputs": ["Y"]
    },
    "motion_ifonedgebounce": {
      "spec": { "fn": "sb_bounce_on_edge", "params": "T" },
      "inputs": []
    },

    "looks_say": {
      "spec": { "fn": "sb_say", "params": "Ty", "extra": ["false"] },
      "inputs": ["MESSAGE"]
    },
    "looks_think": {
      "spec": { "fn": "sb_say", "params": "Ty", "extra": ["true"] },
      "inputs": ["MESSAGE"]
    },
    "looks_sayforsecs": {
      "spec": {
        "fn": "sb_say_for",
        "params": "Tyn",
        "extra": ["false", "W"],
        "yields": true
      },
      "inputs": ["MESSAGE", "SECS"]
    },
    "looks_thinkforsecs": {
      "spec": {
        "fn": "sb_say_for",
        "params": "Tyn",
        "extra": ["true", "W"],
        "yields": true
      },
      "inputs": ["MESSAGE", "SECS"]
    },
    "looks_show": {
      "spec": { "fn": "sb_set_visible", "params": "T", "extra": ["true"] },
      "inputs": []
    },
    "looks_hide": {
      "spec": { "fn": "sb_set_visible", "params": "T", "extra": ["false"] },
      "inputs": []
    },
    "looks_switchcostumeto": {
      "spec": { "fn": "sb_set_costume", "params": "Tc" },
      "inputs": ["COSTUME"]
    },
    "looks_nextcostume": {
      "spec": { "fn": "sb_next_costume", "params": "T" },
      "inputs": []
    },
    "looks_switchbackdropto": {
      "spec": {
        "fn": "sb_set_backdrop",
        "params": "c",
        "extra": ["false", "false"]
      },
      "inputs": ["BACKDROP"]
    },
    "looks_switchbackdroptoandwait": {
      "spec": {
        "fn": "sb_set_backdrop",
        "params": "c",
        "extra": ["true", "W"],
        "yields": true
      },
      "inputs": ["BACKDROP"]
    },
    "looks_nextbackdrop": {
      "spec": { "fn": "sb_next_backdrop", "params": "" },
      "inputs": []
    },
    "looks_cleargraphiceffects": {
      "spec": { "fn": "sb_clear_effects", "params": "T" },
      "inputs": []
    },
    "looks_changesizeby": {
      "spec": { "fn": "sb_change_size", "params": "Tn" },
      "inputs": ["CHANGE"]
    },
    "looks_setsizeto": {
      "spec": { "fn": "sb_set_size", "params": "Tn" },
      "inputs": ["SIZE"]
    },

    "sound_play": {
      "spec": {
        "fn": "sb_play_sound",
        "params": "Tc",
        "extra": ["false", "false"]
      },
      "inputs": ["SOUND_MENU"]
    },
    "sound_playuntildone": {
      "spec": {
        "fn": "sb_play_sound",
        "params": "Tc",
        "extra": ["true", "W"],
        "yields": true
      },
      "inputs": ["SOUND_MENU"]
    },
    "sound_stopallsounds": {
      "spec": { "fn": "sb_stop_all_sounds", "params": "" },
      "inputs": []
    },
    "sound_cleareffects": {
      "spec": { "fn": "sb_clear_sound_effects", "params": "T" },
      "inputs": []
    },
    "sound_changevolumeby": {
      "spec": { "fn": "sb_change_volume", "params": "TnW", "yields": true },
      "inputs": ["VOLUME"]
    },
    "sound_setvolumeto": {
      "spec": { "fn": "sb_set_volume", "params": "TnW", "yields": true },
      "inputs": ["VOLUME"]
    },

    "control_wait": {
      "spec": { "fn": "sb_wait", "params": "nW", "yields": true },
      "inputs": ["DURATION"]
    },
    "control_delete_this_clone": {
      "spec": { "fn": "sb_delete_this_clone", "params": "T", "exits": true },
      "inputs": []
    },
    "control_clear_counter": {
      "spec": { "fn": "sb_clear_counter", "params": "" },
      "inputs": []
    },
    "control_incr_counter": {
      "spec": { "fn": "sb_incr_counter", "params": "" },
      "inputs": []
    },

    "sensing_askandwait": {
      "spec": { "fn": "sb_ask", "params": "TvW", "yields": true },
      "inputs": ["QUESTION"]
    },
    "sensing_resettimer": {
      "spec": { "fn": "sb_reset_timer", "params": "" },
      "inputs": []
    },

    "pen_clear": {
      "spec": { "fn": "sb_pen_clear", "params": "" },
      "inputs": []
    },
    "pen_stamp": {
      "spec": { "fn": "sb_pen_stamp", "params": "T" },
      "inputs": []
    },
    "pen_penDown": {
      "spec": { "fn": "sb_pen_down", "params": "T" },
      "inputs": []
    },
    "pen_penUp": {
      "spec": { "fn": "sb_pen_up", "params": "T" },
      "inputs": []
    },
    "pen_setPenColorToColor": {
      "spec": { "fn": "sb_pen_set_color", "params": "Tv" },
      "inputs": ["COLOR"]
    },
    "pen_changePenColorParamBy": {
      "spec": { "fn": "sb_pen_set_param", "params": "Tvn", "extra": ["true"] },
      "inputs": ["COLOR_PARAM", "VALUE"]
    },
    "pen_setPenColorParamTo": {
      "spec": { "fn": "sb_pen_set_param", "params": "Tvn", "extra": ["false"] },
      "inputs": ["COLOR_PARAM", "VALUE"]
    },
    "pen_changePenSizeBy": {
      "spec": { "fn": "sb_pen_change_size", "params": "Tn" },
      "inputs": ["SIZE"]
    },
    "pen_setPenSizeTo": {
      "spec": { "fn": "sb_pen_set_size", "params": "Tn" },
      "inputs": ["SIZE"]
    },
    "pen_setPenShadeToNumber": {
      "spec": { "fn": "sb_pen_set_shade", "params": "Tn" },
      "inputs": ["SHADE"]
    },
    "pen_changePenShadeBy": {
      "spec": { "fn": "sb_pen_change_shade", "params": "Tn" },
      "inputs": ["SHADE"]
    },
    "pen_setPenHueToNumber": {
      "spec": { "fn": "sb_pen_set_hue", "params": "Tn" },
      "inputs": ["HUE"]
    },
    "pen_changePenHueBy": {
      "spec": { "fn": "sb_pen_change_hue", "params": "Tn" },
      "inputs": ["HUE"]
    },

    "music_playDrumForBeats": {
      "spec": { "fn": "sb_music_play_drum", "params": "TvnW", "yields": true },
      "inputs": ["DRUM", "BEATS"]
    },
    "music_midiPlayDrumForBeats": {
      "spec": {
        "fn": "sb_music_play_drum_midi",
        "params": "TvnW",
        "yields": true
      },
      "inputs": ["DRUM", "BEATS"]
    },
    "music_restForBeats": {
      "spec": { "fn": "sb_music_rest", "params": "nW", "yields": true },
      "inputs": ["BEATS"]
    },
    "music_playNoteForBeats": {
      "spec": { "fn": "sb_music_play_note", "params": "TvnW", "yields": true },
      "inputs": ["NOTE", "BEATS"]
    },
    "music_setInstrument": {
      "spec": { "fn": "sb_music_set_instrument", "params": "Tv" },
      "inputs": ["INSTRUMENT"]
    },
    "music_midiSetInstrument": {
      "spec": { "fn": "sb_music_set_instrument_midi", "params": "Tv" },
      "inputs": ["INSTRUMENT"]
    },
    "music_setTempo": {
      "spec": { "fn": "sb_music_set_tempo", "params": "n" },
      "inputs": ["TEMPO"]
    },
    "music_changeTempo": {
      "spec": { "fn": "sb_music_change_tempo", "params": "n" },
      "inputs": ["TEMPO"]
    }
  },

  "reporters": {
    "motion_xposition": {
      "spec": {
        "fn": "sb_get_x",
        "params": "T",
        "result": "n",
        "resultTy": Ty.REAL,
        "frameStable": true
      },
      "inputs": []
    },
    "motion_yposition": {
      "spec": {
        "fn": "sb_get_y",
        "params": "T",
        "result": "n",
        "resultTy": Ty.REAL,
        "frameStable": true
      },
      "inputs": []
    },
    "motion_direction": {
      "spec": {
        "fn": "sb_get_direction",
        "params": "T",
        "result": "n",
        "resultTy": Ty.REAL,
        "frameStable": true
      },
      "inputs": []
    },
    "looks_size": {
      "spec": {
        "fn": "sb_get_size",
        "params": "T",
        "result": "n",
        "resultTy": Ty.REAL,
        "frameStable": true
      },
      "inputs": []
    },
    "sound_volume": {
      "spec": {
        "fn": "sb_get_volume",
        "params": "T",
        "result": "n",
        "resultTy": POS_NUM,
        "frameStable": true
      },
      "inputs": []
    },
    "control_get_counter": {
      "spec": {
        "fn": "sb_get_counter",
        "params": "",
        "result": "n",
        "resultTy": Ty.REAL,
        "frameStable": true
      },
      "inputs": []
    },
    "sensing_touchingobject": {
      "spec": {
        "fn": "sb_touching",
        "params": "Tv",
        "result": "b",
        "frameStable": true
      },
      "inputs": ["TOUCHINGOBJECTMENU"]
    },
    "sensing_touchingcolor": {
      "spec": {
        "fn": "sb_touching_color",
        "params": "Tv",
        "result": "b",
        "frameStable": true
      },
      "inputs": ["COLOR"]
    },
    "sensing_coloristouchingcolor": {
      "spec": {
        "fn": "sb_color_touching_color",
        "params": "Tvv",
        "result": "b",
        "frameStable": true
      },
      "inputs": ["COLOR", "COLOR2"]
    },
    "sensing_distanceto": {
      "spec": {
        "fn": "sb_distance_to",
        "params": "Tv",
        "result": "n",
        "resultTy": POS_NUM,
        "frameStable": true
      },
      "inputs": ["DISTANCETOMENU"]
    },
    "sensing_answer": {
      "spec": {
        "fn": "sb_answer",
        "params": "",
        "result": "s",
        "frameStable": true
      },
      "inputs": []
    },
    "sensing_keypressed": {
      "spec": {
        "fn": "sb_key_pressed",
        "params": "x",
        "result": "b",
        "frameStable": true
      },
      "inputs": ["KEY_OPTION"]
    },
    "sensing_mousedown": {
      "spec": {
        "fn": "sb_mouse_down",
        "params": "",
        "result": "b",
        "frameStable": true
      },
      "inputs": []
    },
    "sensing_mousex": {
      "spec": {
        "fn": "sb_mouse_x",
        "params": "",
        "result": "n",
        "resultTy": Ty.INT,
        "frameStable": true
      },
      "inputs": []
    },
    "sensing_mousey": {
      "spec": {
        "fn": "sb_mouse_y",
        "params": "",
        "result": "n",
        "resultTy": Ty.INT,
        "frameStable": true
      },
      "inputs": []
    },
    "sensing_loudness": {
      "spec": {
        "fn": "sb_loudness",
        "params": "",
        "result": "n",
        "resultTy": Ty.INT,
        "frameStable": true
      },
      "inputs": []
    },
    "sensing_loud": {
      "spec": {
        "fn": "sb_loud",
        "params": "",
        "result": "b",
        "frameStable": true
      },
      "inputs": []
    },
    "sensing_timer": {
      "spec": {
        "fn": "sb_timer",
        "params": "",
        "result": "n",
        "resultTy": POS_NUM
      },
      "inputs": []
    },
    "sensing_dayssince2000": {
      "spec": {
        "fn": "sb_days_since_2000",
        "params": "",
        "result": "n",
        "resultTy": POS_NUM
      },
      "inputs": []
    },
    "sensing_username": {
      "spec": {
        "fn": "sb_username",
        "params": "",
        "result": "s",
        "frameStable": true
      },
      "inputs": []
    },
    "music_getTempo": {
      "spec": {
        "fn": "sb_music_tempo",
        "params": "",
        "result": "n",
        "resultTy": POS_NUM,
        "frameStable": true
      },
      "inputs": []
    }
  },

  "effects": {
    "color": 0,
    "fisheye": 1,
    "whirl": 2,
    "pixelate": 3,
    "mosaic": 4,
    "brightness": 5,
    "ghost": 6
  },

  "rotationStyles": {
    "all around": 0,
    "left-right": 1,
    "don't rotate": 2
  },

  "ofProperties": {
    "x position": "SB_OF_X",
    "y position": "SB_OF_Y",
    "direction": "SB_OF_DIRECTION",
    "costume #": "SB_OF_COSTUME_NUMBER",
    "costume name": "SB_OF_COSTUME_NAME",
    "size": "SB_OF_SIZE",
    "volume": "SB_OF_VOLUME",
    "backdrop #": "SB_OF_BACKDROP_NUMBER",
    "background #": "SB_OF_BACKDROP_NUMBER",
    "backdrop name": "SB_OF_BACKDROP_NAME"
  },

  "currentUnits": {
    "year": "SB_CURRENT_YEAR",
    "month": "SB_CURRENT_MONTH",
    "date": "SB_CURRENT_DATE",
    "dayofweek": "SB_CURRENT_DAY_OF_WEEK",
    "hour": "SB_CURRENT_HOUR",
    "minute": "SB_CURRENT_MINUTE",
    "second": "SB_CURRENT_SECOND"
  },

  // blocks from old scratch versions that do nothing these days
  "ignored": [
    "motion_scroll_right",
    "motion_scroll_up",
    "motion_align_scene",
    "looks_hideallsprites",
    "looks_changestretchby",
    "looks_setstretchto",
    "sensing_userid"
  ]
};
