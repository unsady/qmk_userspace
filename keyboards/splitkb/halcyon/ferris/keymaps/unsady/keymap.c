// Copyright 2026 unsady
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layers {
    _QWERTY = 0,
    _NAV,
    _SYM,
    _NUM,
    _ADJUST,
    _WIN,
    _GAME,
    _GAME_ESC,
    _LEADER,
    _TABS,
};

enum custom_keycodes {
    MY_ARR = SAFE_RANGE,
    MY_LANG,
    LEAD_RAYCAST,
    LEAD_EXIT,
    LEAD_VOICE,
    LEAD_TABS,
    LEAD_NUM,
    LEAD_SAVE,
    LEAD_BUILD,
};

#define LEADER   TO(_LEADER)
// Tap switches the input language (see process_record_user), hold is _NAV.
#define NAV      LT(_NAV, KC_NO)
#define SYM_SPC  LT(_SYM, KC_SPC)
#define NUM      MO(_NUM)
#define WIN      LM(_WIN, MOD_LGUI)
#define ONE_CMD  OSM(MOD_LGUI)
#define ONE_CTL  OSM(MOD_LCTL)
#define ONE_ALT  OSM(MOD_LALT)
#define ONE_SFT  OSM(MOD_LSFT)
#define GAME_ESC LT(_GAME_ESC, KC_ESC)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT_split_3x5_2(
        KC_Q,       KC_W,       KC_E,       KC_R,       KC_T,          KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,
        KC_A,       KC_S,       KC_D,       KC_F,       KC_G,          KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,
        KC_Z,       KC_X,       KC_C,       KC_V,       KC_B,          KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,
                                            KC_BSPC,    NAV,           SYM_SPC,    ONE_SFT
    ),
    [_NAV] = LAYOUT_split_3x5_2(
        G(KC_SPC),  HYPR(KC_W), HYPR(KC_E), HYPR(KC_R), HYPR(KC_T),    KC_PGUP,    KC_TAB,     KC_PGDN,    KC_BSPC,    KC_ESC,
        ONE_CTL,    ONE_ALT,    ONE_CMD,    ONE_SFT,    MY_LANG,       KC_LEFT,    KC_DOWN,    KC_UP,      KC_RGHT,    KC_ENT,
        G(KC_Z),    G(KC_X),    G(KC_C),    G(KC_V),    C(KC_C),       G(S(KC_N)), QK_REP,     A(KC_BSPC), CW_TOGG,    _______,
                                            _______,    _______,       NUM,        WIN
    ),
    [_SYM] = LAYOUT_split_3x5_2(
        KC_EXLM,    KC_AT,      KC_HASH,    KC_DLR,     KC_PERC,       _______,    KC_EQL,     KC_PLUS,    KC_MINS,    KC_UNDS,
        KC_ASTR,    KC_LBRC,    KC_LCBR,    KC_LPRN,    KC_AMPR,       KC_PIPE,    KC_QUOT,    KC_DQUO,    KC_GRV,     KC_ASTR,
        _______,    KC_RBRC,    KC_RCBR,    KC_RPRN,    KC_CIRC,       _______,    KC_TILD,    _______,    _______,    KC_BSLS,
                                            _______,    _______,       NUM,        _______
    ),
    [_NUM] = LAYOUT_split_3x5_2(
        KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,         KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        KC_7,       KC_5,       KC_3,       KC_1,       KC_9,          KC_8,       KC_0,       KC_2,       KC_4,       KC_6,
        KC_DOT,     KC_PLUS,    KC_MINS,    KC_ASTR,    KC_PERC,       KC_SLSH,    KC_EQL,     KC_COLN,    KC_COMM,    KC_UNDS,
                                            KC_NO,      KC_NO,         KC_NO,      KC_NO
    ),
    [_ADJUST] = LAYOUT_split_3x5_2(
        TO(_QWERTY),RM_NEXT,    RM_HUEU,    RM_SATU,    RM_VALU,       RM_SPDU,    MS_BTN1,    MS_WHLU,    MS_BTN2,    _______,
        RM_TOGG,    MS_BTN2,    KC_NO,      MS_BTN1,    KC_NO,         KC_NO,      MS_LEFT,    MS_DOWN,    MS_UP,      MS_RGHT,
        KC_NO,      RM_PREV,    RM_HUED,    RM_SATD,    RM_VALD,       RM_SPDD,    MS_WHLL,    MS_WHLD,    MS_WHLR,    KC_NO,
                                            _______,    _______,       _______,    _______
    ),
    // Held with Cmd (see WIN): app and window switching.
    [_WIN] = LAYOUT_split_3x5_2(
        KC_1,       KC_2,       KC_3,       KC_4,       KC_5,          KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        KC_GRV,     S(KC_TAB),  KC_Q,       KC_TAB,     KC_NO,         KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,         KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
                                            _______,    _______,       _______,    _______
    ),
    [_GAME] = LAYOUT_split_3x5_2(
        KC_NO,      KC_Q,       KC_W,       KC_E,       KC_R,          KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,
        KC_LSFT,    KC_A,       KC_S,       KC_D,       KC_F,          KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,
        KC_LCTL,    KC_Z,       KC_X,       KC_C,       KC_V,          KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,
                                            GAME_ESC,   KC_SPC,        TO(_QWERTY),TO(_QWERTY)
    ),
    [_GAME_ESC] = LAYOUT_split_3x5_2(
        KC_1,       KC_2,       KC_3,       KC_4,       KC_5,          KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        KC_6,       KC_7,       KC_8,       KC_9,       KC_0,          KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,         KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
                                            KC_NO,      KC_NO,         KC_NO,      KC_NO
    ),
    // Entered with TO(): every action returns to _QWERTY.
    [_LEADER] = LAYOUT_split_3x5_2(
        LEAD_EXIT,  KC_NO,      KC_NO,      KC_NO,      LEAD_TABS,     KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        LEAD_RAYCAST,LEAD_SAVE, LEAD_BUILD, KC_NO,      KC_NO,         KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        KC_NO,      LEAD_BUILD, KC_NO,      LEAD_VOICE, LEAD_BUILD,    LEAD_NUM,   KC_NO,      KC_NO,      KC_NO,      KC_NO,
                                            KC_NO,      KC_NO,         KC_NO,      KC_NO
    ),
    // One-shot: any key returns to _QWERTY (see process_record_user).
    [_TABS] = LAYOUT_split_3x5_2(
        LEAD_EXIT,  G(KC_W),    KC_NO,      KC_NO,      G(KC_T),       KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
        G(KC_7),    G(KC_5),    G(KC_3),    G(KC_1),    G(KC_9),       G(KC_8),    G(KC_0),    G(KC_2),    G(KC_4),    G(KC_6),
        KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,         KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,
                                            KC_NO,      KC_NO,         KC_NO,      KC_NO
    ),
};

