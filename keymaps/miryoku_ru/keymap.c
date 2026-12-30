// Miryoku-RU keymap for X.Tips X7S — port of the reference implementation
// (keychron/k11_max/jis_encoder/rgb/keymaps/miryoku_ru, see PORTING.md there).
// Class A (3+3 thumbs), column-staggered, core keys only: the 3x5+3 core is ported,
// the board extras of the reference do not exist here.
// Miryoku (plain Colemak instead of the default Colemak-DH, ' instead of ;) + QWERTY
// "extra" for ЙЦУКЕН, shortcuts by base positions, HRM with Chordal Hold / Flow Tap,
// Colemak TAP (training layer), gaming layers.
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "jiggler.h"

// 3x5 + 3 thumbs per side (x7s has 2 unused matrix slots on each side of the bottom row)
#ifndef LAYOUT_split_3x5_3
#    define LAYOUT_split_3x5_3(                                   \
        k00, k01, k02, k03, k04, k05, k06, k07, k08, k09,        \
        k10, k11, k12, k13, k14, k15, k16, k17, k18, k19,        \
        k20, k21, k22, k23, k24, k25, k26, k27, k28, k29,        \
        t0, t1, t2, t3, t4, t5)                                  \
        LAYOUT(                                                  \
            k00, k01, k02, k03, k04, k05, k06, k07, k08, k09,    \
            k10, k11, k12, k13, k14, k15, k16, k17, k18, k19,    \
            k20, k21, k22, k23, k24, k25, k26, k27, k28, k29,    \
            XXXXXXX, XXXXXXX, t0, t1, t2, t3, t4, t5, XXXXXXX, XXXXXXX)
#endif
// Extra indirection so that helper macros (THUMBS_HOLD) expand before arg counting
#define X7S_LAYOUT(...) LAYOUT_split_3x5_3(__VA_ARGS__)

/* ========================================================================== */
/* Layers                                                                     */
/* ========================================================================== */
// Same order as the reference (BASE 0, TAP 1). The X7S has no Mac/Win switch, so the
// order is not required by hardware here; it is kept to stay identical to the reference.
// Order matters: QMK picks the highest active layer, default layers included.
// GAME is a default layer, so it must sit below FUN / GMFN.
// SHORTCUT must be above EXTRA but below every momentary layer.
enum layers {
    U_BASE,     // 0: Colemak + HRM (OS: US)
    U_TAP,      // 1: Colemak, no tap-hold (training layer; ortho / col-staggered rule)
    U_EXTRA,    // QWERTY + HRM (OS: RU -> ЙЦУКЕН)
    U_GAME,     // gaming (default layer, entered by combo)
    U_SHORTCUT, // copy of BASE, auto-on while Ctrl/Alt/Gui is active on EXTRA
    U_BUTTON,
    U_NAV,
    U_NAV_E,    // overlay: NAV + EXTRA (Russian Caps Word)
    U_MOUSE,
    U_MEDIA,
    U_NUM,
    U_NUM_E,    // overlay: NUM + EXTRA (; -> $)
    U_SYM,
    U_SYM_E,    // overlay: SYM + EXTRA (: -> ^)
    U_FUN,
    U_GMFN,     // gaming function layer
};

#define LBIT(l) ((layer_state_t)1 << (l))

/* ========================================================================== */
/* Keycodes                                                                   */
/* ========================================================================== */
enum custom_keycodes {
    LANG_US = SAFE_RANGE, // switch OS to US (chord depends on g_lang_scheme)
    LANG_RU,              // switch OS to RU (chord depends on g_lang_scheme)
    TO_US_BASE,           // US + default BASE
    TO_RU_EXTRA,          // RU + default EXTRA
    CW_RU,                // Caps Word that treats ;'[],.` as letters
    GAME_ENTER,           // go to GAME (combo on BASE / EXTRA / TAP)
    GAME_EXIT,            // leave GAME back to the previous alpha layer
    TAP_EXIT,             // leave TAP back to the previous alpha layer (combo on TAP)
    JIGGLE,               // mouse jiggler (jiggler.c): tap to start, any key stops
    LNG_CSP,              // OS language shortcut scheme: Ctrl+Space for both US and RU
    LNG_CSF,              // scheme: Ctrl+Shift+8 (US) / Ctrl+Shift+7 (RU), the default
    LNG_WSP,              // scheme: Win+Space for both US and RU
};

// What the OS expects for switching the input language. Selected on MEDIA (left index
// column: T / G / B positions). Kept in RAM only, so every power-up starts with the
// default Ctrl+Shift+8 / Ctrl+Shift+7 configured on the main machines.
typedef enum {
    LANG_SCHEME_CTRL_SHIFT, // default: C-S-8 = US, C-S-7 = RU
    LANG_SCHEME_CTRL_SPACE, // mobile / iPad / macOS: one toggle shortcut
    LANG_SCHEME_WIN_SPACE,  // Windows machines with the stock toggle
} lang_scheme_t;

#define U_NA KC_NO // present but not available for use
#define U_NU KC_NO // available but not used

