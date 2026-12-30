# miryoku_ru — Miryoku + Russian + gaming (X.Tips X7S)

[Русская версия](readme.ru.md)

[Miryoku](https://github.com/manna-harbour/miryoku) (3x5+3 core, Colemak, GACS home row mods) for QMK on the X.Tips X7S (split 3x5+3, column-staggered, RGBLIGHT with one LED per half). This is a port of the reference implementation `keychron/k11_max/jis_encoder/rgb/keymaps/miryoku_ru` (Keychron K11 Max JIS), which stays the source of truth: the 3x5+3 core and the behaviour come from there, ported by its `PORTING.md` (class A, thumb cluster 3+3).

**Note: the alpha layout is plain Colemak, a deliberate departure from the Miryoku default (Colemak-DH).** See [Using your own alpha layout](#using-your-own-alpha-layout).

It is Miryoku with these changes:

| # | Change | Why |
|---|--------|-----|
| 1 | Adapted for Russian | Type Russian without giving up Miryoku or the usual shortcuts |
| 2 | Gaming features | Play on the same keyboard: no tap-hold latency, no layout juggling |
| 3 | Tap-hold tuning | Remove home row mod misfires during fast typing |
| 4 | Keys outside the 3x5+3 core | Not applicable: the X7S is the core itself |
| 5 | Colemak instead of Colemak-DH | Personal preference |

Everything added lives on combos and extra layers. If you disable the combos, you get Miryoku (with Colemak alphas) without the language and gaming features, with all the native base layers (BASE, BUTTON, NAV, MOUSE, MEDIA, NUM, SYM, FUN). EXTRA and TAP stay auxiliary layers, as upstream; both are reachable by tap dance. Without the combos language switching, entering GAME, leaving TAP by combo and the letters Х Э Ъ Ё are unreachable.

Build: `qmk compile -kb x7s -km miryoku_ru`

The keymap is static: VIA and Vial are disabled in `rules.mk` (a dynamic keymap would override layers, combos and tap dances from EEPROM). Layers use `LAYOUT_split_3x5_3`, defined in `keymap.c` on top of the x7s `LAYOUT`; the 2 unused bottom-row matrix slots per side are `XXXXXXX`. Requires a QMK base with Chordal Hold and Flow Tap.

## 1. Russian language

**Goal.** Type Russian on the familiar ЙЦУКЕН positions (as on a regular QWERTY board) while keeping Colemak Miryoku for Latin text, and keep shortcuts on the same keys in both languages.

**Implementation**

- **The OS owns the language, the keyboard always sends US keycodes.** BASE (Colemak, OS language US) is for Latin, EXTRA (QWERTY, OS language RU) is for Cyrillic: ЙЦУКЕН comes from the QWERTY positions.
- **Language switching** sends separate chords for US and RU instead of a shared toggle, so a repeated press can never flip the language the wrong way. Default: `Ctrl+Shift+8` → US, `Ctrl+Shift+7` → RU. The scheme is selectable on MEDIA (left index column): qwerty-T = `Ctrl+Space` (mobile, iPad, macOS), qwerty-G = `Ctrl+Shift+8/7` (default), qwerty-B = `Win+Space`. The choice lives in RAM only, so every power-up starts with the default.
- **Language and layer combos** (OS language, EXTRA / BASE switching) are listed with all other combos in the [Combos](#combos) table.
- **Ж Э Х Ъ Б Ю Ё.** On EXTRA, Ж is on `;` (right pinky home row, Gui mod-tap), Б and Ю on `,` and `.`. Х, Э, Ъ, Ё do not fit the 3x5 core and the board has no `[ ] ' `` ` keys, so they are combos (EXTRA only, see [Combos](#combos)).
- **SHORTCUT layer** (a copy of BASE) turns on automatically while Ctrl, Alt or Gui is held on EXTRA (Shift and AltGr do not count). Shortcuts stay on the BASE positions in Russian too. A mod-tap hold is processed before the buffered letter, so the letter already resolves on SHORTCUT.
- **Editing shortcuts** are chosen at build time with `U_SHORTCUTS` in `config.h`:

  | Value | Undo / cut / copy / paste / redo |
  |-------|----------------------------------|
  | `U_SC_WIN_INS` (default) | `Ctrl+Z` / `Ctrl+X` / `Ctrl+Ins` / `Shift+Ins` / `Ctrl+Y`; copy and paste also work in terminals |
  | `U_SC_WIN_CTRL` | `Ctrl+Z / X / C / V / Y`; note that `Ctrl+C` interrupts in a terminal |
  | `U_SC_MAC` | `Cmd+Z / X / C / V`, `Cmd+Shift+Z` |

- **EXTRA overlays** (NAV_E, NUM_E, SYM_E) sit on top of NAV, NUM, SYM only when EXTRA is the current alpha layer. They swap in keycodes that produce the same symbol the layer shows under the RU OS layout: `;` → `Shift+4`, `.` → `/`, `:` → `Shift+6`. NAV_E also puts `CW_RU` in place of `CW_TOGG`.
- **Russian Caps Word (`CW_RU`)** treats `; ' [ ] , . `` ` (ЖЭХЪБЮЁ) as letters; digits, Backspace, Delete and underscore do not end it. Shift + CW gives Caps Lock (key overrides).
- **Flow Tap** counts the ЖЭХЪБЮЁ positions as letters (see block 3).

## 2. Gaming

**Goal.** Play on the same keyboard: no tap-hold delay or misfires, familiar WASD, and every key reachable.

**Implementation**

- **TAP** on this board (column-staggered) is the BASE letters (Colemak) without tap-holds, as in Miryoku: a training layer without home row mods, not a game layer. Thumbs: Esc, Space, Tab | Enter, Backspace, Delete. Entered by tap dance (`TD_TAP`); the board has no Mac/Win switch, so it is left with the q + ' combo (both top-row pinky keys), which returns to the alpha layer (BASE or EXTRA) used before TAP.
- **GAME** is a separate default layer, entered by a combo on the top-row middle fingers (see [Combos](#combos)). No tap-holds. The layer you entered from is remembered.
- **GAME layout.** WASD is shifted one column to the right (Shift and Ctrl under the pinky), arrows on the right as an inverted T. Thumbs: Alt, Space, GMFN on the left; Enter, Space, FUN on the right.
- **GMFN** (gaming function layer, held with the left inner thumb on GAME): digits 1–9 under WASD, the QWERTY keys GAME hides (T, Y–P, G, H–;, B, N–/), Esc, PrintScreen and Caps Lock.
- **Leaving GAME**: hold GMFN and press the right inner thumb (`GAME_EXIT`). It returns to the alpha layer used before GAME.
- **Layer order.** GAME is a default layer, so it sits below FUN and GMFN, otherwise they could not cover it.

## 3. Tap-hold tuning

**Goal.** Home row mods must not fire during fast typing and rolls, yet must trigger reliably on a deliberate hold.

**Implementation** (`config.h` and the functions in `keymap.c`)

- **Chordal Hold**: a chord of fingers on the same hand is always a tap. The hand map is `chordal_hold_layout`: thumbs are `*` (either hand), the rest follow the half of the split. Exception: `LT(BUTTON)` on qwerty-Z (tap Z, on BASE and EXTRA) and `/` as the **held** key bypasses Chordal Hold, so BUTTON works with one hand. As the **second** key of a chord they follow the normal rule (Ctrl+Z needs the Ctrl on the other hand).
- **Permissive Hold** for Ctrl, Alt, Gui, AltGr and thumbs. **Hold On Other Key Press** for Shift only (the hold fires as soon as another key is pressed).
- **Tapping term per finger** (ms): index (Shift) 130; middle (Ctrl), ring (Alt), AltGr 160; pinky (Gui) and `LT(BUTTON)` 180; thumbs 150. Fallback 160.
- **Flow Tap** (fast typing resolves to a tap), per finger (ms): index 120 (0 right after a thumb, so a capital after Space still works), middle 140, ring, pinky, AltGr, BUTTON 150, thumbs 0 (layers must engage right after typing). Applies only between letters, Space and the ЖЭХЪБЮЁ keys, and is off while Ctrl, Alt or Gui is held (a hotkey is in progress).
- **Quick Tap Term 0**: tap then hold gives a hold (as in Miryoku); no autorepeat on tap-hold keys.
- **Retro tapping** for home row mods only. A lone Alt or Gui is neutralized with `F18`, so neither the app menu nor the Start menu pops up.
- **One-shot is disabled** (`NO_ACTION_ONESHOT`). Mouse keys use the Miryoku defaults.

## 4. Keys outside the 3x5+3 core

Not applicable: the X7S has only the core. Compared to the reference, these extras do not exist here: number row (shifted symbols, media row, F13–F24), the `[ ] ' \` keys right of the core, arrows, Home, encoder, Mac/Win switch, wireless hosts and `BAT_LVL`. There is no physical Esc key, so `QK_BOOT` is not placed on MEDIA / FUN; the bootloader is the Miryoku double-tap `TD_BOOT` on NAV, MOUSE, MEDIA, NUM, SYM and FUN.

## Using your own alpha layout

The default here is Colemak. Miryoku itself defaults to Colemak-DH, which is kept in `keymap.c` as a commented block next to the active one: comment out the Colemak `LAYER_BASE` / `LAYER_TAP` pair, uncomment the Colemak-DH one. Nothing else has to change.

For any other layout:

- **`LAYER_BASE`** in `keymap.c`: replace the letters. Keep the wrappers on their positions (`LGUI_T`, `LALT_T`, `LCTL_T`, `LSFT_T` on the home row, `ALGR_T` and `LT(U_BUTTON, ...)` on the bottom row). SHORTCUT follows automatically.
- **`LAYER_TAP`**: the same letters without wrappers.
- **Combos** (`cmb_b_us`, `cmb_b_ru`, `cmb_game_cm`, `cmb_tap_exit`): they are defined by keycodes, not positions. Put in the keycodes your layout has on these positions, or pick other keys if the new pair is a frequent bigram:

  | Array | Positions (qwerty) | Colemak |
  |-------|--------------------|---------|
  | `cmb_b_us` | W + R | w + p |
  | `cmb_b_ru` | U + O | l + y |
  | `cmb_game_cm` | E + I | f + u |
  | `cmb_tap_exit` | Q + P | q + ' |

  If a combo key is a mod-tap or layer-tap, write the whole keycode, e.g. `LSFT_T(KC_N)`.
- **Combos table** in the readme: update the letters.

EXTRA combos, tap-hold tuning, Chordal Hold and RGB do not depend on the BASE letters.

## Combos

All combos in one table. `COMBO_TERM` is 50 ms. A combo fires only when its alpha layer is on top (no momentary layer held, no SHORTCUT). Keys are named as printed on that layer: Colemak letters on BASE and TAP, QWERTY letters on EXTRA.

| Layer | Keys | Action | Group |
|-------|------|--------|-------|
| BASE | w + p | OS language US | Language |
| BASE | l + y | OS language RU and EXTRA layer | Language |
| BASE, TAP | f + u | enter GAME | Game |
| EXTRA | w + r | OS language US and BASE layer | Language |
| EXTRA | u + o | OS language RU | Language |
| EXTRA | u + i | `[` (х) | Letter |
| EXTRA | i + o | `'` (э) | Letter |
| EXTRA | m + , | `]` (ъ) | Letter |
| EXTRA | , + . | `` ` `` (ё) | Letter |
| EXTRA | e + i | enter GAME | Game |
| TAP | q + ' | back to the alpha layer used before TAP | TAP |

## Layers

| # | Layer | Notes |
|---|-------|-------|
| 0 | BASE | Colemak (not the Miryoku default), `'` instead of `;` (core keys only), Miryoku HRM (GACS), LT thumbs, BUTTON on Z and / |
| 1 | TAP | BASE letters (Colemak), no tap-hold, Miryoku TAP thumbs; training layer. Left by the q + ' combo |
| 2 | EXTRA | Plain QWERTY with `;` in place (Ж), same HRM / LT positions as BASE |
| 3 | GAME | Default layer, entered by combo. WASD shifted one column right, arrows on the right; thumbs → Alt / Space / GMFN, Enter / Space / FUN |
| 4 | SHORTCUT | Copy of BASE. Turns on automatically while Ctrl, Alt or Gui is held on EXTRA |
| 5 | BUTTON | Copy-paste and typical shortcuts for working together with the mouse: undo / cut / copy / paste / redo on the top and bottom letter rows, mirrored so either hand can press them while the other holds the mouse. Mods on the home row. Thumbs: mouse buttons. Shortcuts follow `U_SHORTCUTS` |
| 6 | NAV | Miryoku, extra Del |
| 7 | NAV_E | Overlay for NAV+EXTRA: `CW_RU` instead of `CW_TOGG` |
| 8 | MOUSE | Miryoku, extra Del, `JIGGLE` on the qwerty-H position |
| 9 | MEDIA | Miryoku, extra Del; language scheme on the left index column |
| 10 | NUM | Miryoku, extra Del |
| 11 | NUM_E | Overlay for NUM+EXTRA: `;` → `$`, `.` → `/` |
| 12 | SYM | Miryoku, extra Del |
| 13 | SYM_E | Overlay for SYM+EXTRA: `:` → `^` |
| 14 | FUN | Miryoku, extra Del |
| 15 | GMFN | Gaming function layer (held on GAME); right inner thumb = back to the alpha layer used before GAME |

Miryoku layers with an untouched core: BUTTON, NAV, MOUSE, MEDIA, NUM, SYM, FUN. Added: GAME, GMFN, SHORTCUT and the NAV_E, NUM_E, SYM_E overlays. EXTRA and TAP are auxiliary, as upstream.

Layer order is the same as in the reference (BASE 0, TAP 1). The X7S has no Mac/Win switch, so the hardware does not require it; it is kept for parity.

16 layers is the limit of the default 16-bit `layer_state_t`; one more needs `LAYER_STATE_32BIT`.

## RGB layer indicator

Zone RGB: the two LEDs (one per half) show the highest active layer with a steady colour (no blinking, no animation). The palettes and hues are the same as in the reference. The layer colours are drawn with RGBLIGHT layers over a static base mode, so `UG_TOGG` on MEDIA switches the indicator off, and `UG_VALU` / `UG_VALD` set its brightness (`RGBLIGHT_LAYERS_RETAIN_VAL`).

The colour follows the highest active layer, the palette follows the default layer:

- **EN** (BASE, TAP and anything held on them): greens, teals, cyans, blues. BASE is emerald green, TAP green.
- **RU** (EXTRA, SHORTCUT, NAV_E / NUM_E / SYM_E, anything held on EXTRA): crimson, reds, oranges, ambers, yellow. Every RU hue is RU_BASE + (EN − EN_BASE) × 4/5. SHORTCUT keeps the EXTRA colour, so Ctrl+C in Russian does not flicker the LEDs.
- **GAME** (GAME, GMFN, FUN held on GAME): washed-out pastels (pale green / yellow / pink).

Tuning lives in `keymap.c` (`LED_PAIR(...)` hues, `U_LED_EN_BASE` / `U_LED_RU_BASE`, `U_LED_PASTEL`) and `config.h` (`RGBLIGHT_MAX_LAYERS`, `RGBLIGHT_DEFAULT_*`). Defaults only apply to a fresh EEPROM; the static mode is also forced at power-up without saving.

**Mouse jiggler.** The X7S has no Digital Rain effect, so while the jiggler runs the layer colours are switched off and the jiggler's own rainbow shows; on stop the saved RGB state and the indicator return.

## Mouse jiggler

**Goal.** Keep the host from sleeping or locking the screen with the smallest possible movement. The cursor looks still, so an external mouse stays usable (unlike circular jigglers that keep the pointer moving all the time).

**Usage.** Tap `JIGGLE` on the MOUSE layer (qwerty-H position) to start. Any key press stops it.

**Logic** (standalone module `jiggler.c` / `jiggler.h`, identical to the reference; API: `jiggler_start()`, `jiggler_stop()`, `jiggler_toggle()`, `jiggler_is_active()`)

- **Start.** `jiggler_start()` does nothing if already active. Otherwise it schedules a deferred callback every `JIGGLER_INTERVAL_MS` (15 s). The first nudge comes after the first interval, not immediately.
- **Movement.** Each callback sends a mouse report with only `x` set: 1 px right, next time 1 px back left, alternating. The cursor never drifts.
- **Stop.** The hook sits at the very top of `process_record_user`: any key *press* stops the jiggler. The key is still processed normally, except `JIGGLE` itself, which then acts as a toggle-off and is swallowed. Key releases do not stop it. If the pointer is currently 1 px right of where it started, stop sends one more nudge to bring it back.
- **RGB indicator.** While active, the LEDs cycle through all hues: static colour mode, hue +1 every 40 ms (256 steps, about 10 s per cycle), full saturation, maximum allowed brightness (RGBLIGHT). On start the previous state (on/off, mode, hue, saturation, value, speed) is saved; on stop it is restored exactly, including turning the LEDs off if they were off. Only the `noeeprom` calls are used, so EEPROM is never touched.
- **Requirements.** `DEFERRED_EXEC_ENABLE = yes`, a mouse HID interface (`MOUSEKEY_ENABLE = yes`) and `SRC += jiggler.c` in `rules.mk`. The build fails with an `#error` if the first two are missing.
- **Options** (`config.h`, defaults shown): `JIGGLER_INTERVAL_MS 15000`, `JIGGLER_STEP_PX 1`, `JIGGLER_RGB_STEP_MS 40`, `JIGGLER_RGB_SAT 255`, `JIGGLER_RGB_VAL` (the RGB limit), `JIGGLER_NO_RGB` (disable the indicator).