const uint16_t PROGMEM esc_combo[]       = {KC_Q, KC_W, COMBO_END};
const uint16_t PROGMEM sym_esc_combo[]   = {KC_D, KC_F, COMBO_END};
const uint16_t PROGMEM sym_tab_combo[]   = {KC_J, KC_K, COMBO_END};
const uint16_t PROGMEM sym_quot_combo[]  = {KC_J, KC_L, COMBO_END};
const uint16_t PROGMEM lang_combo[]      = {KC_D, KC_K, COMBO_END};
const uint16_t PROGMEM win_combo[]       = {KC_H, KC_J, COMBO_END};
const uint16_t PROGMEM arr_combo[]       = {KC_U, KC_O, COMBO_END};
const uint16_t PROGMEM adjust_combo[]    = {KC_Z, KC_P, COMBO_END};
const uint16_t PROGMEM game_combo[]      = {KC_Q, KC_SLSH, COMBO_END};
const uint16_t PROGMEM rm_toggle_combo[] = {KC_Y, KC_P, COMBO_END};
const uint16_t PROGMEM leader_combo[]    = {KC_X, KC_C, COMBO_END};

// Digits: hold NAV and press the key that has the digit on _NUM.
const uint16_t PROGMEM num_1_combo[] = {NAV, KC_F, COMBO_END};
const uint16_t PROGMEM num_2_combo[] = {NAV, KC_K, COMBO_END};
const uint16_t PROGMEM num_3_combo[] = {NAV, KC_D, COMBO_END};
const uint16_t PROGMEM num_4_combo[] = {NAV, KC_L, COMBO_END};
const uint16_t PROGMEM num_5_combo[] = {NAV, KC_S, COMBO_END};
const uint16_t PROGMEM num_6_combo[] = {NAV, KC_SCLN, COMBO_END};
const uint16_t PROGMEM num_7_combo[] = {NAV, KC_A, COMBO_END};
const uint16_t PROGMEM num_8_combo[] = {NAV, KC_H, COMBO_END};
const uint16_t PROGMEM num_9_combo[] = {NAV, KC_G, COMBO_END};
const uint16_t PROGMEM num_0_combo[] = {NAV, KC_J, COMBO_END};