// Editing shortcuts, selected by U_SHORTCUTS in config.h
#if U_SHORTCUTS == U_SC_MAC
#    define U_UND G(KC_Z)
#    define U_CUT G(KC_X)
#    define U_CPY G(KC_C)
#    define U_PST G(KC_V)
#    define U_RDO G(S(KC_Z))
#    define U_TPRV G(S(KC_LBRC)) // previous tab (class B ports only, unused here)
#    define U_TNXT G(S(KC_RBRC)) // next tab
#    define U_PSCR G(S(KC_4))    // area screenshot (class B ports only, unused here)
#else
#    define U_UND C(KC_Z)
#    define U_RDO C(KC_Y)
#    define U_TPRV C(KC_PGUP)
#    define U_TNXT C(KC_PGDN)
#    define U_PSCR KC_PSCR
#    if U_SHORTCUTS == U_SC_WIN_CTRL
#        define U_CUT C(KC_X)
#        define U_CPY C(KC_C)
#        define U_PST C(KC_V)
#    else // U_SC_WIN_INS: Ctrl/Shift+Ins also work in terminals
#        define U_CUT C(KC_X)
#        define U_CPY C(KC_INS)
#        define U_PST S(KC_INS)
#    endif
#endif

/* ========================================================================== */
/* Tap dances (Miryoku: double tap to lock default layer / reset)             */
/* ========================================================================== */
enum {
    U_TD_BOOT,
    U_TD_U_BASE,
    U_TD_U_EXTRA,
    U_TD_U_TAP,
    U_TD_U_NAV,
    U_TD_U_MOUSE,
    U_TD_U_MEDIA,
    U_TD_U_NUM,
    U_TD_U_SYM,
    U_TD_U_FUN,
};

#define TD_BOOT TD(U_TD_BOOT)
#define TD_BASE TD(U_TD_U_BASE)
#define TD_EXTR TD(U_TD_U_EXTRA)
#define TD_TAP TD(U_TD_U_TAP)
#define TD_NAV TD(U_TD_U_NAV)
#define TD_MOUS TD(U_TD_U_MOUSE)
#define TD_MEDI TD(U_TD_U_MEDIA)
#define TD_NUM TD(U_TD_U_NUM)
#define TD_SYM TD(U_TD_U_SYM)
#define TD_FUN TD(U_TD_U_FUN)

/* ========================================================================== */
/* Keymap                                                                     */
/* ========================================================================== */
#define THUMBS_HOLD \
    LT(U_MEDIA, KC_ESC), LT(U_NAV, KC_SPC), LT(U_MOUSE, KC_TAB), LT(U_SYM, KC_ENT), LT(U_NUM, KC_BSPC), LT(U_FUN, KC_DEL)

// Alpha layers. LAYER_BASE is used for BASE and SHORTCUT, LAYER_TAP is the same letters
// without tap-holds (ortho / col-staggered rule: TAP is a Colemak training layer).
// Core keys only, so ' replaces ; on the right pinky top row (Miryoku style); ; is on NUM.
// Exactly one pair of LAYER_BASE / LAYER_TAP must be active. To switch, comment one block
// out and uncomment the other. See readme, "Using your own alpha layout".

// Colemak (active). Miryoku defaults to Colemak-DH.
#define LAYER_BASE X7S_LAYOUT( \
    KC_Q,               KC_W,          KC_F,          KC_P,          KC_G,     KC_J,     KC_L,          KC_U,          KC_Y,           KC_QUOT, \
    LGUI_T(KC_A),       LALT_T(KC_R),  LCTL_T(KC_S),  LSFT_T(KC_T),  KC_D,     KC_H,     LSFT_T(KC_N),  LCTL_T(KC_E),  LALT_T(KC_I),   LGUI_T(KC_O), \
    LT(U_BUTTON, KC_Z), ALGR_T(KC_X),  KC_C,          KC_V,          KC_B,     KC_K,     KC_M,          KC_COMM,       ALGR_T(KC_DOT), LT(U_BUTTON, KC_SLSH), \
    THUMBS_HOLD)
#define LAYER_TAP X7S_LAYOUT( \
    KC_Q,    KC_W,    KC_F,    KC_P,    KC_G,       KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, \
    KC_A,    KC_R,    KC_S,    KC_T,    KC_D,       KC_H,    KC_N,    KC_E,    KC_I,    KC_O, \
    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,       KC_K,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, \
                      KC_ESC,  KC_SPC,  KC_TAB,     KC_ENT,  KC_BSPC, KC_DEL)

