// Minimal mouse jiggler for QMK, with RGB "rainbow while active" indicator
// (RGBLIGHT or RGB_MATRIX).
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Keeps the host from sleeping / locking with the smallest possible movement:
// every JIGGLER_INTERVAL_MS the pointer moves 1 px right, next time 1 px back left.
// The cursor looks still, so an external mouse can be used normally meanwhile
// (unlike circle-style jigglers that keep the pointer moving all the time).
//
// If RGBLIGHT (or, without it, RGB_MATRIX) is enabled, the LEDs cycle through
// all hues while the jiggler is on
// (regardless of the previous on/off state and mode). On stop, the RGB state
// (on/off, mode, hue, sat, val, speed) is restored exactly. Nothing is written to EEPROM.
//
// Usage:
//   rules.mk:   SRC += jiggler.c
//               DEFERRED_EXEC_ENABLE = yes
//               MOUSEKEY_ENABLE = yes        (or any feature providing MOUSE_ENABLE)
//   keymap.c:   #include "jiggler.h"
//               ... on your custom keycode press:  jiggler_start();
//               ... and stop it however you like, e.g. on any key press:
//                   if (record->event.pressed && jiggler_is_active()) jiggler_stop();
//
// Optional overrides in config.h (defaults shown):
//   #define JIGGLER_INTERVAL_MS 15000   // time between nudges
//   #define JIGGLER_STEP_PX     1       // nudge size
//   #define JIGGLER_RGB_STEP_MS 40      // hue step period (256 steps per cycle)
//   #define JIGGLER_RGB_SAT     255
//   #define JIGGLER_RGB_VAL     RGBLIGHT_LIMIT_VAL / RGB_MATRIX_MAXIMUM_BRIGHTNESS
//   #define JIGGLER_NO_RGB              // disable the RGB indicator
#pragma once

#include <stdbool.h>

void jiggler_start(void);
void jiggler_stop(void);
void jiggler_toggle(void);
bool jiggler_is_active(void);
