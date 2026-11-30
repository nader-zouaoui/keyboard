#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define PROGMEM
#define pgm_read_byte(p) (*(const uint8_t *)(p))
#define pgm_read_word(p) (*(const uint16_t *)(p))
#define pgm_read_dword(p) (*(const uint32_t *)(p))

typedef uint32_t layer_state_t;
typedef enum { OLED_ROTATION_0 = 0, OLED_ROTATION_90 = 1, OLED_ROTATION_180 = 2, OLED_ROTATION_270 = 3 } oled_rotation_t;
typedef struct {
    bool num_lock, caps_lock, scroll_lock;
} led_t;

extern layer_state_t layer_state, default_layer_state;

uint8_t     get_highest_layer(layer_state_t state);
uint8_t     get_mods(void);
uint8_t     get_oneshot_mods(void);
led_t       host_keyboard_led_state(void);
uint8_t     get_current_wpm(void);
const char *get_u8_str(uint8_t value, char pad);
uint16_t    timer_read(void);
uint16_t    timer_elapsed(uint16_t last);
void        oled_write_raw_byte(const char data, uint16_t index);