// Colemak-DH, matrix version (the Miryoku default, no angle mod).
/*
#define LAYER_BASE X7S_LAYOUT( \
    KC_Q,               KC_W,          KC_F,          KC_P,          KC_B,     KC_J,     KC_L,          KC_U,          KC_Y,           KC_QUOT, \
    LGUI_T(KC_A),       LALT_T(KC_R),  LCTL_T(KC_S),  LSFT_T(KC_T),  KC_G,     KC_M,     LSFT_T(KC_N),  LCTL_T(KC_E),  LALT_T(KC_I),   LGUI_T(KC_O), \
    LT(U_BUTTON, KC_Z), ALGR_T(KC_X),  KC_C,          KC_D,          KC_V,     KC_K,     KC_H,          KC_COMM,       ALGR_T(KC_DOT), LT(U_BUTTON, KC_SLSH), \
    THUMBS_HOLD)
#define LAYER_TAP X7S_LAYOUT( \
    KC_Q,    KC_W,    KC_F,    KC_P,    KC_B,       KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT, \
    KC_A,    KC_R,    KC_S,    KC_T,    KC_G,       KC_M,    KC_N,    KC_E,    KC_I,    KC_O, \
    KC_Z,    KC_X,    KC_C,    KC_D,    KC_V,       KC_K,    KC_H,    KC_COMM, KC_DOT,  KC_SLSH, \
                      KC_ESC,  KC_SPC,  KC_TAB,     KC_ENT,  KC_BSPC, KC_DEL)
*/

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [U_BASE] = LAYER_BASE,

    // Same letters as BASE, no tap-hold. Thumbs: Miryoku TAP (Esc Space Tab | Enter Bspc Del).
    // Entered by tap dance (TD_TAP), left by the q + ' combo (both top-row pinky keys).
    [U_TAP] = LAYER_TAP,

    // Plain QWERTY with ; in place (= Ж in ЙЦУКЕН). Same HRM / LT positions as BASE.
    [U_EXTRA] = X7S_LAYOUT(
        KC_Q,               KC_W,          KC_E,          KC_R,          KC_T,     KC_Y,     KC_U,          KC_I,          KC_O,           KC_P,
        LGUI_T(KC_A),       LALT_T(KC_S),  LCTL_T(KC_D),  LSFT_T(KC_F),  KC_G,     KC_H,     LSFT_T(KC_J),  LCTL_T(KC_K),  LALT_T(KC_L),   LGUI_T(KC_SCLN),
        LT(U_BUTTON, KC_Z), ALGR_T(KC_X),  KC_C,          KC_V,          KC_B,     KC_N,     KC_M,          KC_COMM,       ALGR_T(KC_DOT), LT(U_BUTTON, KC_SLSH),
        THUMBS_HOLD),

    // Core: WASD-style left hand shifted one column right, arrows on the right.
    // Thumbs: Alt / Space / GMFN | Enter / Space / FUN.
    [U_GAME] = X7S_LAYOUT(
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,       U_NA,    U_NA,    KC_UP,   U_NA,    KC_TAB,
        KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,       U_NA,    KC_LEFT, KC_DOWN, KC_RGHT, KC_RSFT,
        KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,       U_NA,    U_NA,    U_NA,    U_NA,    KC_RCTL,
                          KC_LALT, KC_SPC,  MO(U_GMFN), KC_ENT,  KC_SPC,  MO(U_FUN)),

    // Switched on automatically while Ctrl / Alt / Gui is held on EXTRA
    [U_SHORTCUT] = LAYER_BASE,

    // Miryoku default: undo / cut / copy / paste / redo (mirrored on both halves,
    // so hold Z or / and press with the opposite hand), mods on the home row
    [U_BUTTON] = X7S_LAYOUT(
        U_UND,   U_CUT,   U_CPY,   U_PST,   U_RDO,      U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, U_NA,       U_NA,    KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        U_UND,   U_CUT,   U_CPY,   U_PST,   U_RDO,      U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
                          MS_BTN3, MS_BTN1, MS_BTN2,    MS_BTN2, MS_BTN1, MS_BTN3),

    [U_NAV] = X7S_LAYOUT(
        TD_BOOT, TD_TAP,  TD_EXTR, TD_BASE, U_NA,       U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, U_NA,       CW_TOGG, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT,
        KC_DEL,  KC_ALGR, TD_NUM,  TD_NAV,  U_NA,       KC_INS,  KC_HOME, KC_PGDN, KC_PGUP, KC_END,
                          U_NA,    U_NA,    U_NA,       KC_ENT,  KC_BSPC, KC_DEL),

    [U_NAV_E] = X7S_LAYOUT(
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,    CW_RU,   _______, _______, _______, _______,
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
                          _______, _______, _______,    _______, _______, _______),

    [U_MOUSE] = X7S_LAYOUT(
        TD_BOOT, TD_TAP,  TD_EXTR, TD_BASE, U_NA,       U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, U_NA,       JIGGLE,  MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT,
        KC_DEL,  KC_ALGR, TD_SYM,  TD_MOUS, U_NA,       U_NU,    MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR,
                          U_NA,    U_NA,    U_NA,       MS_BTN2, MS_BTN1, MS_BTN3),

    // Left index column: OS language shortcut scheme (T: Ctrl+Space, G: Ctrl+Shift+8/7
    // default, B: Win+Space). No wireless hosts on this board: bottom-right row unused.
    [U_MEDIA] = X7S_LAYOUT(
        TD_BOOT, TD_TAP,  TD_EXTR, TD_BASE, LNG_CSP,    UG_TOGG, UG_NEXT, UG_HUEU, UG_SATU, UG_VALU,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, LNG_CSF,    U_NU,    KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
        KC_DEL,  KC_ALGR, TD_FUN,  TD_MEDI, LNG_WSP,    U_NU,    U_NU,    U_NU,    U_NU,    U_NU,
                          U_NA,    U_NA,    U_NA,       KC_MSTP, KC_MPLY, KC_MUTE),

    [U_NUM] = X7S_LAYOUT(
        KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,    U_NA,    TD_BASE, TD_EXTR, TD_TAP,  TD_BOOT,
        KC_SCLN, KC_4,    KC_5,    KC_6,    KC_EQL,     U_NA,    KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_BSLS,    U_NA,    TD_NUM,  TD_NAV,  KC_ALGR, KC_DEL,
                          KC_DOT,  KC_0,    KC_MINS,    U_NA,    U_NA,    U_NA),

    // RU layout: Shift+4 = ;  and  / = .
    [U_NUM_E] = X7S_LAYOUT(
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        KC_DLR,  _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
                          KC_SLSH, _______, _______,    _______, _______, _______),

    [U_SYM] = X7S_LAYOUT(
        KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,    U_NA,    TD_BASE, TD_EXTR, TD_TAP,  TD_BOOT,
        KC_COLN, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,    U_NA,    KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_PIPE,    U_NA,    TD_SYM,  TD_MOUS, KC_ALGR, KC_DEL,
                          KC_LPRN, KC_RPRN, KC_UNDS,    U_NA,    U_NA,    U_NA),

    // RU layout: Shift+6 = :
    [U_SYM_E] = X7S_LAYOUT(
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        KC_CIRC, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
                          _______, _______, _______,    _______, _______, _______),

    [U_FUN] = X7S_LAYOUT(
        KC_F12,  KC_F7,   KC_F8,   KC_F9,   KC_PSCR,    U_NA,    TD_BASE, TD_EXTR, TD_TAP,  TD_BOOT,
        KC_F11,  KC_F4,   KC_F5,   KC_F6,   KC_SCRL,    U_NA,    KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        KC_F10,  KC_F1,   KC_F2,   KC_F3,   KC_PAUS,    U_NA,    TD_FUN,  TD_MEDI, KC_ALGR, KC_DEL,
                          KC_APP,  KC_SPC,  KC_TAB,     U_NA,    U_NA,    U_NA),

    // Held from GAME (left inner thumb). Numpad 1-9 under WASD + the QWERTY keys GAME hides.
    // Right inner thumb = back to the alpha layer used before GAME.
    [U_GMFN] = X7S_LAYOUT(
        KC_ESC,  KC_7,    KC_8,    KC_9,    KC_T,       KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_I,    KC_4,    KC_5,    KC_6,    KC_G,       KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        KC_M,    KC_1,    KC_2,    KC_3,    KC_B,       KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                          KC_PSCR, KC_CAPS, _______,    GAME_EXIT, U_NA,  U_NA),
};

