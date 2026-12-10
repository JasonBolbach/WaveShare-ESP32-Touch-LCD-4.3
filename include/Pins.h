#pragma once
// All pin assignments for the Waveshare ESP32-S3-Touch-LCD-4.3.
#include <stdint.h>

// ---- RGB LCD (800x480) : data pins D0..D15 = B3..B7, G2..G7, R3..R7 ----
static constexpr int PIN_LCD_B3 = 14;
static constexpr int PIN_LCD_B4 = 38;
static constexpr int PIN_LCD_B5 = 18;
static constexpr int PIN_LCD_B6 = 17;
static constexpr int PIN_LCD_B7 = 10;
static constexpr int PIN_LCD_G2 = 39;
static constexpr int PIN_LCD_G3 = 0;
static constexpr int PIN_LCD_G4 = 45;
static constexpr int PIN_LCD_G5 = 48;
static constexpr int PIN_LCD_G6 = 47;
static constexpr int PIN_LCD_G7 = 21;
static constexpr int PIN_LCD_R3 = 1;
static constexpr int PIN_LCD_R4 = 2;
static constexpr int PIN_LCD_R5 = 42;
static constexpr int PIN_LCD_R6 = 41;
static constexpr int PIN_LCD_R7 = 40;
static constexpr int PIN_LCD_DE    = 5;
static constexpr int PIN_LCD_VSYNC = 3;
static constexpr int PIN_LCD_HSYNC = 46;
static constexpr int PIN_LCD_PCLK  = 7;

// ---- I2C (GT911 touch, CH422G expander, header) ----
static constexpr int PIN_I2C_SDA = 8;
static constexpr int PIN_I2C_SCL = 9;
static constexpr int PIN_TP_INT  = 4;
static constexpr int I2C_PORT    = 0;      // shared with LovyanGFX GT911 touch

// ---- I2C device addresses ----
static constexpr uint8_t I2C_ADDR_GT911      = 0x5D;  // 0x14 if INT was high during reset
static constexpr uint8_t I2C_ADDR_CH422G_SYS = 0x24;  // system/mode register
static constexpr uint8_t I2C_ADDR_CH422G_OC  = 0x38;  // OC output register (EXIO pins)

// ---- microSD (SPI; CS is on the CH422G expander) ----
static constexpr int PIN_SD_MOSI = 11;
static constexpr int PIN_SD_SCK  = 12;
static constexpr int PIN_SD_MISO = 13;

// ---- RS485 (UART1) ----
static constexpr int PIN_RS485_TX = 15;
static constexpr int PIN_RS485_RX = 16;

// ---- CAN (TWAI; shares GPIO19/20 with native USB) ----
static constexpr int PIN_CAN_TX = 20;
static constexpr int PIN_CAN_RX = 19;

// ---- CH422G expander outputs (EXIO bit numbers) ----
enum ExioPin : uint8_t {
  EXIO_TP_RST  = 1,
  EXIO_LCD_BL  = 2,
  EXIO_LCD_RST = 3,
  EXIO_SD_CS   = 4,
  EXIO_USB_SEL = 5,   // low = USB, high = CAN
};
