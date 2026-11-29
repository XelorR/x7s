// X7S "xellum" keymap: QMK port of the ZMK Totem "xellum" layout.
//
// Layers are identical to the ZMK version (same order, same marker layer).
// One-shot mods use Callum Oakley's OSM implementation (oneshot.c/.h, as in the
// QMK version of the wellum layout), plus the EXTRA-suspending *_E variants.
#include QMK_KEYBOARD_H
#include "oneshot.h"

// 3x5 + 3 thumbs per side (x7s has 2 unused matrix slots on each side of the bottom row)
#define LAYOUT_split_3x5_3(                                              \
    k00, k01, k02, k03, k04,   k05, k06, k07, k08, k09,                  \
    k10, k11, k12, k13, k14,   k15, k16, k17, k18, k19,                  \
    k20, k21, k22, k23, k24,   k25, k26, k27, k28, k29,                  \
              t0,  t1,  t2,    t3,  t4,  t5)                             \
    LAYOUT(                                                              \
    k00, k01, k02, k03, k04,   k05, k06, k07, k08, k09,                  \
    k10, k11, k12, k13, k14,   k15, k16, k17, k18, k19,                  \
    k20, k21, k22, k23, k24,   k25, k26, k27, k28, k29,                  \
    XXXXXXX, XXXXXXX, t0, t1, t2,   t3, t4, t5, XXXXXXX, XXXXXXX)

#define _______ KC_TRNS

// Layer order matters: *_E layers sit above their base layers.
enum layers {
    _BASE,   // Gallium-like letters
    _RU,     // marker: "RU mode is on" (all transparent); *_E layers hang off it
    _EXTRA,  // RU letters (QWERTY positions)
    _GAME,
    _GMFN,
    _NAV,
    _NAV_E,
    _NUM,
    _NUM_E,
    _FN,
    _FN_E,
};

enum keycodes {
    // One-shot mods (Callum OSM, no timers). *_E: same, but while pending the
    // EXTRA letters are switched off so the next key is read from BASE.
    OS_SFT = SAFE_RANGE,
    OS_CTL,
    OS_ALT,
    OS_GUI,
    OS_SFT_E,
    OS_CTL_E,
    OS_ALT_E,
    OS_GUI_E,

    // "switch to US, type the symbol, switch back to RU"
    SW_AT, SW_HASH, SW_LBRC, SW_RBRC, SW_GRV, SW_DLR, SW_PIPE, SW_TILD, SW_LT, SW_GT, SW_AMPR,

    PAIR_PAR,   // ()  + left
    PAIR_DQ,    // ""  + left
    PAIR_AT,    // @@  + left   (shift+2 twice = "" in the RU layout)
    CHKBOX,     // - [ ]
    CHKBOX_SW,  // - [ ]  with a US/RU switch around it (RU layout has no [ ])
    RU_ON,      // OS layout -> RU, EXTRA on
    US_OFF,     // OS layout -> US, EXTRA off
    KB_BOOT,    // bootloader on double tap
};

#define LA_NAV MO(_NAV)   // layer keys of the BASE thumbs: they also cancel pending OSM mods
#define LA_NUM MO(_NUM)

