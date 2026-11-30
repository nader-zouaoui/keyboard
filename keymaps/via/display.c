#include QMK_KEYBOARD_H
#include <string.h>
#include "layers.h"

#define WIDTH 32
#define HEIGHT 128
#define PAGE_HEIGHT 8

#define GLYPH_WIDTH 5
#define GLYPH_HEIGHT 7
#define GLYPH_ADVANCE 6

#define ICON_SIZE 9
#define TILE_SIZE 13

#define WPM_SAMPLES 28
#define WPM_SAMPLE_MS 1000
#define WPM_GRAPH_MAX 120
#define WPM_GRAPH_HEIGHT 6
#define WPM_REFRESH_MS 250

#define LOGO_Y 0
#define TITLE_Y 26
#define SEPARATOR_1_Y 44
#define LAYER_Y 50
#define LAYER_DOTS_Y 61
#define SEPARATOR_2_Y 69
#define TILES_Y 73
#define WPM_VALUE_Y 105
#define WPM_LABEL_Y 114

enum mod_bits {
    MOD_CTRL  = 1 << 0,
    MOD_SHIFT = 1 << 1,
    MOD_ALT   = 1 << 2,
    MOD_GUI   = 1 << 3,
};

static const uint32_t PROGMEM bonfire[] = {
    0b00000000000000111100000000000000,
    0b00000000000000111100000000000000,
    0b00000000000000011000000000000000,
    0b00000000000000011000000000000000,
    0b00000000000000011000000000000000,
    0b00000000000111111111100000000000,
    0b00000000000100011000100000000000,
    0b00000000000000011000000000000000,
    0b00000000000000011000000000000000,
    0b00000000001000011000010000000000,
    0b00000000011000011000011000000000,
    0b00000000011000111100011000000000,
    0b00000000111000111100011100000000,
    0b00000000111101100110111100000000,
    0b00000001111101100110111110000000,
    0b00000001111111100111111110000000,
    0b00000011111111100111111111000000,
    0b00000011111111100111111111000000,
    0b00000001111111100111111110000000,
    0b00000000111111100111111100000000,
    0b00000000011111100111111000000000,
    0b00000110011100111100111001100000,
    0b00001111000011000011000011110000,
    0b00000110011001100110011001100000,
};

static const uint8_t PROGMEM glyphs[][GLYPH_WIDTH] = {
    {0x3e, 0x51, 0x49, 0x45, 0x3e}, {0x00, 0x42, 0x7f, 0x40, 0x00}, {0x72, 0x49, 0x49, 0x49, 0x46},
    {0x21, 0x41, 0x49, 0x4d, 0x33}, {0x18, 0x14, 0x12, 0x7f, 0x10}, {0x27, 0x45, 0x45, 0x45, 0x39},
    {0x3c, 0x4a, 0x49, 0x49, 0x31}, {0x41, 0x21, 0x11, 0x09, 0x07}, {0x36, 0x49, 0x49, 0x49, 0x36},
    {0x46, 0x49, 0x49, 0x29, 0x1e}, {0x7c, 0x12, 0x11, 0x12, 0x7c}, {0x7f, 0x49, 0x49, 0x49, 0x36},
    {0x3e, 0x41, 0x41, 0x41, 0x22}, {0x7f, 0x41, 0x41, 0x41, 0x3e}, {0x7f, 0x49, 0x49, 0x49, 0x41},
    {0x7f, 0x09, 0x09, 0x09, 0x01}, {0x3e, 0x41, 0x41, 0x51, 0x73}, {0x7f, 0x08, 0x08, 0x08, 0x7f},
    {0x00, 0x41, 0x7f, 0x41, 0x00}, {0x20, 0x40, 0x41, 0x3f, 0x01}, {0x7f, 0x08, 0x14, 0x22, 0x41},
    {0x7f, 0x40, 0x40, 0x40, 0x40}, {0x7f, 0x02, 0x1c, 0x02, 0x7f}, {0x7f, 0x04, 0x08, 0x10, 0x7f},
    {0x3e, 0x41, 0x41, 0x41, 0x3e}, {0x7f, 0x09, 0x09, 0x09, 0x06}, {0x3e, 0x41, 0x51, 0x21, 0x5e},
    {0x7f, 0x09, 0x19, 0x29, 0x46}, {0x26, 0x49, 0x49, 0x49, 0x32}, {0x03, 0x01, 0x7f, 0x01, 0x03},
    {0x3f, 0x40, 0x40, 0x40, 0x3f}, {0x1f, 0x20, 0x40, 0x20, 0x1f}, {0x3f, 0x40, 0x38, 0x40, 0x3f},
    {0x63, 0x14, 0x08, 0x14, 0x63}, {0x03, 0x04, 0x78, 0x04, 0x03}, {0x61, 0x59, 0x49, 0x4d, 0x43},
};

static const uint16_t PROGMEM icon_ctrl[ICON_SIZE] = {
    0b000000000,
    0b000000000,
    0b000010000,
    0b000101000,
    0b001000100,
    0b010000010,
    0b100000001,
    0b000000000,
    0b000000000,
};

