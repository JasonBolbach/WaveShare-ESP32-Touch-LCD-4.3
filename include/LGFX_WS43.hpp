#pragma once
// LovyanGFX config for Waveshare ESP32-S3-Touch-LCD-4.3 (800x480 RGB panel + GT911 touch)
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>
#include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include "Pins.h"


class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_RGB     _panel;
  lgfx::Bus_RGB       _bus;
  lgfx::Touch_GT911   _touch;

public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.panel = &_panel;
      // Data pins D0..D15 = B3..B7, G2..G7, R3..R7
      cfg.pin_d0  = PIN_LCD_B3;
      cfg.pin_d1  = PIN_LCD_B4;
      cfg.pin_d2  = PIN_LCD_B5;
      cfg.pin_d3  = PIN_LCD_B6;
      cfg.pin_d4  = PIN_LCD_B7;
      cfg.pin_d5  = PIN_LCD_G2;
      cfg.pin_d6  = PIN_LCD_G3;
      cfg.pin_d7  = PIN_LCD_G4;
      cfg.pin_d8  = PIN_LCD_G5;
      cfg.pin_d9  = PIN_LCD_G6;
      cfg.pin_d10 = PIN_LCD_G7;
      cfg.pin_d11 = PIN_LCD_R3;
      cfg.pin_d12 = PIN_LCD_R4;
      cfg.pin_d13 = PIN_LCD_R5;
      cfg.pin_d14 = PIN_LCD_R6;
      cfg.pin_d15 = PIN_LCD_R7;
      cfg.pin_henable = PIN_LCD_DE;
      cfg.pin_vsync   = PIN_LCD_VSYNC;
      cfg.pin_hsync   = PIN_LCD_HSYNC;
      cfg.pin_pclk    = PIN_LCD_PCLK;
      cfg.freq_write  = 16000000;  // drop to 12-14MHz if you see flicker/shimmer
      cfg.hsync_polarity    = 0;
      cfg.hsync_front_porch = 8;
      cfg.hsync_pulse_width = 4;
      cfg.hsync_back_porch  = 8;
      cfg.vsync_polarity    = 0;
      cfg.vsync_front_porch = 8;
      cfg.vsync_pulse_width = 4;
      cfg.vsync_back_porch  = 8;
      cfg.pclk_active_neg   = 1;
      cfg.de_idle_high      = 0;
      cfg.pclk_idle_high    = 0;
      _bus.config(cfg);
    }
    {
      auto cfg = _panel.config();
      cfg.memory_width  = 800;
      cfg.memory_height = 480;
      cfg.panel_width   = 800;
      cfg.panel_height  = 480;
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      _panel.config(cfg);
    }
    _panel.setBus(&_bus);
    {
      auto cfg = _touch.config();
      cfg.x_min = 0;
      cfg.x_max = 799;
      cfg.y_min = 0;
      cfg.y_max = 479;
      cfg.pin_int = PIN_TP_INT;
      cfg.pin_rst = -1;            // reset is on CH422G, handled in main.cpp
      cfg.bus_shared = false;
      cfg.offset_rotation = 0;
      cfg.i2c_port = 0;
      cfg.i2c_addr = I2C_ADDR_GT911;
      cfg.pin_sda  = PIN_I2C_SDA;
      cfg.pin_scl  = PIN_I2C_SCL;
      cfg.freq     = 400000;
      _touch.config(cfg);
      _panel.setTouch(&_touch);
    }
    setPanel(&_panel);
  }
};