#define OS_LAYOUT_US C(S(KC_8))
#define OS_LAYOUT_RU C(S(KC_7))

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT_split_3x5_3( // BASE
        KC_B,       KC_L,       KC_D,       KC_C,       KC_V,         KC_J,       KC_F,       KC_O,       KC_U,       KC_COMM,
        KC_N,       KC_R,       KC_T,       KC_S,       KC_G,         KC_Y,       KC_H,       KC_A,       KC_E,       KC_I,
        KC_X,       KC_Q,       KC_M,       KC_W,       KC_Z,         KC_K,       KC_P,       KC_QUOT,    KC_SCLN,    KC_DOT,
                    C(S(KC_8)), KC_SPC,     LA_NAV,       LA_NUM,     OS_SFT,     RU_ON
    ),

    [_RU] = LAYOUT_split_3x5_3( // RU
        _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______,
                    _______, _______, _______,   _______, _______, _______
    ),

    [_EXTRA] = LAYOUT_split_3x5_3( // EXTRA
        KC_Q,       KC_W,       KC_E,       KC_R,       KC_T,         KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,
        KC_A,       KC_S,       KC_D,       KC_F,       KC_G,         KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,
        KC_Z,       KC_X,       KC_C,       KC_V,       KC_B,         KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,
                    US_OFF,     _______,    _______,      _______,    _______,    C(S(KC_7))
    ),

    [_GAME] = LAYOUT_split_3x5_3( // GAME
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,        _______,   _______,   KC_UP,     _______,   KC_TAB,
        KC_LSFT,   KC_A,      KC_S,      KC_D,      KC_F,        _______,   KC_LEFT,   KC_DOWN,   KC_RGHT,   KC_RSFT,
        KC_LCTL,   KC_Z,      KC_X,      KC_C,      KC_V,        KC_ENT,    _______,   _______,   _______,   KC_RCTL,
                    KC_LALT,   KC_SPC,    MO(_GMFN),   MO(_FN),   KC_SPC,    _______
    ),

    [_GMFN] = LAYOUT_split_3x5_3( // GAME_FN
        KC_ESC,    KC_7,      KC_8,      KC_9,      KC_T,        KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,
        KC_I,      KC_4,      KC_5,      KC_6,      KC_G,        KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,
        KC_M,      KC_1,      KC_2,      KC_3,      KC_B,        KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,
                    _______,   KC_CAPS,   _______,     TG(_GAME), _______,   _______
    ),

    [_NAV] = LAYOUT_split_3x5_3( // NAV
        KC_EXLM,      KC_AT,        KC_HASH,      KC_SCLN,      KC_PERC,        KC_COLN,      KC_QUES,      KC_LBRC,      KC_RBRC,      KC_BSLS,
        OS_GUI,       OS_ALT,       OS_CTL,       OS_SFT,       KC_ESC,         KC_BSPC,      KC_LEFT,      KC_DOWN,      KC_UP,        KC_RGHT,
        KC_DEL,       C(S(KC_TAB)), KC_TAB,       C(KC_TAB),    KC_ENT,         KC_ENT,       KC_HOME,      KC_PGDN,      KC_PGUP,      KC_END,
                    _______,      KB_BOOT,      _______,        _______,      TG(_GAME),    _______
    ),

    [_NAV_E] = LAYOUT_split_3x5_3( // NAV_E
        _______,  SW_AT,    SW_HASH,  KC_DLR,   _______,    KC_CIRC,  KC_AMPR,  SW_LBRC,  SW_RBRC,  _______,
        OS_GUI_E, OS_ALT_E, OS_CTL_E, OS_SFT_E, _______,    _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______,  _______,  _______,
                    _______,  _______,  _______,    _______,  _______,  _______
    ),

    [_NUM] = LAYOUT_split_3x5_3( // NUM
        KC_SLSH,  KC_7,     KC_8,     KC_9,     KC_EQL,     KC_GRV,   PAIR_DQ,  KC_DLR,   PAIR_PAR, KC_PIPE,
        KC_ASTR,  KC_4,     KC_5,     KC_6,     KC_MINS,    KC_UNDS,  OS_SFT,   OS_CTL,   OS_ALT,   OS_GUI,
        KC_0,     KC_1,     KC_2,     KC_3,     KC_PLUS,    KC_TILD,  KC_LT,    CHKBOX,   KC_GT,    KC_AMPR,
                    _______,  KC_SPC,   _______,    _______,  KB_BOOT,  _______
    ),

    [_NUM_E] = LAYOUT_split_3x5_3( // NUM_E
        KC_PIPE,   _______,   _______,   _______,   _______,     SW_GRV,    PAIR_AT,   SW_DLR,    _______,   SW_PIPE,
        _______,   _______,   _______,   _______,   _______,     _______,   OS_SFT_E,  OS_CTL_E,  OS_ALT_E,  OS_GUI_E,
        _______,   _______,   _______,   _______,   _______,     SW_TILD,   SW_LT,     CHKBOX_SW, SW_GT,     SW_AMPR,
                    _______,   _______,   _______,     _______,   _______,   _______
    ),

    [_FN] = LAYOUT_split_3x5_3( // FN
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,     KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
        OS_GUI,  OS_ALT,  OS_CTL,  OS_SFT,  KC_F11,    KC_F12,  OS_SFT,  OS_CTL,  OS_ALT,  OS_GUI,
        UG_TOGG, UG_NEXT, UG_HUEU, UG_SATU, UG_VALU,   KC_PSCR, KC_VOLD, KC_MUTE, KC_VOLU, KC_MPLY,
                    _______, _______, _______,   _______, _______, _______
    ),

    [_FN_E] = LAYOUT_split_3x5_3( // FN_E
        _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______,  _______,  _______,
        OS_GUI_E, OS_ALT_E, OS_CTL_E, OS_SFT_E, _______,    _______,  OS_SFT_E, OS_CTL_E, OS_ALT_E, OS_GUI_E,
        _______,  _______,  _______,  _______,  _______,    _______,  _______,  _______,  _______,  _______,
                    _______,  _______,  _______,    _______,  _______,  _______
    )
};

// ---------------------------------------------------------------------------
// One-shot mods
// ---------------------------------------------------------------------------

oneshot_state os_sft_state = os_up_unqueued;
oneshot_state os_ctl_state = os_up_unqueued;
oneshot_state os_alt_state = os_up_unqueued;
oneshot_state os_gui_state = os_up_unqueued;

