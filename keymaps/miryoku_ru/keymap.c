// Miryoku-RU keymap for X.Tips X7S
// Miryoku (Colemak, ' instead of ;) + QWERTY "extra" for ЙЦУКЕН,
// shortcuts by base positions, HRM with Chordal Hold / Flow Tap, gaming layers.
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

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
// Order matters: QMK picks the highest active layer, default layers included.
// GAME is a default layer, so it must sit below FUN / GMFN.
// SHORTCUT must be above EXTRA but below every momentary layer.
enum layers {
    U_BASE,     // Colemak + HRM (OS: US)
    U_EXTRA,    // QWERTY + HRM (OS: RU -> ЙЦУКЕН)
    U_TAP,      // Colemak, no tap-hold
    U_GAME,     // gaming (default layer)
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
    LANG_US = SAFE_RANGE, // Ctrl+Shift+8
    LANG_RU,              // Ctrl+Shift+7
    TO_US_BASE,           // US + default BASE
    TO_RU_EXTRA,          // RU + default EXTRA
    CW_RU,                // Caps Word that treats ;'[],.` as letters
    GAME_EXIT,            // leave GAME back to the previous alpha layer
    JIGGLE,               // Getreuer's mouse jiggler: tap to start, any key stops
};

#define LANG_US_CHORD LCTL(LSFT(KC_8))
#define LANG_RU_CHORD LCTL(LSFT(KC_7))

#define U_NA KC_NO // present but not available for use
#define U_NU KC_NO // available but not used

// Clipboard: Ctrl/Shift+Ins work the same in US and RU OS layouts
#define U_UND C(KC_Z)
#define U_CUT C(KC_X)
#define U_CPY C(KC_INS)
#define U_PST S(KC_INS)
#define U_RDO C(KC_Y)

// One-shot mods for one-handed shortcuts on nav / mouse / media
#define OS_GUI OSM(MOD_LGUI)
#define OS_ALT OSM(MOD_LALT)
#define OS_CTL OSM(MOD_LCTL)
#define OS_SFT OSM(MOD_LSFT)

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
    U_TD_GAME,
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
#define TD_GAME TD(U_TD_GAME)

/* ========================================================================== */
/* Keymap                                                                     */
/* ========================================================================== */
#define THUMBS_HOLD \
    LT(U_MEDIA, KC_ESC), LT(U_NAV, KC_SPC), LT(U_MOUSE, KC_TAB), LT(U_SYM, KC_ENT), LT(U_NUM, KC_BSPC), LT(U_FUN, KC_DEL)

