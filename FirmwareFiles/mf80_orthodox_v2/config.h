#pragma once

// https://docs.qmk.fm/drivers/spi
// SPI Pins for PMW3360 - STM32F072

// https://www.st.com/resource/en/datasheet/stm32f072cb.pdf
// 38 page

//  PB6 - GPIO (CS)
//  PB4 - SPI1_MISO
//  PB5 - SPI1_MOSI
//  PB3 - SPI1_SCK

#define SPI_SCK_PAL_MODE 0
#define SPI_MISO_PAL_MODE 0
#define SPI_MOSI_PAL_MODE 0

#define PMW33XX_CS_PIN B6 // SPI CS pin.
#define SPI_SCK_PIN B3
#define SPI_MISO_PIN B4
#define SPI_MOSI_PIN B5

#define POINTING_DEVICE_INVERT_Y

#define DYNAMIC_KEYMAP_LAYER_COUNT 6

/* Optional. */
#define PMW33XX_CPI 900             // The CPI range is 100-12000, in increments of 100. Defaults to 1600 CPI.
#define PMW33XX_CLOCK_SPEED 2000000 // Sets the clock speed that the sensor runs at. Defaults to 2000000
#define MOUSE_EXTENDED_REPORT       // Use -32767 to 32767, instead of just -127 to 127.
#define WHEEL_EXTENDED_REPORT       // Use -32767 to 32767, instead of just -127 to 127.


// #define PMW33XX_SPI_DIVISOR
// #define POINTING_DEVICE_TASK_THROTTLE_MS 10

// https://docs.qmk.fm/features/pointing_device

// Indicator LEDs (keyboard.json)

// ADD0 - A4 (Num Lock)
// ADD1 - B7 (Scroll Lock)
// ADD2 - B9 (Caps Lock)
