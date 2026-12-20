// Callum Mods: one-shot modifiers with no timers. See README.md.
#pragma once

#include "quantum.h"

// The modifiers a Callum key holds, as MOD_BIT()s. Define it in your keymap
// to change them; the default is callum_mods_default().
uint8_t get_callum_mods(uint16_t keycode);

// The modifiers each key is named for: CM_CMD holds GUI, CM_CS Ctrl+Shift,
// CM_HYPR all four (the table in README.md)
uint8_t callum_mods_default(uint16_t keycode);

// Keys that don't use up a waiting mod. The default is the modifier keys and
// MO() layer keys. Define it in your keymap to change them.
bool is_callum_ignored_key(uint16_t keycode);

// Keys that cancel every waiting mod and then do what they do, besides
// CM_CNCL, which only cancels. The default is none. Define it in your keymap
// to add some.
bool is_callum_cancel_key(uint16_t keycode);