// Pressing a BASE thumb layer key cancels pending mods: a pending mod that was
// never used ends up as a single tap of that mod (single Win / Alt / ...).
bool is_oneshot_cancel_key(uint16_t keycode) {
    switch (keycode) {
        case LA_NAV:
        case LA_NUM:
            return true;
        default:
            return false;
    }
}

// Mods and layer keys don't count as "using" a pending mod: this allows
// stacking mods and carrying them between layers (also through the FN key).
bool is_oneshot_ignored_key(uint16_t keycode) {
    switch (keycode) {
        case LA_NAV:
        case LA_NUM:
        case MO(_FN):
        case OS_SFT:
        case OS_CTL:
        case OS_ALT:
        case OS_GUI:
            return true;
        default:
            return false;
    }
}

// *_E bookkeeping: which pending mods were started from an *_E key.
enum { OSE_SFT = 1, OSE_CTL = 2, OSE_ALT = 4, OSE_GUI = 8 };
static uint8_t os_e_mask        = 0;
static bool    extra_suspended  = false;

static uint16_t os_normalize(uint16_t keycode, uint8_t *e_bit) {
    *e_bit = 0;
    switch (keycode) {
        case OS_SFT_E: *e_bit = OSE_SFT; return OS_SFT;
        case OS_CTL_E: *e_bit = OSE_CTL; return OS_CTL;
        case OS_ALT_E: *e_bit = OSE_ALT; return OS_ALT;
        case OS_GUI_E: *e_bit = OSE_GUI; return OS_GUI;
        default: return keycode;
    }
}

// While an *_E mod is pending the EXTRA letters are off (the next key is read
// from BASE); they come back as soon as no *_E mod is pending any more.
static void os_sync_extra(void) {
    if (os_sft_state == os_up_unqueued) os_e_mask &= ~OSE_SFT;
    if (os_ctl_state == os_up_unqueued) os_e_mask &= ~OSE_CTL;
    if (os_alt_state == os_up_unqueued) os_e_mask &= ~OSE_ALT;
    if (os_gui_state == os_up_unqueued) os_e_mask &= ~OSE_GUI;

    bool want = os_e_mask != 0;
    if (want != extra_suspended) {
        extra_suspended = want;
        if (layer_state_is(_RU)) {
            if (want) {
                layer_off(_EXTRA);
            } else {
                layer_on(_EXTRA);
            }
        }
    }
}

// ---------------------------------------------------------------------------
// RU / EN switching and macros
// ---------------------------------------------------------------------------

#define SW_DELAY_MS 40  // time for the OS to switch the layout

static void ru_on(void) {
    tap_code16(OS_LAYOUT_RU);
    layer_on(_RU);
    if (!extra_suspended) layer_on(_EXTRA);
}

static void us_off(void) {
    tap_code16(OS_LAYOUT_US);
    layer_off(_EXTRA);
    layer_off(_RU);
}

static void sw_type(uint16_t keycode) {
    tap_code16(OS_LAYOUT_US);
    wait_ms(SW_DELAY_MS);
    tap_code16(keycode);
    wait_ms(SW_DELAY_MS);
    tap_code16(OS_LAYOUT_RU);
}

static uint16_t last_press_time = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // --- one-shot mods (Callum OSM) ---
    uint8_t  e_bit = 0;
    uint16_t kc    = os_normalize(keycode, &e_bit);
    if (e_bit && record->event.pressed) os_e_mask |= e_bit;

    update_oneshot(&os_sft_state, KC_LSFT, OS_SFT, kc, record);
    update_oneshot(&os_ctl_state, KC_LCTL, OS_CTL, kc, record);
    update_oneshot(&os_alt_state, KC_LALT, OS_ALT, kc, record);
    update_oneshot(&os_gui_state, KC_LGUI, OS_GUI, kc, record);
    os_sync_extra();

    // --- custom keys (on press only) ---
    if (!record->event.pressed) {
        switch (keycode) {
            case SW_AT ... KB_BOOT:
                return false;
            default:
                return true;
        }
    }

    switch (keycode) {
        case SW_AT:   sw_type(KC_AT);   return false;
        case SW_HASH: sw_type(KC_HASH); return false;
        case SW_LBRC: sw_type(KC_LBRC); return false;
        case SW_RBRC: sw_type(KC_RBRC); return false;
        case SW_GRV:  sw_type(KC_GRV);  return false;
        case SW_DLR:  sw_type(KC_DLR);  return false;
        case SW_PIPE: sw_type(KC_PIPE); return false;
        case SW_TILD: sw_type(KC_TILD); return false;
        case SW_LT:   sw_type(KC_LT);   return false;
        case SW_GT:   sw_type(KC_GT);   return false;
        case SW_AMPR: sw_type(KC_AMPR); return false;

        case PAIR_PAR: SEND_STRING("()" SS_TAP(X_LEFT)); return false;
        case PAIR_DQ:  SEND_STRING("\"\"" SS_TAP(X_LEFT)); return false;
        case PAIR_AT:  SEND_STRING("@@" SS_TAP(X_LEFT)); return false;

        // home, -, space, [, space, ], space, end
        case CHKBOX:
            SEND_STRING(SS_TAP(X_HOME) "- [ ] " SS_TAP(X_END));
            return false;
        case CHKBOX_SW:
            tap_code16(OS_LAYOUT_US);
            wait_ms(SW_DELAY_MS);
            SEND_STRING(SS_TAP(X_HOME) "- [ ] " SS_TAP(X_END));
            wait_ms(SW_DELAY_MS);
            tap_code16(OS_LAYOUT_RU);
            return false;

        case RU_ON:  ru_on();  return false;
        case US_OFF: us_off(); return false;

        case KB_BOOT: {
            static bool     armed = false;
            static uint16_t t     = 0;
            if (armed && timer_elapsed(t) < 400) {
                reset_keyboard();
            }
            armed = true;
            t     = timer_read();
            return false;
        }
        default:
            return true;
    }
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) last_press_time = timer_read();
}

