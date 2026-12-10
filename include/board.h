#pragma once
// Board support for Waveshare ESP32-S3-Touch-LCD-4.3
// Peripherals: CH422G IO expander, microSD (SPI), RS485 (UART1), CAN (TWAI), I2C header.
#include <Arduino.h>
#include "Pins.h"

// ---- Feature switches (override in platformio.ini build_flags) ----
// CAN shares GPIO19/20 with native USB. Enabling it disables USB-CDC serial
// (use the UART0 header / flash via the USB-UART bridge instead).
#ifndef ENABLE_CAN
#define ENABLE_CAN 0
#endif


// Call first (before gfx.init()): starts I2C, resets touch, enables backlight.
void board_init();
void exio_set(uint8_t bit, bool value);

// Scan the I2C header/bus; fills addrs, returns count.
int  board_i2c_scan(uint8_t *addrs, int max);

// microSD
bool sd_begin();
bool sd_mounted();
uint64_t sd_size_mb();

// RS485
void rs485_begin(uint32_t baud = 115200);

// CAN (no-op returning false unless ENABLE_CAN=1)
bool can_begin(uint32_t bitrate = 500000);
