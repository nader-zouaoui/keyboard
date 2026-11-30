#include <stdio.h>
#include "sim.h"

#define WIDTH 32
#define HEIGHT 128

static uint8_t  buffer[HEIGHT / 8 * WIDTH];
static uint16_t now;
static uint8_t  mods, wpm;
static bool     caps;

layer_state_t layer_state, default_layer_state = 1;

bool oled_task_user(void);

uint8_t get_highest_layer(layer_state_t state) {
    for (int8_t i = 31; i >= 0; i--) {
        if (state & (1UL << i)) return i;
    }
    return 0;
}
uint8_t  get_mods(void) { return mods; }
uint8_t  get_oneshot_mods(void) { return 0; }
led_t    host_keyboard_led_state(void) { return (led_t){.caps_lock = caps}; }
uint8_t  get_current_wpm(void) { return wpm; }
uint16_t timer_read(void) { return now; }
uint16_t timer_elapsed(uint16_t last) { return now - last; }

const char *get_u8_str(uint8_t value, char pad) {
    static char out[4];
    snprintf(out, sizeof(out), "%3u", value);
    for (int i = 0; i < 2 && out[i] == ' '; i++) out[i] = pad;
    return out;
}

void oled_write_raw_byte(const char data, uint16_t index) {
    if (index < sizeof(buffer)) buffer[index] = data;
}

static void typing_session(void) {
    static const uint8_t curve[] = {0, 12, 30, 45, 52, 60, 58, 66, 71, 75, 80, 78, 85, 90, 88, 92,
                                    95, 89, 84, 86, 91, 97, 102, 99, 94, 90, 87, 87};
    for (unsigned i = 0; i < sizeof(curve); i++) {
        wpm = curve[i];
        now += 1000;
        oled_task_user();
        now += 300;
        oled_task_user();
    }
}

static void frame(const char *name, uint8_t layer, uint8_t m, bool c, uint8_t w) {
    layer_state = layer ? (1UL << layer) : 0;
    mods = m, caps = c, wpm = w;
    oled_task_user();
    printf("%s\n", name);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) putchar(buffer[x + (y / 8) * WIDTH] & (1 << (y % 8)) ? '#' : '.');
        putchar('\n');
    }
}

int main(void) {
    frame("idle", 0, 0, false, 0);
    typing_session();
    frame("lower-shift-cmd", 1, 0x02 | 0x08, false, 87);
    frame("raise-caps-ctrl", 2, 0x01, true, 87);
    frame("adjust-all-mods", 3, 0x0f, false, 87);
    return 0;
}
