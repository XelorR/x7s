// Minimal mouse jiggler for QMK, with RGB "rainbow while active" indicator
// (RGBLIGHT or RGB_MATRIX).
// See jiggler.h for usage and options.
// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"
#include "jiggler.h"

#ifndef DEFERRED_EXEC_ENABLE
#    error "jiggler.c needs DEFERRED_EXEC_ENABLE = yes in rules.mk"
#endif
#ifndef MOUSE_ENABLE
#    error "jiggler.c needs a mouse HID interface (e.g. MOUSEKEY_ENABLE = yes)"
#endif

#ifndef JIGGLER_INTERVAL_MS
#    define JIGGLER_INTERVAL_MS 15000
#endif
#ifndef JIGGLER_STEP_PX
#    define JIGGLER_STEP_PX 1
#endif

#if !defined(JIGGLER_NO_RGB)
#    if defined(RGBLIGHT_ENABLE)
#        define JIGGLER_RGB
#        define J_IS_ENABLED rgblight_is_enabled
#        define J_GET_MODE rgblight_get_mode
#        define J_GET_HUE rgblight_get_hue
#        define J_GET_SAT rgblight_get_sat
#        define J_GET_VAL rgblight_get_val
#        define J_GET_SPEED rgblight_get_speed
#        define J_ENABLE rgblight_enable_noeeprom
#        define J_DISABLE rgblight_disable_noeeprom
#        define J_SET_MODE rgblight_mode_noeeprom
#        define J_SET_HSV rgblight_sethsv_noeeprom
#        define J_SET_SPEED rgblight_set_speed_noeeprom
#        define J_MODE_STATIC RGBLIGHT_MODE_STATIC_LIGHT
#        define J_MAX_VAL RGBLIGHT_LIMIT_VAL
#    elif defined(RGB_MATRIX_ENABLE)
#        define JIGGLER_RGB
#        define J_IS_ENABLED rgb_matrix_is_enabled
#        define J_GET_MODE rgb_matrix_get_mode
#        define J_GET_HUE rgb_matrix_get_hue
#        define J_GET_SAT rgb_matrix_get_sat
#        define J_GET_VAL rgb_matrix_get_val
#        define J_GET_SPEED rgb_matrix_get_speed
#        define J_ENABLE rgb_matrix_enable_noeeprom
#        define J_DISABLE rgb_matrix_disable_noeeprom
#        define J_SET_MODE rgb_matrix_mode_noeeprom
#        define J_SET_HSV rgb_matrix_sethsv_noeeprom
#        define J_SET_SPEED rgb_matrix_set_speed_noeeprom
#        define J_MODE_STATIC RGB_MATRIX_SOLID_COLOR
#        define J_MAX_VAL RGB_MATRIX_MAXIMUM_BRIGHTNESS
#    endif
#endif

#ifdef JIGGLER_RGB
#    ifndef JIGGLER_RGB_STEP_MS
#        define JIGGLER_RGB_STEP_MS 40
#    endif
#    ifndef JIGGLER_RGB_SAT
#        define JIGGLER_RGB_SAT 255
#    endif
#    ifndef JIGGLER_RGB_VAL
#        define JIGGLER_RGB_VAL J_MAX_VAL
#    endif
#endif

static deferred_token g_move_token = INVALID_DEFERRED_TOKEN;
static bool           g_move_right = true;

/* ---------------- Mouse ---------------- */

static void send_nudge(int8_t dx) {
    report_mouse_t r = {0};
    r.x              = dx;
    host_mouse_send(&r);
}

static uint32_t move_cb(uint32_t trigger_time, void *cb_arg) {
    send_nudge(g_move_right ? JIGGLER_STEP_PX : -JIGGLER_STEP_PX);
    g_move_right = !g_move_right;
    return JIGGLER_INTERVAL_MS;
}

/* ---------------- RGB indicator ---------------- */

#ifdef JIGGLER_RGB
static deferred_token g_rgb_token = INVALID_DEFERRED_TOKEN;
static uint8_t        g_rgb_hue   = 0;

static struct {
    bool    enabled;
    uint8_t mode, hue, sat, val, speed;
} g_saved;

static uint32_t rgb_cb(uint32_t trigger_time, void *cb_arg) {
    g_rgb_hue++;
    J_SET_HSV(g_rgb_hue, JIGGLER_RGB_SAT, JIGGLER_RGB_VAL);
    return JIGGLER_RGB_STEP_MS;
}

static void rgb_start(void) {
    g_saved.enabled = J_IS_ENABLED();
    g_saved.mode    = J_GET_MODE();
    g_saved.hue     = J_GET_HUE();
    g_saved.sat     = J_GET_SAT();
    g_saved.val     = J_GET_VAL();
    g_saved.speed   = J_GET_SPEED();

    g_rgb_hue = g_saved.hue;
    J_ENABLE();
    J_SET_MODE(J_MODE_STATIC);
    J_SET_HSV(g_rgb_hue, JIGGLER_RGB_SAT, JIGGLER_RGB_VAL);
    g_rgb_token = defer_exec(JIGGLER_RGB_STEP_MS, rgb_cb, NULL);
}

static void rgb_stop(void) {
    cancel_deferred_exec(g_rgb_token);
    g_rgb_token = INVALID_DEFERRED_TOKEN;

    // Restore everything in RAM only; EEPROM was never touched.
    J_ENABLE();
    J_SET_SPEED(g_saved.speed);
    J_SET_HSV(g_saved.hue, g_saved.sat, g_saved.val);
    J_SET_MODE(g_saved.mode);
    if (!g_saved.enabled) {
        J_DISABLE();
    }
}
#endif

/* ---------------- API ---------------- */

bool jiggler_is_active(void) {
    return g_move_token != INVALID_DEFERRED_TOKEN;
}

void jiggler_start(void) {
    if (jiggler_is_active()) return;
    g_move_right = true;
    g_move_token = defer_exec(JIGGLER_INTERVAL_MS, move_cb, NULL);
#ifdef JIGGLER_RGB
    rgb_start();
#endif
}

void jiggler_stop(void) {
    if (!jiggler_is_active()) return;
    cancel_deferred_exec(g_move_token);
    g_move_token = INVALID_DEFERRED_TOKEN;
    // Pointer ended 1 px right of where it started: bring it back.
    if (!g_move_right) send_nudge(-JIGGLER_STEP_PX);
#ifdef JIGGLER_RGB
    rgb_stop();
#endif
}

void jiggler_toggle(void) {
    if (jiggler_is_active()) {
        jiggler_stop();
    } else {
        jiggler_start();
    }
}