// ---------------------------------------------------------------------------
// *_E layers hang off the RU marker layer
// ---------------------------------------------------------------------------

#include "leds.c"

static layer_state_t derive(layer_state_t state, uint8_t base, uint8_t derived) {
    if (layer_state_cmp(state, _RU) && layer_state_cmp(state, base)) {
        return state | ((layer_state_t)1 << derived);
    }
    return state & ~((layer_state_t)1 << derived);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    state = derive(state, _NAV, _NAV_E);
    state = derive(state, _NUM, _NUM_E);
    state = derive(state, _FN, _FN_E);
    leds_update(state);
    return state;
}

// ---------------------------------------------------------------------------
// Combos (keycode based; each combo is gated by the highest active layer)
// ---------------------------------------------------------------------------

enum combos {
    C_BASE_US, C_BASE_RU,
    C_EX_US, C_EX_RU, C_EX_LBRC, C_EX_QUOT, C_EX_RBRC, C_EX_GRV,
    COMBO_LENGTH
};
uint16_t COMBO_LEN = COMBO_LENGTH;

const uint16_t PROGMEM base_us_keys[]   = {KC_L, KC_C, COMBO_END};      // l + c
const uint16_t PROGMEM base_ru_keys[]   = {KC_F, KC_U, COMBO_END};      // f + u
const uint16_t PROGMEM extra_us_keys[]  = {KC_W, KC_R, COMBO_END};      // w + r
const uint16_t PROGMEM extra_ru_keys[]  = {KC_U, KC_O, COMBO_END};      // u + o
const uint16_t PROGMEM extra_lbrc_keys[] = {KC_U, KC_I, COMBO_END};     // u + i  -> [  (х)
const uint16_t PROGMEM extra_quot_keys[] = {KC_I, KC_O, COMBO_END};     // i + o  -> '  (э)
const uint16_t PROGMEM extra_rbrc_keys[] = {KC_M, KC_COMM, COMBO_END};  // m + ,  -> ]  (ъ)
const uint16_t PROGMEM extra_grv_keys[]  = {KC_COMM, KC_DOT, COMBO_END};// , + .  -> `  (ё)

combo_t key_combos[] = {
    [C_BASE_US]  = COMBO(base_us_keys, OS_LAYOUT_US),
    [C_BASE_RU]  = COMBO_ACTION(base_ru_keys),
    [C_EX_US]    = COMBO_ACTION(extra_us_keys),
    [C_EX_RU]    = COMBO(extra_ru_keys, OS_LAYOUT_RU),
    [C_EX_LBRC]  = COMBO(extra_lbrc_keys, KC_LBRC),
    [C_EX_QUOT]  = COMBO(extra_quot_keys, KC_QUOT),
    [C_EX_RBRC]  = COMBO(extra_rbrc_keys, KC_RBRC),
    [C_EX_GRV]   = COMBO(extra_grv_keys, KC_GRV),
};

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (!pressed) return;
    switch (combo_index) {
        case C_BASE_RU: ru_on();  break;   // f + u
        case C_EX_US:   us_off(); break;   // w + r
    }
}

#define COMBO_PRIOR_IDLE_MS 150  // don't start a combo in the middle of fast typing

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    if (timer_elapsed(last_press_time) < COMBO_PRIOR_IDLE_MS) return false;
    uint8_t layer = get_highest_layer(layer_state);
    switch (combo_index) {
        case C_BASE_US:
        case C_BASE_RU:
            return layer == _BASE;
        default:
            return layer == _EXTRA;
    }
}
