// Callum Mods: one-shot modifiers with no timers. See README.md.
#pragma once

#include "quantum.h"

// The modifiers a Callum key holds, as MOD_BIT()s. Define it in your keymap
// to change them; the default is callum_mods_default().
uint8_t get_callum_mods(uint16_t keycode);

// The modifiers each key is named for: CM_CMD holds GUI, CM_CS Ctrl+Shift,
// CM_HYPR all four (the table in README.md)
uint8_t callum_mods_default(uint16_t keycode);
