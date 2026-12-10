# Waveshare ESP32-S3-Touch-LCD-4.3 PlatformIO Template

A starter project for the **Waveshare ESP32-S3-Touch-LCD-4.3** development board, using PlatformIO, the Arduino framework and [LovyanGFX](https://github.com/lovyan03/LovyanGFX).

## Board

| Feature | Details |
| --- | --- |
| MCU | ESP32-S3, 8 MB flash, 8 MB octal PSRAM |
| Display | 4.3" 800x480 RGB parallel LCD |
| Touch | GT911 capacitive (I2C) |
| IO expander | CH422G (touch reset, LCD reset, backlight, SD chip select, USB/CAN select) |
| Peripherals | microSD, RS485, CAN (TWAI), I2C header |

## What the demo does

1. Draws color bars and reports an I2C scan, microSD status, RS485 and CAN status.
2. After a few seconds, draws a Thanksgiving turkey scene using LovyanGFX primitives.
3. Draws a dot wherever you touch the screen, and sends an RS485 heartbeat once a second.

## Getting started

Install [PlatformIO](https://platformio.org/), then:

```sh
git clone https://github.com/JasonBolbach/WaveShare-ESP32-Touch-LCD-4.3.git
cd WaveShare-ESP32-Touch-LCD-4.3
pio run -t upload
pio device monitor
```

## Enabling CAN

CAN shares GPIO19/20 with native USB, so it is off by default. To enable it, add `-DENABLE_CAN=1` to `build_flags` in `platformio.ini`. This disables USB-CDC serial; use the UART port for flashing and serial output.

## Layout

| File | Purpose |
| --- | --- |
| `include/Pins.h` | All pin assignments and I2C addresses |
| `include/LGFX_WS43.hpp` | LovyanGFX panel and touch configuration |
| `src/board.cpp` | CH422G, microSD, RS485 and CAN support |
| `src/main.cpp` | Demo application |
| `src/turkey.cpp` | Turkey drawing |

If the display flickers or shimmers, lower `freq_write` in `include/LGFX_WS43.hpp` to 12-14 MHz.

## License

[MIT](LICENSE)