/* ========================================================================== */
/* Chordal Hold handedness                                                    */
/* ========================================================================== */
// '*' = either hand: thumbs (layers from any side).
// Z and / are L / R here on purpose: as the *other* key of a chord they must follow
// the normal same-hand rule (Ctrl+Z from same-hand mod-taps stays a tap).
// As the *held* key they are exempted in get_chordal_hold() below.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = X7S_LAYOUT(
    'L', 'L', 'L', 'L', 'L',    'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L',    'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L',    'R', 'R', 'R', 'R', 'R',
                   '*', '*', '*',    '*', '*', '*'
);

/* ========================================================================== */
/* State: default layer, overlays, shortcut layer                             */
/* ========================================================================== */
static uint8_t g_default_layer  = U_BASE;
static uint8_t g_pre_game_layer = U_BASE;
static uint8_t g_alpha_layer    = U_BASE; // last BASE / EXTRA default, target of TAP_EXIT
static bool    g_cw_ru         = false;

// Mods that make EXTRA fall through to BASE positions. Shift and AltGr excluded.
#define SHORTCUT_MODS (MOD_MASK_CTRL | MOD_MASK_GUI | MOD_BIT(KC_LALT))

static inline bool extra_is_default(void) {
    return g_default_layer == U_EXTRA;
}

static layer_state_t overlay(layer_state_t s, uint8_t src, uint8_t ov, bool enable) {
    if (enable && (s & LBIT(src))) {
        s |= LBIT(ov);
    } else {
        s &= ~LBIT(ov);
    }
    return s;
}

/* ========================================================================== */
/* LED layer indicator                                                        */
/* ========================================================================== */
// The two LEDs (one per half) show the highest active layer with a steady colour.
// Three palettes, chosen by the *default* layer:
//   EN   BASE / TAP and every layer held on top of them: greens, teals, cyans, blues
//        (BASE = emerald green)
//   RU   EXTRA, SHORTCUT, NAV_E / NUM_E / SYM_E (and any other layer held on EXTRA):
//        crimson, reds, oranges, ambers, yellow (EXTRA = crimson)
//   GAME GAME / GMFN / FUN held on GAME: washed-out pastels, unlike the saturated EN / RU
// An overlay uses the colour of its source layer, only in the RU palette, so
// BASE -> NUM and EXTRA -> NUM_E are the same step: every RU hue is derived from the EN one
// as RU_BASE + (EN - EN_BASE) * 4/5 (same order, same direction, steps 20% shorter; S and V equal).
// While the mouse jiggler runs, the layer colours are switched off so its rainbow shows.
#ifndef U_LED_VAL
#    define U_LED_VAL 140 // used only if RGBLIGHT_LAYERS_RETAIN_VAL is unsupported
#endif
#define U_LED_EN_BASE 112 // emerald green (about 158 deg), the anchor of the EN palette
#define U_LED_RU_BASE 250 // crimson (about 352 deg), the anchor of the RU palette
#define LED_RU_HUE(hue) ((uint8_t)(U_LED_RU_BASE + (((int)(hue) - U_LED_EN_BASE) * 4) / 5))
#define U_LED_PASTEL 150  // saturation of the game palette