combo_t key_combos[] = {
    COMBO(esc_combo, KC_ESC),
    COMBO(sym_esc_combo, LT(_SYM, KC_ESC)),
    COMBO(sym_tab_combo, LT(_SYM, KC_TAB)),
    COMBO(sym_quot_combo, LT(_SYM, KC_QUOT)),
    COMBO(lang_combo, MY_LANG),
    COMBO(win_combo, WIN),
    COMBO(arr_combo, MY_ARR),
    COMBO(adjust_combo, TO(_ADJUST)),
    COMBO(game_combo, TO(_GAME)),
    COMBO(rm_toggle_combo, RM_TOGG),
    COMBO(leader_combo, LEADER),

    COMBO(num_1_combo, KC_1),
    COMBO(num_2_combo, KC_2),
    COMBO(num_3_combo, KC_3),
    COMBO(num_4_combo, KC_4),
    COMBO(num_5_combo, KC_5),
    COMBO(num_6_combo, KC_6),
    COMBO(num_7_combo, KC_7),
    COMBO(num_8_combo, KC_8),
    COMBO(num_9_combo, KC_9),
    COMBO(num_0_combo, KC_0),
};

// Shift+Backspace deletes a word; works after the one-shot Shift too.
const key_override_t word_delete_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, A(KC_BSPC));
const key_override_t *key_overrides[] = {&word_delete_override};
// clang-format on

static bool lead_num_enabled = false;

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return !layer_state_is(_GAME);
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == NAV;
}

// Layers that stay on after their key is released show the keys that leave
// them in red. Leader and its tab layer also tint the board and darken
// keys that do nothing, so it is clear the next key is a command.
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);
    if (layer != _LEADER && layer != _TABS && layer != _ADJUST && layer != _GAME) {
        return false;
    }

    uint8_t brightness = rgb_matrix_get_val();
    if (layer == _LEADER || layer == _TABS) {
        // Same brightness as the normal lighting.
        HSV hsv   = layer == _LEADER ? (HSV){HSV_ORANGE} : (HSV){HSV_PURPLE};
        hsv.v     = brightness;
        RGB color = hsv_to_rgb(hsv);
        for (uint8_t i = led_min; i < led_max; i++) {
            rgb_matrix_set_color(i, color.r, color.g, color.b);
        }
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED || led < led_min || led >= led_max) {
                continue;
            }

            uint16_t keycode = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
            if (keycode == TO(_QWERTY) || keycode == LEAD_EXIT) {
                rgb_matrix_set_color(led, brightness, 0, 0);
            } else if (keycode == KC_NO && (layer == _LEADER || layer == _TABS)) {
                rgb_matrix_set_color(led, RGB_OFF);
            }
        }
    }
    return false;
}

static void switch_language(void) {
    // Ctrl+Space switches the macOS input source; it needs slow timing.
    register_code(KC_LCTL);
    wait_ms(10);
    tap_code_delay(KC_SPC, 10);
    wait_ms(10);
    unregister_code(KC_LCTL);
}

#ifdef CONSOLE_ENABLE
// One line per key event for tools/keylog: time, matrix position, layer,
// press/release, tap count, resolved keycode and whether a combo produced it.
static void log_key(uint16_t keycode, keyrecord_t *record) {
    uprintf("kl %lu %u %u %u %c %u %04X %c\n", (unsigned long)timer_read32(), record->event.key.row, record->event.key.col, get_highest_layer(layer_state), record->event.pressed ? 'p' : 'r', record->tap.count, keycode, record->event.type == COMBO_EVENT ? 'c' : 'k');
}
#endif

// Taps a shortcut and leaves the leader layer.
static bool lead_tap(uint16_t shortcut, keyrecord_t *record) {
    if (record->event.pressed) {
        tap_code16(shortcut);
        layer_move(_QWERTY);
    }
    return false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef CONSOLE_ENABLE
    log_key(keycode, record);
#endif

    switch (keycode) {
        case NAV:
            if (record->tap.count && record->event.pressed) {
                switch_language();
                return false;
            }
            return true;
        case LEAD_RAYCAST:
            return lead_tap(G(KC_SPC), record);
        case LEAD_VOICE:
            return lead_tap(A(KC_SPC), record);
        case LEAD_SAVE:
            return lead_tap(C(KC_S), record);
        case LEAD_BUILD:
            return lead_tap(C(KC_B), record);
        case LEAD_EXIT:
            if (record->event.pressed) {
                lead_num_enabled = false;
                layer_move(_QWERTY);
            }
            return false;
        case LEAD_TABS:
            if (record->event.pressed) {
                layer_move(_TABS);
            }
            return false;
        case LEAD_NUM:
            if (record->event.pressed) {
                lead_num_enabled = true;
                layer_move(_NUM);
            }
            return false;
        case MY_ARR:
            if (record->event.pressed) {
                SEND_STRING("=>");
            }
            return false;
        case MY_LANG:
            if (record->event.pressed) {
                switch_language();
            }
            return false;
    }

    // _TABS and the one-shot number from the leader handle a single key, then return to _QWERTY.
    if (record->event.pressed && (layer_state_is(_TABS) || lead_num_enabled)) {
        tap_code16(keycode);
        lead_num_enabled = false;
        layer_move(_QWERTY);
        return false;
    }

    return true;
}
