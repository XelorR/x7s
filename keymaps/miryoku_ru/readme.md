# miryoku_ru — Miryoku + RU (ЙЦУКЕН) for X.Tips X7S

Build: `qmk compile -kb x7s -km miryoku_ru`

Static QMK keymap: VIA and Vial are disabled in `rules.mk`, so everything lives in firmware.
Layers use `LAYOUT_split_3x5_3` (defined in `keymap.c` on top of the x7s `LAYOUT`; the 2 unused bottom-row matrix slots per side are `XXXXXXX`).

OS hotkeys assumed: `Ctrl+Shift+8` → US, `Ctrl+Shift+7` → RU.

## Layers

| # | Layer | Notes |
|---|-------|-------|
| 0 | BASE | Colemak (not DH), `'` instead of `;`, Miryoku HRM (GACS), LT thumbs, BUTTON on Z and / |
| 1 | EXTRA | Plain QWERTY with `;` in place (Ж), same HRM / LT positions as BASE |
| 2 | TAP | Colemak, no tap-hold |
| 3 | GAME | Default layer, entered by combo: middle fingers, top row (Colemak f+u / qwerty e+i) |
| 4 | SHORTCUT | Copy of BASE. Turns on automatically while Ctrl, Alt or Gui is held on EXTRA |
| 5 | BUTTON | Colemak positions with Ctrl (`^a ^r ^s ^t`…) for one-handed shortcuts; exceptions below. Thumbs: mouse buttons |
| 6 | NAV | Miryoku, extra Del |
| 7 | NAV_E | Overlay for NAV+EXTRA: `CW_RU` instead of `CW_TOGG` |
| 8 | MOUSE | Miryoku, extra Del, `JIGGLE` on qwerty-H position |
| 9 | MEDIA | Miryoku, extra Del |
| 10 | NUM | Miryoku, extra Del |
| 11 | NUM_E | Overlay for NUM+EXTRA: `;` → `$` (Shift+4 = `;` in RU) |
| 12 | SYM | Miryoku, extra Del |
| 13 | SYM_E | Overlay for SYM+EXTRA: `:` → `^` (Shift+6 = `:` in RU) |
| 14 | FUN | Miryoku, extra Del |
| 15 | GMFN | Gaming function layer; `base*` = back to the alpha layer used before GAME |

## Combos

| Layer | Keys | Action |
|-------|------|--------|
| BASE | w + p | US layout |
| BASE | l + y | RU layout + EXTRA |
| EXTRA | w + r | US layout + BASE |
| EXTRA | u + o | RU layout |
| EXTRA | u + i | `[` (х) |
| EXTRA | i + o | `'` (э) |
| EXTRA | m + , | `]` (ъ) |
| EXTRA | , + . | `` ` `` (ё) |
| BASE, TAP | f + u | GAME |
| EXTRA | e + i | GAME |

## Tap-hold

* Chordal Hold: same hand → tap; thumbs and BUTTON layer-taps are `*`.
* Shift (index): Hold On Other Key Press. Other mods and thumbs: Permissive Hold.
* Tapping term: index 130, middle/ring/AltGr 160, pinky/BUTTON 180, thumbs 150.
* Flow Tap: index 120 (0 after a thumb key), middle 140, ring/pinky 150, thumbs 0.
* Quick Tap 0. Retro tapping only for home-row mods, with an F18 neutralizer for lone Alt/Win.
* No one-shot mods (`NO_ACTION_ONESHOT`): NAV / MOUSE / MEDIA have plain held mods.

## BUTTON layer

Hold Z or `/` (either hand), then press a key at its Colemak position: every letter
is sent with Ctrl. Keycodes are Colemak, so shortcuts land on the same physical keys
in BASE and EXTRA (same idea as SHORTCUT). Exceptions:

| Position | Instead of | Sends |
|----------|------------|-------|
| q | `^q` | `Alt+F4` |
| c | `^c` | `Ctrl+Ins` |
| v | `^v` | `Shift+Ins` |
| `'` (top right) | `^'` | My Computer (`KC_MYCM`) |

## Mouse jiggler

`JIGGLE` on MOUSE (right hand, home row, inner column = qwerty-H) starts the jiggler.
Any key press stops it (pressing `JIGGLE` again just stops it).
It lives in a standalone module (`jiggler.c` / `jiggler.h`) that can be dropped
into any QMK keymap — see the header of `jiggler.h`.

* Every 15 s the pointer moves 1 px right, 15 s later 1 px back left. The cursor
  looks still, so an external mouse can be used while the jiggler runs.
* While active, the RGB LEDs cycle through all hues. On stop, the previous RGB
  state (on/off, mode, HSV, speed) is restored exactly; EEPROM is not touched.
* Requires `DEFERRED_EXEC_ENABLE = yes` and `SRC += jiggler.c` (set in `rules.mk`).