#define LED_SEG(name, hue, sat) \
    static const rgblight_segment_t PROGMEM name[] = RGBLIGHT_LAYER_SEGMENTS({0, RGBLIGHT_LED_COUNT, (uint8_t)(hue), (sat), U_LED_VAL})
#define LED_PAIR(fn, hue)                 \
    LED_SEG(led_en_##fn, (hue), 255);     \
    LED_SEG(led_ru_##fn, LED_RU_HUE(hue), 255)

// EN hues (RU follows from LED_RU_HUE). Frequently used layers (BASE, NAV, NUM, SYM)
// are kept apart by rarely used ones. TAP is never shown under EXTRA, so its RU slot is unused.
LED_PAIR(tap,    88);              // green
LED_PAIR(base,   U_LED_EN_BASE);   // emerald      | RU: crimson
LED_PAIR(mouse,  123);             // spring-teal  | RU: red
LED_PAIR(nav,    133);             // teal-cyan    | RU: red-orange
LED_PAIR(media,  143);             // cyan         | RU: orange
LED_PAIR(num,    153);             // azure        | RU: amber-orange
LED_PAIR(button, 162);             // sky blue     | RU: amber
LED_PAIR(sym,    170);             // blue         | RU: amber-yellow
LED_PAIR(fun,    178);             // royal blue   | RU: yellow
LED_SEG(led_game, 85, U_LED_PASTEL); // pale green
LED_SEG(led_gmfn, 43, U_LED_PASTEL); // pale yellow
LED_SEG(led_gfun, 0,  U_LED_PASTEL); // pale pink (FUN held on GAME)

enum led_fn { LF_TAP, LF_BASE, LF_MOUSE, LF_NAV, LF_MEDIA, LF_NUM, LF_BUTTON, LF_SYM, LF_FUN, LF_COUNT };
enum led_slot {
    LS_EN   = 0,
    LS_RU   = LF_COUNT,
    LS_GAME = 2 * LF_COUNT,
    LS_GMFN,
    LS_GFUN,
    LS_COUNT,
};
_Static_assert(LS_COUNT <= RGBLIGHT_MAX_LAYERS, "raise RGBLIGHT_MAX_LAYERS in config.h");

// Order = slot index (enum led_fn, EN block, RU block, then the game slots)
static const rgblight_segment_t *const PROGMEM led_layers[] = RGBLIGHT_LAYERS_LIST(
    led_en_tap, led_en_base, led_en_mouse, led_en_nav, led_en_media, led_en_num, led_en_button, led_en_sym, led_en_fun,
    led_ru_tap, led_ru_base, led_ru_mouse, led_ru_nav, led_ru_media, led_ru_num, led_ru_button, led_ru_sym, led_ru_fun,
    led_game, led_gmfn, led_gfun);

// Function of a layer, i.e. which colour it gets inside its palette
static uint8_t led_fn_of(uint8_t layer) {
    switch (layer) {
        case U_TAP:    return LF_TAP;
        case U_MOUSE:  return LF_MOUSE;
        case U_NAV:
        case U_NAV_E:  return LF_NAV;
        case U_MEDIA:  return LF_MEDIA;
        case U_NUM:
        case U_NUM_E:  return LF_NUM;
        case U_BUTTON: return LF_BUTTON;
        case U_SYM:
        case U_SYM_E:  return LF_SYM;
        case U_FUN:    return LF_FUN;
        default:       return LF_BASE; // BASE, EXTRA, SHORTCUT: the alpha layer of the palette
    }
}

static uint8_t led_slot_for(layer_state_t state) {
    uint8_t top = get_highest_layer(state);
    if (g_default_layer > top) top = g_default_layer; // default layers take part in the stack too
    if (g_default_layer == U_GAME) {
        return top == U_GMFN ? LS_GMFN : (top == U_FUN ? LS_GFUN : LS_GAME);
    }
    return (extra_is_default() ? LS_RU : LS_EN) + led_fn_of(top);
}

#define LED_SLOT_NONE 0xFF
static uint8_t g_led_slot = LED_SLOT_NONE;

static void led_apply(layer_state_t state) {
    if (!is_keyboard_master()) return; // the slave gets the layer mask from the master
    uint8_t slot = jiggler_is_active() ? LED_SLOT_NONE : led_slot_for(state);
    if (slot == g_led_slot) return;
    g_led_slot = slot;
    for (uint8_t i = 0; i < LS_COUNT; i++) {
        rgblight_set_layer_state(i, i == slot);
    }
}

layer_state_t layer_state_set_user(layer_state_t state) {
    bool ex = extra_is_default();
    state   = overlay(state, U_NAV, U_NAV_E, ex);
    state   = overlay(state, U_NUM, U_NUM_E, ex);
    state   = overlay(state, U_SYM, U_SYM_E, ex);
    if (!ex) state &= ~LBIT(U_SHORTCUT);
    led_apply(state);
    return state;
}

static void update_shortcut_layer(void) {
    uint8_t mods = get_mods();
    bool    want = extra_is_default() && (mods & SHORTCUT_MODS);
    if (want != layer_state_is(U_SHORTCUT)) {
        if (want) {
            layer_on(U_SHORTCUT);
        } else {
            layer_off(U_SHORTCUT);
        }
    }
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    g_default_layer = get_highest_layer(state);
    if (g_default_layer == U_BASE || g_default_layer == U_EXTRA) g_alpha_layer = g_default_layer;
    layer_state_set(layer_state); // re-evaluate overlays for the new default
    update_shortcut_layer();
    return state;
}

void keyboard_post_init_user(void) {
    g_default_layer = get_highest_layer(default_layer_state);
    rgblight_layers = led_layers;
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT); // no blinking under the layer colours
    led_apply(layer_state);
}

// Mod-tap hold is processed before the buffered letter, so the letter already
// resolves on SHORTCUT (= BASE positions).
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    update_shortcut_layer();
}