static const uint16_t PROGMEM icon_shift[ICON_SIZE] = {
    0b000010000,
    0b000101000,
    0b001000100,
    0b010000010,
    0b111000111,
    0b001000100,
    0b001000100,
    0b001000100,
    0b001111100,
};

static const uint16_t PROGMEM icon_alt[ICON_SIZE] = {
    0b000000000,
    0b111000111,
    0b000100000,
    0b000010000,
    0b000001000,
    0b000000100,
    0b000000111,
    0b000000000,
    0b000000000,
};

static const uint16_t PROGMEM icon_gui[ICON_SIZE] = {
    0b011000110,
    0b100101001,
    0b100101001,
    0b011111110,
    0b000101000,
    0b011111110,
    0b100101001,
    0b100101001,
    0b011000110,
};

static const char *const layer_names[LAYER_COUNT] = {
    [_BASE]   = "BASE",
    [_LOWER]  = "LOWER",
    [_RAISE]  = "RAISE",
    [_ADJUST] = "ADJ",
};

typedef struct {
    uint8_t layer;
    uint8_t mods;
    uint8_t caps;
    uint8_t wpm;
    uint8_t history[WPM_SAMPLES];
} screen_state_t;

static screen_state_t shown;
static screen_state_t current;
static bool           drawn;

static uint8_t page_buffer[WIDTH];
static uint8_t page_top;

static void set_column(int16_t x, int16_t y, uint8_t bits, bool on) {
    int16_t shift = y - page_top;
    if (x < 0 || x >= WIDTH || shift <= -PAGE_HEIGHT || shift >= PAGE_HEIGHT) {
        return;
    }
    uint8_t mask = shift >= 0 ? (uint8_t)(bits << shift) : (uint8_t)(bits >> -shift);
    if (on) {
        page_buffer[x] |= mask;
    } else {
        page_buffer[x] &= ~mask;
    }
}

static bool on_page(int16_t y, uint8_t height) {
    return y < page_top + PAGE_HEIGHT && y + height > page_top;
}

static void set_pixel(int16_t x, int16_t y, bool on) {
    set_column(x, y, 1, on);
}

static void fill_rect(int16_t x, int16_t y, uint8_t width, uint8_t height, bool on) {
    if (!on_page(y, height)) {
        return;
    }
    for (uint8_t dx = 0; dx < width; dx++) {
        for (uint8_t dy = 0; dy < height; dy += PAGE_HEIGHT) {
            uint8_t rows = height - dy < PAGE_HEIGHT ? height - dy : PAGE_HEIGHT;
            set_column(x + dx, y + dy, (uint8_t)((1 << rows) - 1), on);
        }
    }
}

static void clear_corners(int16_t x, int16_t y, uint8_t width, uint8_t height) {
    set_pixel(x, y, false);
    set_pixel(x + width - 1, y, false);
    set_pixel(x, y + height - 1, false);
    set_pixel(x + width - 1, y + height - 1, false);
}

static uint8_t text_width(const char *text) {
    return strlen(text) * GLYPH_ADVANCE - 1;
}

static void draw_text(int16_t x, int16_t y, const char *text, bool on) {
    if (!on_page(y, GLYPH_HEIGHT)) {
        return;
    }
    for (; *text; text++, x += GLYPH_ADVANCE) {
        char c = *text;
        if (c >= '0' && c <= '9') {
            c = c - '0';
        } else if (c >= 'A' && c <= 'Z') {
            c = c - 'A' + 10;
        } else {
            continue;
        }
        for (uint8_t column = 0; column < GLYPH_WIDTH; column++) {
            set_column(x + column, y, pgm_read_byte(&glyphs[(uint8_t)c][column]), on);
        }
    }
}

static void draw_label(int16_t y, const char *text, bool highlighted) {
    uint8_t width = text_width(text);
    int16_t x     = (WIDTH - width) / 2;
    if (highlighted) {
        uint8_t pad = (WIDTH - width) / 2 < 3 ? (WIDTH - width) / 2 : 3;
        fill_rect(x - pad, y - 2, width + 2 * pad, GLYPH_HEIGHT + 4, true);
        clear_corners(x - pad, y - 2, width + 2 * pad, GLYPH_HEIGHT + 4);
    }
    draw_text(x, y, text, !highlighted);
}

static void draw_icon(int16_t x, int16_t y, const uint16_t *icon, bool on) {
    for (uint8_t row = 0; row < ICON_SIZE; row++) {
        if (!on_page(y + row, 1)) {
            continue;
        }
        uint16_t bits = pgm_read_word(&icon[row]);
        for (uint8_t column = 0; column < ICON_SIZE; column++) {
            if (bits & (1 << (ICON_SIZE - 1 - column))) {
                set_pixel(x + column, y + row, on);
            }
        }
    }
}

