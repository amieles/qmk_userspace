#include QMK_KEYBOARD_H
#if __has_include("keymap.h")
#    include "keymap.h"
#endif

enum custom_keycodes {
    SQL_SELECT = SAFE_RANGE,
    SQL_COUNT,
    CTRL_ALT_DEL,
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {
            case SQL_SELECT:
                SEND_STRING("select * from ");
                break;

            case SQL_COUNT:
                SEND_STRING("select count(*) from ");
                break;

            case CTRL_ALT_DEL:
                // Send Ctrl+Alt+Del
                register_code(KC_LCTL);
                register_code(KC_LALT);
                tap_code(KC_DEL);
                unregister_code(KC_LALT);
                unregister_code(KC_LCTL);
                break;
        }
    }

    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
   [0] = LAYOUT_split_3x5_2(
      KC_Q,        KC_W,         KC_E,         KC_R,   KC_T,         KC_Y,         KC_U,         KC_I,         KC_O,    KC_P,
   //----------------------------------------------------------------         --------------------------------------------------------
      KC_A, MT(MOD_LCTL,KC_S), MT(MOD_LALT,KC_D), MT(MOD_LGUI,KC_F),   KC_G,         KC_H, MT(MOD_RGUI,KC_J), MT(MOD_RALT,KC_K), MT(MOD_RCTL,KC_L), KC_ENT,
   //----------------------------------------------------------------         --------------------------------------------------------
      KC_Z,         KC_X,         KC_C,         KC_V,   KC_B,         KC_N,         KC_M,      KC_COMM,       KC_DOT,  KC_SCLN,
   //----------------------------------------------------------------         --------------------------------------------------------
                                                     KC_LSFT, LT(2, KC_SPC),         KC_BSPC, MO(1)
),
   [1] = LAYOUT_split_3x5_2(
      KC_1,       KC_2,         KC_3,         KC_4,   KC_5,         KC_6,         KC_7,         KC_8,         KC_9,   KC_0,
   //----------------------------------------------------------------         --------------------------------------------------------
      KC_ESC,    KC_UNDS,      KC_MINS,       KC_EQL, KC_GRV,         KC_BSLS,   KC_LCBR,      KC_RCBR,      KC_PIPE, KC_QUOT,
   //--------------------------------------------------------         --------------------------------------------------------
      KC_TAB,    KC_TILD,      KC_PLUS,        KC_LT,  KC_GT,         KC_LBRC,   KC_LPRN,      KC_RPRN,      KC_RBRC, KC_SLSH,
   //--------------------------------------------------------         --------------------------------------------------------
                                               KC_LSFT,KC_SPC,         KC_BSPC, XXXXXXX
),
   [2] = LAYOUT_split_3x5_2(
     XXXXXXX,    XXXXXXX,        MS_UP,      XXXXXXX,XXXXXXX,         LALT(LCTL(KC_LEFT)),   LALT(LCTL(KC_RGHT)),      LGUI(KC_LEFT),      LGUI(KC_RGHT), XXXXXXX,
   //--------------------------------------------------------         --------------------------------------------------------
     SQL_SELECT,    MS_LEFT,      MS_DOWN,      MS_RGHT,XXXXXXX,         KC_LEFT,   KC_DOWN,        KC_UP,      KC_RGHT,  KC_ENT,
   //--------------------------------------------------------         --------------------------------------------------------
     SQL_COUNT,    MS_BTN2,      MS_WHLU,      MS_WHLD,XXXXXXX,         MS_BTN1,   MS_ACL0,      MS_ACL1,      MS_ACL2, XXXXXXX,
   //--------------------------------------------------------         --------------------------------------------------------
                                               KC_LSFT,XXXXXXX,         KC_BSPC, CTRL_ALT_DEL
)
};

#ifdef OTHER_KEYMAP_C
#    include OTHER_KEYMAP_C
#endif // OTHER_KEYMAP_C
