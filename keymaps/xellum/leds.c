// Layer indicator colours (2 RGB LEDs, one per half).
// Index 0 is the caps lock indicator, index N+1 is layer N.
// Remember to keep the colour of layer 0 in sync with keyboard_post_init_kb in x7s.c
#define LED_LAYER(name, color) \
    const rgblight_segment_t PROGMEM name[] = RGBLIGHT_LAYER_SEGMENTS({0, 2, color})

LED_LAYER(led_caps,  HSV_WHITE);
LED_LAYER(led_ru,    HSV_RED);         // _RU    RU mode on
LED_LAYER(led_extra, HSV_CYAN);        // _EXTRA RU letters
LED_LAYER(led_game,  HSV_CORAL);       // _GAME
LED_LAYER(led_gmfn,  HSV_SPRINGGREEN); // _GMFN
LED_LAYER(led_nav,   HSV_GREEN);       // _NAV
LED_LAYER(led_nav_e, HSV_GREEN);       // _NAV_E
LED_LAYER(led_num,   HSV_ORANGE);      // _NUM
LED_LAYER(led_num_e, HSV_ORANGE);      // _NUM_E
LED_LAYER(led_fn,    HSV_PURPLE);      // _FN
LED_LAYER(led_fn_e,  HSV_PURPLE);      // _FN_E

const rgblight_segment_t *const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    led_caps, led_ru, led_extra, led_game, led_gmfn, led_nav, led_nav_e, led_num, led_num_e, led_fn, led_fn_e);

void keyboard_post_init_user(void) {
    rgblight_layers = my_rgb_layers;
}

// called from layer_state_set_user (keymap.c)
static void leds_update(layer_state_t state) {
    for (uint8_t l = _RU; l <= _FN_E; l++) {
        rgblight_set_layer_state(l, layer_state_cmp(state, l));   // list index = layer (caps takes slot 0)
    }
}

bool led_update_user(led_t led_state) {
    rgblight_set_layer_state(0, led_state.caps_lock);
    return true;
}
