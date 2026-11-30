#pragma once

// I2C pins on D1/D0 (Pro Micro pins 2/3) to share with split I2C over TRRS
#define I2C1_SDA_PIN D1
#define I2C1_SCL_PIN D0

// OLED configuration for 0.91" 128x32 SSD1306 displays
#define OLED_DISPLAY_128X32
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_MODS_ENABLE
#define SPLIT_WPM_ENABLE

#define SOFT_SERIAL_PIN D0
#define USE_I2C

#define DYNAMIC_KEYMAP_LAYER_COUNT 4

