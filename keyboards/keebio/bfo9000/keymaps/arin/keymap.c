// Copyright 2026 Arin George (@ageorge)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "transactions.h"

uint16_t last_pressed = 0;

enum custom_layers
{
    _QWERTY     = 0,
    _COLEMAK    = 1,
    _DVORAK     = 2,
    _PROG_LH    = 3,
    _PROG_RH    = 4,
    _GAME       = 5,
};

// Handler executed on the slave when the master sends data
void slave_keycode_rpc_handler(uint8_t initiator2target_buffer_size, const void* initiator2target_buffer, uint8_t target2initiator_buffer_size, void* target2initiator_buffer)
{
    if (is_keyboard_master())
    {
        return;
    }
    if (initiator2target_buffer == NULL)
    {
        return;
    }
    if (initiator2target_buffer_size != sizeof(uint16_t))
    {
        return;
    }
    uint16_t* keycode_buffer = (uint16_t*)initiator2target_buffer;
    last_pressed = *keycode_buffer;
}

void keyboard_post_init_user(void)
{
    debug_enable = true;
    debug_matrix = true;
    if (is_keyboard_master())
    {
        return;
    }

    transaction_register_rpc(RPC_ID_LAST_KEY, slave_keycode_rpc_handler);
}

bool process_record_user(uint16_t keycode, keyrecord_t* record)
{
    if (record->event.pressed)
    {
        last_pressed = keycode;

        if (is_keyboard_master())
        {
            transaction_rpc_send(RPC_ID_LAST_KEY, sizeof(keycode), &keycode);
        }
    }
    return true;
}

