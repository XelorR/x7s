// Miryoku-RU keymap for X.Tips X7S (port of keychron/k11_max/jis_encoder/rgb/keymaps/miryoku_ru)
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* ---------------- Editing shortcuts ---------------- */

#define U_SC_WIN_INS 0  // Windows / Linux: Ctrl+Ins, Shift+Ins (default)
#define U_SC_WIN_CTRL 1 // Windows / Linux: Ctrl+C, Ctrl+V
#define U_SC_MAC 2      // macOS: Cmd+Z/X/C/V, Cmd+Shift+Z

#ifndef U_SHORTCUTS
#    define U_SHORTCUTS U_SC_WIN_INS
#endif

/* ---------------- Tap-hold ---------------- */

// Fallback term; real values per finger come from get_tapping_term() in keymap.c
#undef TAPPING_TERM
#define TAPPING_TERM 160
#ifndef TAPPING_TERM_PER_KEY
#    define TAPPING_TERM_PER_KEY
#endif

// Same-hand chord -> always tap (layout with L/R/* in keymap.c).
// Exception: LT(BUTTON) on Z and / as the held key, see get_chordal_hold() in keymap.c
#define CHORDAL_HOLD

// Ctrl/Alt/Gui (and thumbs): hold only when another key is tapped inside the term
#define PERMISSIVE_HOLD

// Shift: hold as soon as another key is pressed (selected per key in keymap.c)
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Flow Tap: fast typing -> tap. Per-finger values in get_flow_tap_term()
#define FLOW_TAP_TERM 150

// Quick tap 0: tap-then-hold gives hold (as in Miryoku), no autorepeat on tap-hold keys
#undef QUICK_TAP_TERM
#define QUICK_TAP_TERM 0

// Retro tapping only for home-row mods (see get_retro_tapping())
#define RETRO_TAPPING
#define RETRO_TAPPING_PER_KEY
// Neutralize lone Alt / Win flashes on retro tap (no Start menu / menu bar popping)
#define DUMMY_MOD_NEUTRALIZER_KEYCODE KC_F18
#define MODS_TO_NEUTRALIZE { MOD_BIT(KC_LEFT_ALT), MOD_BIT(KC_LEFT_GUI) }

/* ---------------- One-shot ---------------- */

// No one-shot mods / layers in this keymap
#define NO_ACTION_ONESHOT

/* ---------------- Combos ---------------- */

#undef COMBO_TERM
#define COMBO_TERM 50
#ifndef COMBO_SHOULD_TRIGGER // may already be defined in the keyboard config.h
#    define COMBO_SHOULD_TRIGGER
#endif

/* ---------------- Mouse keys (Miryoku defaults) ---------------- */

#undef MOUSEKEY_DELAY
#define MOUSEKEY_DELAY 0
#undef MOUSEKEY_INTERVAL
#define MOUSEKEY_INTERVAL 16
#undef MOUSEKEY_WHEEL_DELAY
#define MOUSEKEY_WHEEL_DELAY 0
#undef MOUSEKEY_MAX_SPEED
#define MOUSEKEY_MAX_SPEED 6
#undef MOUSEKEY_TIME_TO_MAX
#define MOUSEKEY_TIME_TO_MAX 64

// NB: keymap uses 16 layers (0..15) = the limit of the default 16-bit layer_state_t.
// Adding any layer requires: #define LAYER_STATE_32BIT

/* ---------------- RGB layer indicator (see "LED layer indicator" in keymap.c) ---------------- */

// 9 functions x 2 palettes (EN, RU) + 3 game slots
#undef RGBLIGHT_MAX_LAYERS
#define RGBLIGHT_MAX_LAYERS 21

// Steady light by default (the board's stock default is the blinking Christmas effect).
// Only matters on a fresh EEPROM; keymap.c also forces it at power-up without saving.
#undef RGBLIGHT_DEFAULT_MODE
#define RGBLIGHT_DEFAULT_MODE RGBLIGHT_MODE_STATIC_LIGHT

// Brightness of the layer colours follows the RGB value keys (UG_VALU/UG_VALD on MEDIA)
#define RGBLIGHT_LAYERS_RETAIN_VAL
#undef RGBLIGHT_DEFAULT_VAL
#define RGBLIGHT_DEFAULT_VAL 140