// Colemak (not DH), ' instead of ; — used for BASE and SHORTCUT
#define LAYER_BASE X7S_LAYOUT( \
    KC_Q,               KC_W,          KC_F,          KC_P,          KC_G,     KC_J,     KC_L,          KC_U,          KC_Y,           KC_QUOT, \
    LGUI_T(KC_A),       LALT_T(KC_R),  LCTL_T(KC_S),  LSFT_T(KC_T),  KC_D,     KC_H,     LSFT_T(KC_N),  LCTL_T(KC_E),  LALT_T(KC_I),   LGUI_T(KC_O), \
    LT(U_BUTTON, KC_Z), ALGR_T(KC_X),  KC_C,          KC_V,          KC_B,     KC_K,     KC_M,          KC_COMM,       ALGR_T(KC_DOT), LT(U_BUTTON, KC_SLSH), \
    THUMBS_HOLD)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [U_BASE] = LAYER_BASE,

    // Plain QWERTY with ; in place (= Ж in ЙЦУКЕН). Same HRM / LT positions as BASE.
    [U_EXTRA] = X7S_LAYOUT(
        KC_Q,               KC_W,          KC_E,          KC_R,          KC_T,     KC_Y,     KC_U,          KC_I,          KC_O,           KC_P,
        LGUI_T(KC_A),       LALT_T(KC_S),  LCTL_T(KC_D),  LSFT_T(KC_F),  KC_G,     KC_H,     LSFT_T(KC_J),  LCTL_T(KC_K),  LALT_T(KC_L),   LGUI_T(KC_SCLN),
        LT(U_BUTTON, KC_Z), ALGR_T(KC_X),  KC_C,          KC_V,          KC_B,     KC_N,     KC_M,          KC_COMM,       ALGR_T(KC_DOT), LT(U_BUTTON, KC_SLSH),
        THUMBS_HOLD),

    [U_TAP] = X7S_LAYOUT(
        KC_Q,    KC_W,    KC_F,    KC_P,    KC_G,       KC_J,    KC_L,    KC_U,    KC_Y,    KC_QUOT,
        KC_A,    KC_R,    KC_S,    KC_T,    KC_D,       KC_H,    KC_N,    KC_E,    KC_I,    KC_O,
        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,       KC_K,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                          KC_ESC,  KC_SPC,  KC_TAB,     KC_ENT,  KC_BSPC, KC_DEL),

    [U_GAME] = X7S_LAYOUT(
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,       U_NA,    U_NA,    KC_UP,   U_NA,    KC_TAB,
        KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,       U_NA,    KC_LEFT, KC_DOWN, KC_RGHT, KC_RSFT,
        KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,       U_NA,    U_NA,    U_NA,    U_NA,    KC_RCTL,
                          KC_LALT, KC_SPC,  MO(U_GMFN), KC_ENT,  KC_SPC,  MO(U_FUN)),

    // Switched on automatically while Ctrl / Alt / Gui (held or one-shot) is active on EXTRA
    [U_SHORTCUT] = LAYER_BASE,

    [U_BUTTON] = X7S_LAYOUT(
        U_UND,   U_CUT,   U_CPY,   U_PST,   U_RDO,      U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, U_NA,       U_NA,    KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        U_UND,   U_CUT,   U_CPY,   U_PST,   U_RDO,      U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
                          MS_BTN3, MS_BTN1, MS_BTN2,    MS_BTN2, MS_BTN1, MS_BTN3),

    [U_NAV] = X7S_LAYOUT(
        TD_BOOT, TD_TAP,  TD_EXTR, TD_BASE, U_NA,       U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
        OS_GUI,  OS_ALT,  OS_CTL,  OS_SFT,  TD_GAME,    CW_TOGG, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT,
        KC_DEL,  KC_ALGR, TD_NUM,  TD_NAV,  U_NA,       KC_INS,  KC_HOME, KC_PGDN, KC_PGUP, KC_END,
                          U_NA,    U_NA,    U_NA,       KC_ENT,  KC_BSPC, KC_DEL),

    [U_NAV_E] = X7S_LAYOUT(
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,    CW_RU,   _______, _______, _______, _______,
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
                          _______, _______, _______,    _______, _______, _______),

    [U_MOUSE] = X7S_LAYOUT(
        TD_BOOT, TD_TAP,  TD_EXTR, TD_BASE, U_NA,       U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
        OS_GUI,  OS_ALT,  OS_CTL,  OS_SFT,  TD_GAME,    JIGGLE,  MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT,
        KC_DEL,  KC_ALGR, TD_SYM,  TD_MOUS, U_NA,       U_NU,    MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR,
                          U_NA,    U_NA,    U_NA,       MS_BTN2, MS_BTN1, MS_BTN3),

    [U_MEDIA] = X7S_LAYOUT(
        TD_BOOT, TD_TAP,  TD_EXTR, TD_BASE, U_NA,       UG_TOGG, UG_NEXT, UG_HUEU, UG_SATU, UG_VALU,
        OS_GUI,  OS_ALT,  OS_CTL,  OS_SFT,  TD_GAME,    U_NU,    KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
        KC_DEL,  KC_ALGR, TD_FUN,  TD_MEDI, U_NA,       U_NU,    U_NU,    U_NU,    U_NU,    U_NU,
                          U_NA,    U_NA,    U_NA,       KC_MSTP, KC_MPLY, KC_MUTE),

    [U_NUM] = X7S_LAYOUT(
        KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,    U_NA,    TD_BASE, TD_EXTR, TD_TAP,  TD_BOOT,
        KC_SCLN, KC_4,    KC_5,    KC_6,    KC_EQL,     TD_GAME, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_BSLS,    U_NA,    TD_NUM,  TD_NAV,  KC_ALGR, KC_DEL,
                          KC_DOT,  KC_0,    KC_MINS,    U_NA,    U_NA,    U_NA),

    // RU layout: Shift+4 = ;
    [U_NUM_E] = X7S_LAYOUT(
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        KC_DLR,  _______, _______, _______, _______,    _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______,
                          _______, _______, _______,    _______, _______, _______),

    [U_SYM] = X7S_LAYOUT(
        KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,    U_NA,    TD_BASE, TD_EXTR, TD_TAP,  TD_BOOT,
        KC_COLN, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,    TD_GAME, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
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
        KC_F11,  KC_F4,   KC_F5,   KC_F6,   KC_SCRL,    TD_GAME, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        KC_F10,  KC_F1,   KC_F2,   KC_F3,   KC_PAUS,    U_NA,    TD_FUN,  TD_MEDI, KC_ALGR, KC_DEL,
                          KC_APP,  KC_SPC,  KC_TAB,     U_NA,    U_NA,    U_NA),

    [U_GMFN] = X7S_LAYOUT(
        KC_ESC,  KC_7,    KC_8,    KC_9,    KC_T,       KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_I,    KC_4,    KC_5,    KC_6,    KC_G,       KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        KC_M,    KC_1,    KC_2,    KC_3,    KC_B,       KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                          KC_PSCR, KC_CAPS, _______,    GAME_EXIT, U_NA,  U_NA),
};

