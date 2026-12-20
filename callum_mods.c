/* Callum Mods: one-shot modifiers with no timers, after Callum Oakley's design.
 *
 * Tap one and it stays down for the next key, then lets go. Hold one and it
 * is a plain modifier for as long as it is held. Tap several and they stack.
 * Tap one a second time to cancel it. Layer keys and the plain modifier keys
 * do not use up a waiting mod.
 */

#include "callum_mods.h"

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 0, 0);

// the keycodes are declared in qmk_module.json, in this order
#define CALLUM_FIRST CALLUM_CMD
#define CALLUM_LAST  CALLUM_HYPR  // the last mod in qmk_module.json; CALLUM_CANCEL follows it
#define CALLUM_KEYS  (CALLUM_LAST - CALLUM_FIRST + 1)

enum callum_state {
    IDLE,       // up, doing nothing
    HELD,       // down, no other key pressed yet
    HELD_USED,  // down, and another key was pressed: a plain modifier
    QUEUED,     // tapped: stays down, waiting for the next key
    APPLIED,    // the next key is down with it; lets go when that key comes up
};

static uint8_t state[CALLUM_KEYS];
static uint8_t sent[CALLUM_KEYS];  // the modifiers each key is holding down now

// The modifiers a key holds unless the keymap says otherwise
uint8_t callum_mods_default(uint16_t keycode) {
    switch (keycode) {
        case CALLUM_CMD:  return MOD_BIT(KC_LGUI);
        case CALLUM_OPT:  return MOD_BIT(KC_LALT);
        case CALLUM_CTL:  return MOD_BIT(KC_LCTL);
        case CALLUM_SFT:  return MOD_BIT(KC_LSFT);
        case CALLUM_CS:   return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT);
        case CALLUM_CA:   return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT);
        case CALLUM_CG:   return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI);
        case CALLUM_SA:   return MOD_BIT(KC_LSFT) | MOD_BIT(KC_LALT);
        case CALLUM_SG:   return MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI);
        case CALLUM_AG:   return MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI);
        case CALLUM_CSG:  return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI);
        case CALLUM_CAG:  return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI);
        case CALLUM_SAG:  return MOD_BIT(KC_LSFT) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI);
        case CALLUM_MEH:  return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT) | MOD_BIT(KC_LALT);
        case CALLUM_HYPR: return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI);
    }
    return 0;
}

// A keymap can define its own to change what a key holds
__attribute__((weak)) uint8_t get_callum_mods(uint16_t keycode) {
    return callum_mods_default(keycode);
}

static void hold(uint8_t i, uint16_t keycode) {
    sent[i]  = get_callum_mods(keycode);
    state[i] = HELD;
    register_mods(sent[i]);
}

static void let_go(uint8_t i) {
    // keep any modifier another key is still holding (Hyper and Shift)
    uint8_t others = 0;
    for (uint8_t j = 0; j < CALLUM_KEYS; j++) {
        if (j != i) {
            others |= sent[j];
        }
    }
    unregister_mods(sent[i] & ~others);
    sent[i]  = 0;
    state[i] = IDLE;
}

// Keys that do not use up a waiting mod. A keymap can define its own.
__attribute__((weak)) bool is_callum_ignored_key(uint16_t keycode) {
    return IS_MODIFIER_KEYCODE(keycode) || IS_QK_MOMENTARY(keycode);
}

// Keys that cancel every waiting mod, besides CM_CNCL, and then do what they
// do. A keymap can define its own; the default is none.
__attribute__((weak)) bool is_callum_cancel_key(uint16_t keycode) {
    return false;
}

// Every waiting mod lets go, and a mod held down now lets go when it comes
// up, without waiting for the next key
static void cancel_all(void) {
    for (uint8_t i = 0; i < CALLUM_KEYS; i++) {
        if (state[i] == QUEUED || state[i] == APPLIED) {
            let_go(i);
        } else if (state[i] == HELD) {
            state[i] = HELD_USED;
        }
    }
}

// Runs before tap dance and the rest of QMK's key handling, so a tap dance or
// a Leader key on the next key still gets the mod.
bool pre_process_record_callum_mods(uint16_t keycode, keyrecord_t *record) {
    if (!pre_process_record_callum_mods_kb(keycode, record)) {
        return false;
    }

    const bool pressed = record->event.pressed;

    // one of this module's keys
    if (keycode >= CALLUM_FIRST && keycode <= CALLUM_LAST) {
        const uint8_t i = keycode - CALLUM_FIRST;
        if (pressed) {
            if (state[i] == IDLE) {
                hold(i, keycode);
            } else {
                let_go(i);  // a second tap cancels
            }
        } else if (state[i] == HELD) {
            state[i] = QUEUED;
        } else if (state[i] == HELD_USED) {
            let_go(i);
        }
        return false;
    }

    // a cancel key: CM_CNCL does nothing else, the keymap's own go on
    if (keycode == CALLUM_CANCEL || is_callum_cancel_key(keycode)) {
        if (pressed) {
            cancel_all();
        }
        return keycode != CALLUM_CANCEL;
    }

    if (is_callum_ignored_key(keycode)) {
        return true;
    }

    // any other key
    for (uint8_t i = 0; i < CALLUM_KEYS; i++) {
        if (pressed && state[i] == HELD) {
            state[i] = HELD_USED;
        } else if (pressed && state[i] == QUEUED) {
            state[i] = APPLIED;
        } else if (state[i] == APPLIED) {
            // the key it was for came up, or a second key went down
            let_go(i);
        }
    }
    return true;
}
