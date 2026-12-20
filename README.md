# Callum Mods

One-shot modifiers for QMK with no timers, after [Callum Oakley's design](https://github.com/qmk/qmk_firmware/tree/user-keymaps-still-present/users/callum).

- **Tap** one and it stays down for the next key, then lets go.
- **Hold** one and it is a plain modifier for as long as it is held.
- **Tap several** and they stack: tap Cmd, then Shift, then a letter.
- **Tap one again** to cancel it.

Layer keys (`MO()`) and the plain modifier keys don't use up a waiting mod, so you can tap a mod on one layer and type the key on another.

QMK's own one-shot mods (`OSM()`) decide between a tap and a hold with `TAPPING_TERM`. These decide from the order of the key events alone, so a quick press that rolls into the next key is never mistaken for a hold.

## Differences from Callum's original

- **A mod is used up when the next key goes down,** not when it comes back up as in Callum's. Tap Shift and roll through two letters, pressing the second before releasing the first: Callum's shifts both, these shift only the first.
- **A second tap cancels** the waiting mod, and so does `CM_CNCL`, which cancels them all.
- **Every combination of the four modifiers** has a key of its own, Meh and Hyper included. Keys that share a modifier don't drop it from each other.
- **Defaults for everything.** Callum's needs a `process_record_user` call and a list of cancel and ignored keys in your keymap. This is a community module: list it in `keymap.json` and it works, and you can change the modifiers, the ignored keys and the cancel keys from your keymap (see below).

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
| `CALLUM_CANCEL` | `CM_CNCL` | nothing: cancels every waiting mod |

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

## Ignored keys

An ignored key doesn't use up a waiting mod: tap Cmd, press an ignored key, and Cmd still waits for the next one. The default is the modifier keys and `MO()` layer keys. To change it, define `is_callum_ignored_key()`; keep the default's test if you want those too:

```c
#include "callum_mods.h"

bool is_callum_ignored_key(uint16_t keycode) {
    switch (keycode) {
        case TT(1):  // a layer key that isn't MO()
            return true;
    }
    return IS_MODIFIER_KEYCODE(keycode) || IS_QK_MOMENTARY(keycode);
}
```

## Cancel keys

`CM_CNCL` cancels every waiting mod and does nothing else. A mod you are holding down stays down until you let go of it, then lets go without waiting for the next key. To make other keys cancel too, define `is_callum_cancel_key()`. Such a key cancels the mods first and then does its own job, unmodified:

```c
#include "callum_mods.h"

bool is_callum_cancel_key(uint16_t keycode) {
    return keycode == KC_ESC;  // Esc clears the waiting mods and sends Esc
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