/* ========================================================================== */
/* Chordal Hold handedness                                                    */
/* ========================================================================== */
// '*' = either hand: thumbs (layers from any side) and the BUTTON layer-taps.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = X7S_LAYOUT(
    'L', 'L', 'L', 'L', 'L',    'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L',    'R', 'R', 'R', 'R', 'R',
    '*', 'L', 'L', 'L', 'L',    'R', 'R', 'R', 'R', '*',
                   '*', '*', '*',    '*', '*', '*'
);

/* ========================================================================== */
/* State: default layer, overlays, shortcut layer                             */
/* ========================================================================== */
static uint8_t g_default_layer = U_BASE;
static uint8_t g_pre_game_layer = U_BASE;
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

layer_state_t layer_state_set_user(layer_state_t state) {
    bool ex = extra_is_default();
    state   = overlay(state, U_NAV, U_NAV_E, ex);
    state   = overlay(state, U_NUM, U_NUM_E, ex);
    state   = overlay(state, U_SYM, U_SYM_E, ex);
    if (!ex) state &= ~LBIT(U_SHORTCUT);
    return state;
}

static void update_shortcut_layer(void) {
    uint8_t mods = get_mods() | get_oneshot_mods();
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
    layer_state_set(layer_state); // re-evaluate overlays for the new default
    update_shortcut_layer();
    return state;
}

void keyboard_post_init_user(void) {
    g_default_layer = get_highest_layer(default_layer_state);
}

// Mod-tap hold is processed before the buffered letter, so the letter already
// resolves on SHORTCUT (= BASE positions).
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    update_shortcut_layer();
}

void oneshot_mods_changed_user(uint8_t mods) {
    update_shortcut_layer();
}

void housekeeping_task_user(void) {
    update_shortcut_layer();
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

static void u_td_fn_game(tap_dance_state_t *state, void *user_data) {
    if (state->count != 2) return;
    if (g_default_layer != U_GAME) {
        g_pre_game_layer = (g_default_layer == U_EXTRA || g_default_layer == U_TAP) ? g_default_layer : U_BASE;
    }
    set_default(U_GAME);
}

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
    [U_TD_GAME]    = ACTION_TAP_DANCE_FN(u_td_fn_game),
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
};

const uint16_t PROGMEM cmb_b_us[]   = {KC_W, KC_P, COMBO_END};
const uint16_t PROGMEM cmb_b_ru[]   = {KC_L, KC_Y, COMBO_END};
const uint16_t PROGMEM cmb_e_us[]   = {KC_W, KC_R, COMBO_END};
const uint16_t PROGMEM cmb_e_ru[]   = {KC_U, KC_O, COMBO_END};
const uint16_t PROGMEM cmb_e_lbrc[] = {KC_U, KC_I, COMBO_END};
const uint16_t PROGMEM cmb_e_quot[] = {KC_I, KC_O, COMBO_END};
const uint16_t PROGMEM cmb_e_rbrc[] = {KC_M, KC_COMM, COMBO_END};
const uint16_t PROGMEM cmb_e_grv[]  = {KC_COMM, ALGR_T(KC_DOT), COMBO_END};

