#include QMK_KEYBOARD_H
#include "layers.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_HOME,
        KC_GRV,   KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_UP,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_DOWN,
        TT(_RAISE), KC_LALT, KC_LGUI, KC_LCTL,  KC_SPC,

        KC_ESC,   KC_0,     KC_9,     KC_8,     KC_7,     KC_6,
        KC_LBRC,  KC_P,     KC_O,     KC_I,     KC_U,     KC_Y,     KC_END,
        KC_QUOT,  KC_SCLN,  KC_L,     KC_K,     KC_J,     KC_H,     KC_LEFT,
        KC_BSLS,  KC_SLSH,  KC_DOT,   KC_COMM,  KC_M,     KC_N,     KC_RGHT,
        KC_END,   KC_DEL,   MO(_LOWER), KC_BSPC, KC_ENT
    ),
    [_LOWER] = LAYOUT(
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  KC_GRV,   KC_LBRC,  KC_LCBR,  KC_LPRN,  _______,  KC_PGUP,
        _______,  KC_UNDO,  KC_CUT,   KC_COPY,  KC_PSTE,  _______,  KC_PGDN,
        _______,  _______,  _______,  _______,  _______,

        KC_F11,   KC_F10,   KC_F9,    KC_F8,    KC_F7,    KC_F6,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  KC_EQL,   KC_MINS,  KC_RBRC,  KC_RCBR,  KC_RPRN,  KC_HOME,
        _______,  _______,  _______,  _______,  _______,  _______,  KC_END,
        _______,  _______,  _______,  _______,  _______
    ),
    [_RAISE] = LAYOUT(
        _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  KC_UP,    _______,  _______,  _______,
        _______,  _______,  KC_LEFT,  KC_DOWN,  KC_RGHT,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  TT(_BASE), _______, _______,  _______,

        _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  KC_9,     KC_8,     KC_7,     _______,  _______,
        _______,  _______,  KC_6,     KC_5,     KC_4,     _______,  _______,
        _______,  _______,  KC_3,     KC_2,     KC_1,     _______,  _______,
        KC_0,     _______,  _______,  _______,  _______
    ),
    [_ADJUST] = LAYOUT(
        QK_BOOT,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,

        QK_BOOT,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  KC_VOLU,  KC_VOLD,  KC_MUTE,  _______,  _______,
        _______,  _______,  KC_MNXT,  KC_MPLY,  KC_MPRV,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______
    ),
};

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}