void housekeeping_task_user(void) {
    update_shortcut_layer();
    led_apply(layer_state); // picks up jiggler start / stop
}

/* ========================================================================== */
/* Tap dances                                                                 */
/* ========================================================================== */
static void set_default(uint8_t layer) {
    default_layer_set(LBIT(layer));
}

static void u_td_fn_boot(tap_dance_state_t *state, void *user_data) {
    if (state->count == 2) reset_keyboard();
}

#define U_TD_LAYER_FN(NAME)                                                   \
    static void u_td_fn_##NAME(tap_dance_state_t *state, void *user_data) { \
        if (state->count == 2) set_default(NAME);                            \
    }
U_TD_LAYER_FN(U_BASE)
U_TD_LAYER_FN(U_EXTRA)
U_TD_LAYER_FN(U_TAP)
U_TD_LAYER_FN(U_NAV)
U_TD_LAYER_FN(U_MOUSE)
U_TD_LAYER_FN(U_MEDIA)
U_TD_LAYER_FN(U_NUM)
U_TD_LAYER_FN(U_SYM)
U_TD_LAYER_FN(U_FUN)

tap_dance_action_t tap_dance_actions[] = {
    [U_TD_BOOT]    = ACTION_TAP_DANCE_FN(u_td_fn_boot),
    [U_TD_U_BASE]  = ACTION_TAP_DANCE_FN(u_td_fn_U_BASE),
    [U_TD_U_EXTRA] = ACTION_TAP_DANCE_FN(u_td_fn_U_EXTRA),
    [U_TD_U_TAP]   = ACTION_TAP_DANCE_FN(u_td_fn_U_TAP),
    [U_TD_U_NAV]   = ACTION_TAP_DANCE_FN(u_td_fn_U_NAV),
    [U_TD_U_MOUSE] = ACTION_TAP_DANCE_FN(u_td_fn_U_MOUSE),
    [U_TD_U_MEDIA] = ACTION_TAP_DANCE_FN(u_td_fn_U_MEDIA),
    [U_TD_U_NUM]   = ACTION_TAP_DANCE_FN(u_td_fn_U_NUM),
    [U_TD_U_SYM]   = ACTION_TAP_DANCE_FN(u_td_fn_U_SYM),
    [U_TD_U_FUN]   = ACTION_TAP_DANCE_FN(u_td_fn_U_FUN),
};

/* ========================================================================== */
/* Combos                                                                     */
/* ========================================================================== */
enum combo_events {
    // BASE only
    CB_B_US,
    CB_B_RU,
    // EXTRA only
    CB_E_US,
    CB_E_RU,
    CB_E_LBRC,
    CB_E_QUOT,
    CB_E_RBRC,
    CB_E_GRV,
    // Middle fingers, top row: Colemak f+u (BASE, TAP), qwerty e+i (EXTRA).
    // TAP is Colemak on this board (ortho / col-staggered rule), so it uses f+u.
    CB_GAME_CM,
    CB_GAME_QW,
    // TAP only: both top-row pinky keys (qwerty Q + P positions = q + ')
    CB_TAP_EXIT,
};

const uint16_t PROGMEM cmb_b_us[]   = {KC_W, KC_P, COMBO_END};
const uint16_t PROGMEM cmb_b_ru[]   = {KC_L, KC_Y, COMBO_END};
const uint16_t PROGMEM cmb_e_us[]   = {KC_W, KC_R, COMBO_END};
const uint16_t PROGMEM cmb_e_ru[]   = {KC_U, KC_O, COMBO_END};
const uint16_t PROGMEM cmb_e_lbrc[] = {KC_U, KC_I, COMBO_END};
const uint16_t PROGMEM cmb_e_quot[] = {KC_I, KC_O, COMBO_END};
const uint16_t PROGMEM cmb_e_rbrc[] = {KC_M, KC_COMM, COMBO_END};
const uint16_t PROGMEM cmb_e_grv[]  = {KC_COMM, ALGR_T(KC_DOT), COMBO_END};
const uint16_t PROGMEM cmb_game_cm[] = {KC_F, KC_U, COMBO_END};
const uint16_t PROGMEM cmb_game_qw[] = {KC_E, KC_I, COMBO_END};
const uint16_t PROGMEM cmb_tap_exit[] = {KC_Q, KC_QUOT, COMBO_END};