static void draw_logo(int16_t y) {
    for (uint8_t row = 0; row < sizeof(bonfire) / sizeof(bonfire[0]); row++) {
        if (!on_page(y + row, 1)) {
            continue;
        }
        uint32_t bits = pgm_read_dword(&bonfire[row]);
        for (uint8_t column = 0; column < WIDTH; column++) {
            if (bits & (1UL << (WIDTH - 1 - column))) {
                set_pixel(column, y + row, true);
            }
        }
    }
}

static void draw_separator(int16_t y) {
    if (!on_page(y, 1)) {
        return;
    }
    for (int16_t x = 3; x < WIDTH - 3; x += 2) {
        set_pixel(x, y, true);
    }
}

static void draw_layer_dots(int16_t y, uint8_t active) {
    for (uint8_t layer = 0; layer < LAYER_COUNT; layer++) {
        int16_t x = 3 + layer * 7;
        fill_rect(x, y, 5, 5, true);
        if (layer != active) {
            fill_rect(x + 1, y + 1, 3, 3, false);
        }
    }
}

static void draw_tile(int16_t x, int16_t y, const uint16_t *icon, bool active) {
    fill_rect(x, y, TILE_SIZE, TILE_SIZE, true);
    if (!active) {
        fill_rect(x + 1, y + 1, TILE_SIZE - 2, TILE_SIZE - 2, false);
    }
    clear_corners(x, y, TILE_SIZE, TILE_SIZE);
    draw_icon(x + 2, y + 2, icon, !active);
}

static void draw_wpm_graph(const uint8_t *history) {
    int16_t left = (WIDTH - WPM_SAMPLES) / 2;
    for (uint8_t i = 0; i < WPM_SAMPLES; i++) {
        uint8_t wpm    = history[i] < WPM_GRAPH_MAX ? history[i] : WPM_GRAPH_MAX;
        uint8_t height = (uint16_t)wpm * WPM_GRAPH_HEIGHT / WPM_GRAPH_MAX;
        if (height == 0 && wpm > 0) {
            height = 1;
        }
        fill_rect(left + i, HEIGHT - height, 1, height, true);
    }
}

static void draw_screen(const screen_state_t *state) {
    draw_logo(LOGO_Y);
    if (state->caps) {
        draw_label(TITLE_Y + 4, "CAPS", true);
    } else {
        draw_label(TITLE_Y, "GIT", false);
        draw_label(TITLE_Y + GLYPH_HEIGHT + 2, "GUD", false);
    }

    draw_separator(SEPARATOR_1_Y);
    draw_label(LAYER_Y, layer_names[state->layer], state->layer != _BASE);
    draw_layer_dots(LAYER_DOTS_Y, state->layer);
    draw_separator(SEPARATOR_2_Y);

    draw_tile(2, TILES_Y, icon_ctrl, state->mods & MOD_CTRL);
    draw_tile(17, TILES_Y, icon_shift, state->mods & MOD_SHIFT);
    draw_tile(2, TILES_Y + TILE_SIZE + 2, icon_alt, state->mods & MOD_ALT);
    draw_tile(17, TILES_Y + TILE_SIZE + 2, icon_gui, state->mods & MOD_GUI);

    const char *wpm = get_u8_str(state->wpm, ' ');
    while (*wpm == ' ') {
        wpm++;
    }
    draw_label(WPM_VALUE_Y, wpm, false);
    draw_label(WPM_LABEL_Y, "WPM", false);
    draw_wpm_graph(state->history);
}

static void render(const screen_state_t *state) {
    for (page_top = 0; page_top < HEIGHT; page_top += PAGE_HEIGHT) {
        memset(page_buffer, 0, sizeof(page_buffer));
        draw_screen(state);
        for (uint8_t x = 0; x < WIDTH; x++) {
            oled_write_raw_byte(page_buffer[x], page_top / PAGE_HEIGHT * WIDTH + x);
        }
    }
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

bool oled_task_user(void) {
    static uint16_t sample_timer;
    if (timer_elapsed(sample_timer) >= WPM_SAMPLE_MS) {
        sample_timer = timer_read();
        memmove(current.history, current.history + 1, WPM_SAMPLES - 1);
        current.history[WPM_SAMPLES - 1] = get_current_wpm();
    }

    uint8_t mods  = get_mods() | get_oneshot_mods();
    current.layer = get_highest_layer(layer_state | default_layer_state);
    current.mods  = (mods | mods >> 4) & 0x0F;
    current.caps  = host_keyboard_led_state().caps_lock;
    current.wpm   = get_current_wpm();

    static uint16_t render_timer;
    bool status_changed = current.layer != shown.layer || current.mods != shown.mods || current.caps != shown.caps;
    bool wpm_changed    = memcmp(&current, &shown, sizeof(current)) != 0;
    if (!drawn || status_changed || (wpm_changed && timer_elapsed(render_timer) >= WPM_REFRESH_MS)) {
        shown        = current;
        drawn        = true;
        render_timer = timer_read();
        render(&shown);
    }
    return false;
}
