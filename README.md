# Callum Mods

One-shot modifiers for QMK with no timers, after [Callum Oakley's design](https://github.com/qmk/qmk_firmware/tree/user-keymaps-still-present/users/callum).

- **Tap** one and it stays down for the next key, then lets go.
- **Hold** one and it is a plain modifier for as long as it is held.
- **Tap several** and they stack: tap Cmd, then Shift, then a letter.
- **Tap one again** to cancel it.

Layer keys (`MO()`) and the plain modifier keys don't use up a waiting mod, so you can tap a mod on one layer and type the key on another.

QMK's own one-shot mods (`OSM()`) decide between a tap and a hold with `TAPPING_TERM`. These decide from the order of the key events alone, so a quick press that rolls into the next key is never mistaken for a hold.

## Differences from Callum's original

- **A second tap cancels** the waiting mod. Callum's version uses separate cancel keys.
- **Every combination of the four modifiers** has a key of its own, Meh and Hyper included.
- **Mods that overlap are kept.** Hyper holds Shift too, so letting go of Hyper doesn't drop the Shift that the Shift key is still holding, and the other way around.
- **Your keymap picks the modifiers.** Define `get_callum_mods()` to change what a key holds (see below).
- **No setup in your keymap.** It is a community module: no `process_record_user` call and no list of cancel or ignore keys.

## Keycodes

| Key | Aliases | Holds |
| --- | --- | --- |
| `CALLUM_CMD` | `CM_CMD`, `CM_GUI`, `CM_WIN` | GUI (Cmd, Win) |
| `CALLUM_OPT` | `CM_OPT`, `CM_ALT` | Alt (Opt) |
| `CALLUM_CTL` | `CM_CTL` | Ctrl |
| `CALLUM_SFT` | `CM_SFT` | Shift |
| `CALLUM_CS` | `CM_CS` | Ctrl+Shift |
| `CALLUM_CA` | `CM_CA` | Ctrl+Alt |
| `CALLUM_CG` | `CM_CG` | Ctrl+GUI |
| `CALLUM_SA` | `CM_SA` | Shift+Alt |
| `CALLUM_SG` | `CM_SG` | Shift+GUI |
| `CALLUM_AG` | `CM_AG` | Alt+GUI |
| `CALLUM_CSG` | `CM_CSG` | Ctrl+Shift+GUI |
| `CALLUM_CAG` | `CM_CAG` | Ctrl+Alt+GUI |
| `CALLUM_SAG` | `CM_SAG` | Shift+Alt+GUI |
| `CALLUM_MEH` | `CM_MEH` | Ctrl+Shift+Alt (Meh) |
| `CALLUM_HYPR` | `CM_HYPR` | Ctrl+Shift+Alt+GUI (Hyper) |

The combinations are named as QMK's own modifier macros are: `CM_CS` holds what `LCS()` adds, `CM_CAG` what `LCAG()` adds, and so on.

The aliases share the `CM_` prefix with `keymap_colemak.h`. Use the full names in a keymap that includes it.

## Changing the modifiers

To make a key hold something else, define `get_callum_mods()` in your keymap. It gets the keycode and returns `MOD_BIT()`s; `callum_mods_default()` gives the table above for the keys you don't change:

```c
#include "callum_mods.h"

uint8_t get_callum_mods(uint16_t keycode) {
    switch (keycode) {
        case CM_HYPR: return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI);  // Meh
    }
    return callum_mods_default(keycode);
}
```

## Adding it to your keymap

1. Add the module to your QMK userspace, either way:

   **All of ohshitgorillas' modules** ([qmk_modules](https://github.com/ohshitgorillas/qmk_modules)):
   ```bash
   git submodule add https://github.com/ohshitgorillas/qmk_modules.git modules/ohshitgorillas
   git submodule update --init --recursive
   ```

   **This module alone:**
   ```bash
   git submodule add https://github.com/ohshitgorillas/qmk-callummods.git modules/ohshitgorillas/callum_mods
   ```

   The folder must be named `callum_mods`: QMK names the module's functions after it.

2. Add it to your `keymap.json`:

   ```json
   {
       "modules": ["ohshitgorillas/callum_mods"]
   }
   ```

3. Put the keys on a layer, for example the home row of a navigation layer:

   ```c
   CM_CMD, CM_CTL, CM_OPT, CM_SFT,
   ```

The module handles keys in `pre_process_record`, before tap dance, Leader and the rest of QMK, so those keys get the mod too. To change its handling, define `pre_process_record_callum_mods_kb()` in your keymap.

## Credit

The design is Callum Oakley's, from his userspace in QMK. This is a rewrite as a community module, MIT-licensed.