combo_t key_combos[] = {
    [CB_B_US]   = COMBO(cmb_b_us, LANG_US),
    [CB_B_RU]   = COMBO(cmb_b_ru, TO_RU_EXTRA),
    [CB_E_US]   = COMBO(cmb_e_us, TO_US_BASE),
    [CB_E_RU]   = COMBO(cmb_e_ru, LANG_RU),
    [CB_E_LBRC] = COMBO(cmb_e_lbrc, KC_LBRC), // х
    [CB_E_QUOT] = COMBO(cmb_e_quot, KC_QUOT), // э
    [CB_E_RBRC] = COMBO(cmb_e_rbrc, KC_RBRC), // ъ
    [CB_E_GRV]  = COMBO(cmb_e_grv, KC_GRV),   // ё
    [CB_GAME_CM] = COMBO(cmb_game_cm, GAME_ENTER),
    [CB_GAME_QW] = COMBO(cmb_game_qw, GAME_ENTER),
    [CB_TAP_EXIT] = COMBO(cmb_tap_exit, TAP_EXIT),
};

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    // Active only when the alpha layer itself is on top (no momentary layer, no SHORTCUT)
    uint8_t top = get_highest_layer(layer_state | default_layer_state);
    switch (combo_index) {
        case CB_B_US:
        case CB_B_RU:
            return top == U_BASE;
        case CB_GAME_CM:
            return top == U_BASE || top == U_TAP;
        case CB_GAME_QW:
            return top == U_EXTRA;
        case CB_TAP_EXIT:
            return top == U_TAP;
        default:
            return top == U_EXTRA;
    }
}

/* ========================================================================== */
/* Caps Word (+ Russian variant) and Shift+CapsWord = Caps Lock               */
/* ========================================================================== */
const key_override_t capsword_key_override    = ko_make_basic(MOD_MASK_SHIFT, CW_TOGG, KC_CAPS);
const key_override_t capsword_ru_key_override = ko_make_basic(MOD_MASK_SHIFT, CW_RU, KC_CAPS);

const key_override_t *key_overrides[] = {
    &capsword_key_override,
    &capsword_ru_key_override,
};

void caps_word_set_user(bool active) {
    if (!active) g_cw_ru = false;
}

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        case CW_RU: // let process_record_user toggle it
            return true;
        // ЖЭХЪБЮЁ in ЙЦУКЕН
        case KC_SCLN:
        case KC_QUOT:
        case KC_LBRC:
        case KC_RBRC:
        case KC_COMM:
        case KC_DOT:
        case KC_GRV:
            if (!g_cw_ru) return false;
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        case KC_A ... KC_Z:
        case KC_MINS:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
            return true;
        default:
            return false;
    }
}

/* ========================================================================== */
/* Custom keycodes                                                            */
/* ========================================================================== */
static void send_chord(uint16_t kc) {
    register_code16(kc);
    wait_ms(10);
    unregister_code16(kc);
}

static lang_scheme_t g_lang_scheme = LANG_SCHEME_CTRL_SHIFT;

