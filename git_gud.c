#include "quantum.h"
#include "i2c_master.h"
#include "split_util.h"

#define BUS_SDA_PIN D1
#define BUS_SCL_PIN D0
#define BUS_HALF_PERIOD_US 5
#define BUS_RECOVERY_INTERVAL_MS 1000

static void bus_release(pin_t pin) {
    gpio_set_pin_input_high(pin);
    wait_us(BUS_HALF_PERIOD_US);
}

static void bus_pull_low(pin_t pin) {
    gpio_set_pin_output(pin);
    gpio_write_pin_low(pin);
    wait_us(BUS_HALF_PERIOD_US);
}

static void i2c_bus_recover(void) {
    TWCR = 0;
    bus_release(BUS_SDA_PIN);
    bus_release(BUS_SCL_PIN);

    for (uint8_t pulse = 0; pulse < 9 && !gpio_read_pin(BUS_SDA_PIN); pulse++) {
        bus_pull_low(BUS_SCL_PIN);
        bus_release(BUS_SCL_PIN);
    }

    bus_pull_low(BUS_SCL_PIN);
    bus_pull_low(BUS_SDA_PIN);
    bus_release(BUS_SCL_PIN);
    bus_release(BUS_SDA_PIN);

    i2c_init();
}

void housekeeping_task_kb(void) {
    static uint16_t recovery_timer;
    if (is_keyboard_master() && !is_transport_connected() && timer_elapsed(recovery_timer) >= BUS_RECOVERY_INTERVAL_MS) {
        recovery_timer = timer_read();
        i2c_bus_recover();
    }
    housekeeping_task_user();
}