combo_t key_combos[] = {
    [CB_B_US]   = COMBO(cmb_b_us, LANG_US),
    [CB_B_RU]   = COMBO(cmb_b_ru, TO_RU_EXTRA),
    [CB_E_US]   = COMBO(cmb_e_us, TO_US_BASE),
    [CB_E_RU]   = COMBO(cmb_e_ru, LANG_RU),
    [CB_E_LBRC] = COMBO(cmb_e_lbrc, KC_LBRC), // х
    [CB_E_QUOT] = COMBO(cmb_e_quot, KC_QUOT), // э
    [CB_E_RBRC] = COMBO(cmb_e_rbrc, KC_RBRC), // ъ
    [CB_E_GRV]  = COMBO(cmb_e_grv, KC_GRV),   // ё
};

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    // Active only when the alpha layer itself is on top (no momentary layer, no SHORTCUT)
    uint8_t top = get_highest_layer(layer_state | default_layer_state);
    switch (combo_index) {
        case CB_B_US:
        case CB_B_RU:
            return top == U_BASE;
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

/* ---- Mouse jiggler (Pascal Getreuer, getreuer.info/posts/keyboards/mouse-jiggler) ----
 * Moves the pointer in a tiny circle every 16 ms. Any key press stops it.
 */
static deferred_token g_jiggler_token = INVALID_DEFERRED_TOKEN;
static report_mouse_t g_jiggler_report = {0};

static uint32_t jiggler_callback(uint32_t trigger_time, void *cb_arg) {
    // Deltas for a circle of radius ~4 px, 32 phases
    static const int8_t deltas[32] = {
        0, -1, -2, -2, -3, -3, -4, -4, -4, -4, -3, -3, -2, -2, -1, 0,
        0, 1, 2, 2, 3, 3, 4, 4, 4, 4, 3, 3, 2, 2, 1, 0};
    static uint8_t phase = 0;
    g_jiggler_report.x   = deltas[phase];
    g_jiggler_report.y   = deltas[(phase + 8) & 31];
    phase                = (phase + 1) & 31;
    host_mouse_send(&g_jiggler_report);
    return 16; // ms until next step
}

static void jiggler_stop(void) {
    cancel_deferred_exec(g_jiggler_token);
    g_jiggler_token  = INVALID_DEFERRED_TOKEN;
    g_jiggler_report = (report_mouse_t){0};
    host_mouse_send(&g_jiggler_report);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;

    // Any key press stops the jiggler (the key itself is still processed,
    // except JIGGLE, which then acts as a toggle-off)
    if (g_jiggler_token != INVALID_DEFERRED_TOKEN && pressed) {
        jiggler_stop();
        if (keycode == JIGGLE) return false;
    }

    switch (keycode) {
        case JIGGLE:
            if (pressed) g_jiggler_token = defer_exec(1, jiggler_callback, NULL);
            return false;
        case LANG_US:
            if (pressed) send_chord(LANG_US_CHORD);
            return false;
        case LANG_RU:
            if (pressed) send_chord(LANG_RU_CHORD);
            return false;
        case TO_US_BASE:
            if (pressed) {
                send_chord(LANG_US_CHORD);
                set_default(U_BASE);
            }
            return false;
        case TO_RU_EXTRA:
            if (pressed) {
                send_chord(LANG_RU_CHORD);
                set_default(U_EXTRA);
            }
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
        case GAME_EXIT:
            if (pressed) set_default(g_pre_game_layer);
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

/* ---- Thumb layer + OSM ---------------------------------------------------
 * Problem: Nav(hold) -> OSM tap -> Nav released BEFORE the OSM key.
 * That is not a nested tap, so Permissive Hold does not fire; if it all
 * happens inside the thumb tapping term, the thumb resolves as tap (Space)
 * and the OSM position is read from the alpha layer (A / R / S / T).
 * Fix: while a layer-thumb is undecided, if the pressed key is an OSM on
 * that thumb's layer, settle the thumb as hold right away.
 * Guard against typing rolls ("space -> next letter"): only when the thumb
 * was pressed after a typing pause of THUMB_OSM_IDLE_MS.
 */
#define THUMB_OSM_IDLE_MS 150

static keypos_t g_thumb_pos;
static uint8_t  g_thumb_layer = 0xFF; // 0xFF = no undecided layer-thumb tracked
static bool     g_thumb_idle  = false;
static bool     g_thumb_force = false;
static uint16_t g_last_press  = 0;

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!IS_KEYEVENT(record->event)) return true;
    keypos_t pos = record->event.key;

    if (record->event.pressed) {
        uint16_t now  = record->event.time;
        bool     idle = TIMER_DIFF_16(now, g_last_press) >= THUMB_OSM_IDLE_MS;
        g_last_press  = now;

        if (kind_of(keycode) == F_THUMB) {
            uint8_t l = QK_LAYER_TAP_GET_LAYER(keycode);
            if (l == U_NAV || l == U_MOUSE || l == U_MEDIA) {
                g_thumb_pos   = pos;
                g_thumb_layer = l;
                g_thumb_idle  = idle;
                g_thumb_force = false;
            }
        } else if (g_thumb_layer != 0xFF && g_thumb_idle) {
            if (IS_QK_ONE_SHOT_MOD(keymap_key_to_keycode(g_thumb_layer, pos))) {
                g_thumb_force = true; // consumed in get_hold_on_other_key_press()
            }
        }
    } else if (g_thumb_layer != 0xFF && KEYEQ(pos, g_thumb_pos)) {
        g_thumb_layer = 0xFF;
        g_thumb_force = false;
    }
    return true;
}

// Shift: hold as soon as a key is pressed (Chordal Hold already turned same-hand into tap)
// Nav/Mouse/Media thumb: hold as soon as an OSM of that layer is pressed (see above)
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    if (kind_of(keycode) == F_INDEX) return true;
    if (g_thumb_force && g_thumb_layer != 0xFF && KEYEQ(record->event.key, g_thumb_pos)) {
        return true;
    }
    return false;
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