bool oled_task_user(void)
{
    static char szBuff[32];
    static uint8_t current_layer = 0;
    static uint8_t mod_mask = 0;
    static bool is_master = false;
    static led_t led_state;

    is_master = is_keyboard_master();
    current_layer = get_highest_layer(layer_state);
    mod_mask = get_mods();
    led_state = host_keyboard_led_state();

    sprintf(szBuff, "Layer:    %d %d %d %d %d %d\n\n",
        IS_LAYER_ON(_QWERTY) ? 1 : 0,
        IS_LAYER_ON(_COLEMAK) ? 1 : 0,
        IS_LAYER_ON(_DVORAK) ? 1 : 0,
        IS_LAYER_ON(_PROG_LH) ? 1 : 0,
        IS_LAYER_ON(_PROG_RH) ? 1 : 0,
        IS_LAYER_ON(_GAME) ? 1 : 0);
    oled_write_P(PSTR(szBuff), false);
    sprintf(szBuff, "Key:      %d\n\n", (int)last_pressed);
    oled_write_P(PSTR(szBuff), false);
    sprintf(szBuff, "Shift:    %d\n\n",(mod_mask & MOD_MASK_SHIFT) ? 1 : 0);
    oled_write_P(PSTR(szBuff), false);
    sprintf(szBuff, "Control:  %d\n\n",(mod_mask & MOD_MASK_CTRL) ? 1 : 0);
    oled_write_P(PSTR(szBuff), false);
    sprintf(szBuff, "Alt:      %d\n\n",(mod_mask & MOD_MASK_ALT) ? 1 : 0);
    oled_write_P(PSTR(szBuff), false);
    sprintf(szBuff, "GUI:      %d\n\n",(mod_mask & MOD_MASK_GUI) ? 1 : 0);
    oled_write_P(PSTR(szBuff), false);
    sprintf(szBuff, "Caps:     %d\n\n", led_state.caps_lock ? 1 : 0);
    oled_write_P(PSTR(szBuff), false);
    sprintf(szBuff, "MSTR/LYR: (%d)(%d)", is_master ? 1 : 0, (int)current_layer);
    oled_write_P(PSTR(szBuff), false);

    return false;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] =
{
    [_QWERTY] = LAYOUT(
        KC_NO,          KC_SLSH,    KC_ESC,      KC_F1,      KC_F2,      KC_F3,      KC_F4,      KC_F5,         KC_F6,              KC_F7,      KC_F8,          KC_F9,      KC_F10,      KC_F11,    KC_F12,      KC_DEL,      KC_F24,      KC_NO,
        TO(_COLEMAK),   KC_DQUO,    KC_GRV,      KC_1,       KC_2,       KC_3,       KC_4,       KC_5,          KC_6,               KC_7,       KC_8,           KC_9,       KC_0,        KC_MINS,   KC_EQL,      KC_BSPC,     KC_HOME,     KC_END,
        TO(_DVORAK),    KC_LCBR,    KC_RCBR,     KC_TAB,     KC_Q,       KC_W,       KC_E,       KC_R,          KC_T,               KC_Y,       KC_U,           KC_I,       KC_O,        KC_P,      KC_LBRC,     KC_RBRC,     KC_BSLS,     KC_PGUP,
        KC_NO,          KC_LPRN,    KC_RPRN,     KC_CAPS,    KC_A,       KC_S,       KC_D,       KC_F,          KC_G,               KC_H,       KC_J,           KC_K,       KC_L,        KC_SCLN,   KC_QUOT,     KC_ENT,      KC_NO,       KC_PGDN,
        KC_NO,          KC_LBRC,    KC_RBRC,     KC_LSFT,    KC_Z,       KC_X,       KC_C,       KC_V,          KC_B,               KC_N,       KC_M,           KC_COMM,    KC_DOT,      KC_SLSH,   KC_RSFT,     KC_NO,       KC_UP,       KC_NO,
        TO(_GAME),      KC_LT,      KC_GT,       KC_LCTL,    KC_LALT,    KC_LGUI,    KC_APP,     MO(_PROG_LH),  KC_SPC,             KC_SPC,     MO(_PROG_RH),   KC_APP,     KC_RGUI,     KC_RALT,   KC_RCTL,     KC_LEFT,     KC_DOWN,     KC_RGHT
    ),
    [_COLEMAK] = LAYOUT(
        TO(_QWERTY),    KC_SLSH,    KC_ESC,      KC_F1,      KC_F2,      KC_F3,      KC_F4,      KC_F5,         KC_F6,              KC_F7,      KC_F8,          KC_F9,      KC_F10,      KC_F11,    KC_F12,      KC_DEL,      KC_F24,      KC_NO,
        KC_NO,          KC_DQUO,    KC_GRV,      KC_1,       KC_2,       KC_3,       KC_4,       KC_5,          KC_6,               KC_7,       KC_8,           KC_9,       KC_0,        KC_MINS,   KC_EQL,      KC_BSPC,     KC_HOME,     KC_END,
        TO(_DVORAK),    KC_LCBR,    KC_RCBR,     KC_TAB,     KC_Q,       KC_W,       KC_F,       KC_P,          KC_G,               KC_J,       KC_L,           KC_U,       KC_Y,        KC_SCLN,   KC_LBRC,     KC_RBRC,     KC_BSLS,     KC_PGUP,
        KC_NO,          KC_LPRN,    KC_RPRN,     KC_CAPS,    KC_A,       KC_R,       KC_S,       KC_T,          KC_D,               KC_H,       KC_N,           KC_E,       KC_I,        KC_O,      KC_QUOT,     KC_ENT,      KC_NO,       KC_PGDN,
        KC_NO,          KC_LBRC,    KC_RBRC,     KC_LSFT,    KC_Z,       KC_X,       KC_C,       KC_V,          KC_B,               KC_K,       KC_M,           KC_COMM,    KC_DOT,      KC_SLSH,   KC_RSFT,     KC_NO,       KC_UP,       KC_NO,
        TO(_GAME),      KC_LT,      KC_GT,       KC_LCTL,    KC_LALT,    KC_LGUI,    KC_APP,     MO(_PROG_LH),  KC_SPC,             KC_SPC,     MO(_PROG_RH),   KC_APP,     KC_RGUI,     KC_RALT,   KC_RCTL,     KC_LEFT,     KC_DOWN,     KC_RGHT
    ),
    [_DVORAK] = LAYOUT(
        TO(_QWERTY),    KC_SLSH,    KC_ESC,      KC_F1,      KC_F2,      KC_F3,      KC_F4,      KC_F5,         KC_F6,              KC_F7,      KC_F8,          KC_F9,      KC_F10,      KC_F11,    KC_F12,      KC_DEL,      KC_F24,      KC_NO,
        TO(_COLEMAK),   KC_DQUO,    KC_GRV,      KC_1,       KC_2,       KC_3,       KC_4,       KC_5,          KC_6,               KC_7,       KC_8,           KC_9,       KC_0,        KC_LBRC,   KC_RBRC,     KC_BSPC,     KC_HOME,     KC_END,
        KC_NO,          KC_LCBR,    KC_RCBR,     KC_TAB,     KC_QUOT,    KC_COMM,    KC_DOT,     KC_P,          KC_Y,               KC_F,       KC_G,           KC_C,       KC_R,        KC_L,      KC_SLSH,     KC_EQL,      KC_BSLS,     KC_PGUP,
        KC_NO,          KC_LPRN,    KC_RPRN,     KC_CAPS,    KC_A,       KC_O,       KC_E,       KC_U,          KC_I,               KC_D,       KC_H,           KC_T,       KC_N,        KC_S,      KC_MINS,     KC_ENT,      KC_NO,       KC_PGDN,
        KC_NO,          KC_LBRC,    KC_RBRC,     KC_LSFT,    KC_SCLN,    KC_Q,       KC_J,       KC_K,          KC_X,               KC_B,       KC_M,           KC_W,       KC_V,        KC_Z,      KC_RSFT,     KC_NO,       KC_UP,       KC_NO,
        TO(_GAME),      KC_LT,      KC_GT,       KC_LCTL,    KC_LALT,    KC_LGUI,    KC_APP,     MO(_PROG_LH),  KC_SPC,             KC_SPC,     MO(_PROG_RH),   KC_APP,     KC_RGUI,     KC_RALT,   KC_RCTL,     KC_LEFT,     KC_DOWN,     KC_RGHT
    ),
    [_PROG_LH] = LAYOUT(
        KC_NO,          KC_NO,      KC_NO,       KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,         KC_NO,              KC_NO,      KC_NO,          KC_NO,      KC_NO,       KC_NO,     KC_NO,       KC_NO,       KC_NO,       KC_NO,
        KC_F1,          KC_F2,      KC_F3,       KC_F4,      KC_NO,      KC_PERC,    KC_CIRC,    KC_LCBR,       KC_RCBR,            KC_SCLN,    KC_COLN,        KC_NO,      KC_NO,       KC_NO,     KC_NO,       KC_NO,       KC_NO,       KC_PSCR,
        KC_F5,          KC_F6,      KC_F7,       KC_F8,      KC_NO,      KC_ASTR,    KC_TILD,    KC_LPRN,       KC_RPRN,            KC_QUES,    KC_BSLS,        KC_EQL,     KC_NO,       KC_NO,     KC_7,        KC_8,        KC_9,        KC_PSLS,
        KC_F9,          KC_F10,     KC_F11,      KC_F12,     KC_NO,      KC_SLSH,    KC_EXLM,    KC_LBRC,       KC_RBRC,            KC_AT,      KC_UNDS,        KC_DQUO,    KC_NO,       KC_NO,     KC_4,        KC_5,        KC_6,        KC_PAST,
        KC_F13,         KC_F14,     KC_F15,      KC_F16,     KC_NO,      KC_PLUS,    KC_PIPE,    KC_LT,         KC_GT,              KC_HASH,    KC_DLR,         KC_QUOT,    KC_NO,       KC_NO,     KC_1,        KC_2,        KC_3,        KC_PMNS,
        KC_F17,         KC_F18,     KC_F19,      KC_F20,     KC_NO,      KC_MINS,    KC_AMPR,    KC_TRNS,       KC_DOT,             KC_COMM,    KC_TRNS,        KC_GRV,     KC_NO,       KC_NO,     KC_0,        KC_DOT,      KC_PEQL,     KC_PPLS
    ),
    [_PROG_RH] = LAYOUT(
        KC_NO,          KC_NO,      KC_NO,       KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_NO,         KC_NO,              KC_NO,      KC_NO,          KC_NO,      KC_NO,       KC_NO,     KC_NO,       KC_NO,       KC_NO,       KC_NO,
        KC_F1,          KC_F2,      KC_F3,       KC_F4,      KC_NO,      KC_PERC,    KC_CIRC,    KC_LCBR,       KC_RCBR,            KC_SCLN,    KC_COLN,        KC_NO,      KC_NO,       KC_NO,     KC_NO,       KC_NO,       KC_NO,       KC_PSCR,
        KC_F5,          KC_F6,      KC_F7,       KC_F8,      KC_NO,      KC_ASTR,    KC_TILD,    KC_LPRN,       KC_RPRN,            KC_QUES,    KC_BSLS,        KC_EQL,     KC_NO,       KC_NO,     KC_7,        KC_8,        KC_9,        KC_PSLS,
        KC_F9,          KC_F10,     KC_F11,      KC_F12,     KC_NO,      KC_SLSH,    KC_EXLM,    KC_LBRC,       KC_RBRC,            KC_AT,      KC_UNDS,        KC_DQUO,    KC_NO,       KC_NO,     KC_4,        KC_5,        KC_6,        KC_PAST,
        KC_F13,         KC_F14,     KC_F15,      KC_F16,     KC_NO,      KC_PLUS,    KC_PIPE,    KC_LT,         KC_GT,              KC_HASH,    KC_DLR,         KC_QUOT,    KC_NO,       KC_NO,     KC_1,        KC_2,        KC_3,        KC_PMNS,
        KC_F17,         KC_F18,     KC_F19,      KC_F20,     KC_NO,      KC_MINS,    KC_AMPR,    KC_TRNS,       KC_DOT,             KC_COMM,    KC_TRNS,        KC_GRV,     KC_NO,       KC_NO,     KC_0,        KC_DOT,      KC_PEQL,     KC_PPLS
    ),
    [_GAME] = LAYOUT(
        TO(_QWERTY),    KC_NO,      KC_ESC,     KC_NO,      KC_F6,      KC_F7,      KC_F8,       KC_F9,         KC_F10,             KC_NO,      KC_NO,          KC_NO,      KC_NO,      KC_NO,      KC_NO,       KC_NO,       KC_F24,      KC_NO,
        TO(_COLEMAK),   KC_NO,      KC_NO,      KC_NO,      KC_F1,      KC_F2,      KC_F3,       KC_F4,         KC_F5,              KC_NO,      KC_NO,          KC_NO,      KC_NO,      KC_NO,      KC_NO,       KC_NO,       KC_NO,       KC_NO,
        TO(_DVORAK),    KC_NO,      KC_NO,      KC_TAB,     KC_1,       KC_2,       KC_3,        KC_4,          KC_NO,              KC_Q,       KC_W,           KC_E,       KC_R,       KC_T,       KC_Y,        KC_U,        KC_I,        KC_O,
        KC_NO,          KC_NO,      KC_NO,      KC_NO,      KC_5,       KC_6,       KC_7,        KC_8,          KC_NO,              KC_A,       KC_S,           KC_D,       KC_F,       KC_G,       KC_H,        KC_J,        KC_K,        KC_L,
        KC_NO,          KC_NO,      KC_NO,      KC_NO,      KC_9,       KC_0,       KC_MINS,     KC_EQL,        KC_NO,              KC_Z,       KC_X,           KC_C,       KC_V,       KC_B,       KC_N,        KC_M,        KC_P,        KC_NO,
        KC_NO,          KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_LSFT,    KC_LCTL,     KC_LALT,       KC_SPC,             KC_NO,      KC_NO,          KC_NO,      KC_NO,      KC_NO,      KC_NO,       KC_NO,       KC_NO,       KC_NO
    )
};
