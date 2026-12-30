// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H
#include "rgb_matrix_drivers.h"
#include "usb_device_state.h"
#include "ws2812.h"

_Static_assert(MF80_DIP_MASK >= 0 && MF80_DIP_MASK <= 255, "Invalid DIP mask");
_Static_assert(RGB_MATRIX_LED_COUNT == 38, "Check chain routing");
_Static_assert(RGB_MATRIX_MAXIMUM_BRIGHTNESS <= 64, "Check USB current budget");

static const pin_t outputs[] = {B9, B8, B7, B6, B5, B13, A8, B15, B14};
static const uint8_t indicators[] = {0, 1, 2, 3, 4, 18, 19, 20};
static uint8_t physical[RGB_MATRIX_LED_COUNT];
static bool asleep;
static bool ready;

static bool powered(void) {
    return !asleep && usb_device_state_get_configure_state() == USB_DEVICE_STATE_CONFIGURED;
}

void keyboard_pre_init_kb(void) {
    // CRS defaults to USB SOF, 48,000 oscillator cycles per frame.
    RCC->APB1ENR |= RCC_APB1ENR_CRSEN;
    (void)RCC->APB1ENR;
    CRS->CR |= CRS_CR_AUTOTRIMEN | CRS_CR_CEN;
    for (unsigned i = 0; i < ARRAY_SIZE(outputs); i++) {
        gpio_write_pin_low(outputs[i]);
        gpio_set_pin_output(outputs[i]);
    }
    keyboard_pre_init_user();
}

static uint16_t status_bits(void) {
    led_t locks = host_keyboard_led_state();
    layer_state_t layers = layer_state | default_layer_state;
    uint8_t layer = get_highest_layer(layers);
    return (layer < 5 ? 1u << layer : 0) | (locks.caps_lock << 5) |
           (locks.num_lock << 6) | (locks.scroll_lock << 7) |
           (layer_state_cmp(layers, 1) << 8);
}

static void update_dips(void) {
    uint16_t bits = powered() ? status_bits() : 0;
    for (unsigned i = 0; i < ARRAY_SIZE(outputs); i++) {
        gpio_write_pin(outputs[i], (bits >> i) & 1);
    }
}

void housekeeping_task_kb(void) {
    update_dips();
}

static void init_chain(void) {
    // Skip only bypassed top LEDs. Keep the full QMK coordinate space.
    uint8_t next = 0, slot = 0;
    for (unsigned i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        bool top = slot < ARRAY_SIZE(indicators) && indicators[slot] == i;
        bool bypass = top && (MF80_DIP_MASK & (1u << slot));
        physical[i] = bypass ? UINT8_MAX : next++;
        if (top) {
            slot++;
        }
    }
    ws2812_init();
    ready = true;
}

static uint8_t limit(uint8_t channel) {
    return MIN(channel, RGB_MATRIX_MAXIMUM_BRIGHTNESS);
}

static void set_pixel(int i, uint8_t r, uint8_t g, uint8_t b) {
    if ((unsigned)i < RGB_MATRIX_LED_COUNT && physical[i] != UINT8_MAX) {
        ws2812_set_color(physical[i], limit(r), limit(g), limit(b));
    }
}

static void fill_pixels(uint8_t r, uint8_t g, uint8_t b) {
    for (unsigned i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        set_pixel(i, r, g, b);
    }
}

static void flush_chain(void) {
    if (!powered() || !rgb_matrix_is_enabled() || rgb_matrix_get_suspend_state()) {
        ws2812_set_color_all(0, 0, 0);
    } else {
        uint16_t bits = status_bits();
        for (unsigned i = 0; i < ARRAY_SIZE(indicators); i++) {
            uint8_t value = (bits & (1u << i)) ? rgb_matrix_get_val() : 0;
            set_pixel(indicators[i], value, value, value);
        }
    }
    ws2812_flush();
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init = init_chain,
    .set_color = set_pixel,
    .set_color_all = fill_pixels,
    .flush = flush_chain,
};

void suspend_power_down_kb(void) {
    asleep = true;
    update_dips();
    if (ready) {
        flush_chain();
    }
    suspend_power_down_user();
}

void suspend_wakeup_init_kb(void) {
    asleep = false;
    update_dips();
    suspend_wakeup_init_user();
}
