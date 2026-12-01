COMBO_ENABLE        = yes
TAP_DANCE_ENABLE    = yes
CAPS_WORD_ENABLE    = yes
KEY_OVERRIDE_ENABLE = yes
MOUSEKEY_ENABLE     = yes
EXTRAKEY_ENABLE     = yes
DEFERRED_EXEC_ENABLE = yes  # mouse jiggler
SRC += jiggler.c

# Static keymap: 16 layers, combos and tap dances live in firmware.
# VIA/Vial dynamic keymap would override layers from EEPROM, so keep them off.
VIA_ENABLE  = no
VIAL_ENABLE = no