static void send_lang(bool ru) {
    switch (g_lang_scheme) {
        case LANG_SCHEME_CTRL_SPACE:
            send_chord(LCTL(KC_SPC));
            break;
        case LANG_SCHEME_WIN_SPACE:
            send_chord(LGUI(KC_SPC));
            break;
        default:
            send_chord(ru ? LCTL(LSFT(KC_7)) : LCTL(LSFT(KC_8)));
            break;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;

    // Any key press stops the jiggler (the key itself is still processed,
    // except JIGGLE, which then acts as a toggle-off)
    if (pressed && jiggler_is_active()) {
        jiggler_stop();
        if (keycode == JIGGLE) return false;
    }

    switch (keycode) {
        case JIGGLE:
            if (pressed) jiggler_start();
            return false;
        case LANG_US:
            if (pressed) send_lang(false);
            return false;
        case LANG_RU:
            if (pressed) send_lang(true);
            return false;
        case TO_US_BASE:
            if (pressed) {
                send_lang(false);
                set_default(U_BASE);
            }
            return false;
        case TO_RU_EXTRA:
            if (pressed) {
                send_lang(true);
                set_default(U_EXTRA);
            }
            return false;
        case LNG_CSP:
            if (pressed) g_lang_scheme = LANG_SCHEME_CTRL_SPACE;
            return false;
        case LNG_CSF:
            if (pressed) g_lang_scheme = LANG_SCHEME_CTRL_SHIFT;
            return false;
        case LNG_WSP:
            if (pressed) g_lang_scheme = LANG_SCHEME_WIN_SPACE;
            return false;
        case CW_RU:
            if (pressed) {
                if (is_caps_word_on()) {
                    caps_word_off();
                } else {
                    caps_word_on();
                    g_cw_ru = true;
                }
            }
            return false;
        case GAME_ENTER:
            if (pressed) {
                g_pre_game_layer = g_default_layer; // BASE / EXTRA / TAP (combo is limited to these)
                set_default(U_GAME);
            }
            return false;
        case GAME_EXIT:
            if (pressed) set_default(g_pre_game_layer);
            return false;
        case TAP_EXIT:
            if (pressed) set_default(g_alpha_layer);
            return false;
    }
    return true;
}

/* ========================================================================== */
/* Tap-hold tuning                                                            */
/* ========================================================================== */
typedef enum {
    F_NONE,
    F_PINKY,  // Gui
    F_RING,   // Alt
    F_MIDDLE, // Ctrl
    F_INDEX,  // Shift
    F_ALGR,   // AltGr on X / .
    F_BUTTON, // LT(BUTTON) on Z / /
    F_THUMB,
} tap_hold_kind_t;

static tap_hold_kind_t kind_of(uint16_t kc) {
    if (IS_QK_MOD_TAP(kc)) {
        uint8_t mods  = QK_MOD_TAP_GET_MODS(kc);
        bool    right = mods & 0x10;
        switch (mods & 0x0F) {
            case MOD_LSFT:
                return F_INDEX;
            case MOD_LCTL:
                return F_MIDDLE;
            case MOD_LALT:
                return right ? F_ALGR : F_RING;
            case MOD_LGUI:
                return F_PINKY;
        }
        return F_NONE;
    }
    if (IS_QK_LAYER_TAP(kc)) {
        return QK_LAYER_TAP_GET_LAYER(kc) == U_BUTTON ? F_BUTTON : F_THUMB;
    }
    return F_NONE;
}

static uint16_t tap_kc(uint16_t kc) {
    if (IS_QK_MOD_TAP(kc)) return QK_MOD_TAP_GET_TAP_KEYCODE(kc);
    if (IS_QK_LAYER_TAP(kc)) return QK_LAYER_TAP_GET_TAP_KEYCODE(kc);
    return kc;
}

static bool is_thumb_key(uint16_t kc) {
    if (kind_of(kc) == F_THUMB) return true;
    switch (kc) { // plain thumbs on TAP layer
        case KC_SPC:
        case KC_ENT:
        case KC_BSPC:
        case KC_TAB:
        case KC_ESC:
        case KC_DEL:
            return true;
    }
    return false;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (kind_of(keycode)) {
        case F_INDEX:
            return 130;
        case F_MIDDLE:
        case F_RING:
        case F_ALGR:
            return 160;
        case F_PINKY:
        case F_BUTTON:
            return 180;
        case F_THUMB:
            return 150;
        default:
            return TAPPING_TERM;
    }
}

// Shift: hold as soon as a key is pressed (Chordal Hold already turned same-hand into tap)
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return kind_of(keycode) == F_INDEX;
}

// Retro tapping only for home-row mods
bool get_retro_tapping(uint16_t keycode, keyrecord_t *record) {
    switch (kind_of(keycode)) {
        case F_PINKY:
        case F_RING:
        case F_MIDDLE:
        case F_INDEX:
            return true;
        default:
            return false;
    }
}

// Letters for Flow Tap, incl. Russian ЖЭХЪБЮЁ positions
bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT(KC_LALT))) != 0) {
        return false; // hotkey in progress
    }
    switch (tap_kc(keycode)) {
        case KC_SPC:
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
        case KC_QUOT:
        case KC_LBRC:
        case KC_RBRC:
        case KC_GRV:
            return true;
    }
    return false;
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (!is_flow_tap_key(keycode) || !is_flow_tap_key(prev_keycode)) {
        return 0;
    }
    switch (kind_of(keycode)) {
        case F_INDEX:
            // Capital right after space / another thumb must still work
            return is_thumb_key(prev_keycode) ? 0 : 120;
        case F_MIDDLE:
            return 140;
        case F_RING:
        case F_PINKY:
        case F_ALGR:
        case F_BUTTON:
            return FLOW_TAP_TERM;
        default: // thumbs: layers must engage right after typing
            return 0;
    }
}

/* ========================================================================== */
/* Chordal Hold exceptions                                                    */
/* ========================================================================== */
// LT(BUTTON) on Z and /:
//  * held, then any key: Chordal Hold is bypassed, so the layer can be used
//    with the same hand (hold Z, press the key under X/C/V/... on BUTTON).
//    The hold itself is still decided by Permissive Hold / the tapping term,
//    so a fast roll Z -> x is still typed as "zx".
//  * pressed as the second key of a chord (mod-tap held, then Z): normal rule,
//    same-hand mod-tap + Z = tap, so Ctrl+Z needs the opposite-hand Ctrl.
bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record,
                      uint16_t other_keycode, keyrecord_t *other_record) {
    if (kind_of(tap_hold_keycode) == F_BUTTON) {
        return true;
    }
    return get_chordal_hold_default(tap_hold_record, other_record);
}
