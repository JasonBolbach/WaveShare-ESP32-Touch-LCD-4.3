#include "board.h"
#include <SPI.h>
#include <SD.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#if ENABLE_CAN
#include <driver/twai.h>
#endif

// The I2C bus is owned by LovyanGFX (the touch driver uses it too), so the
// expander goes through lgfx::i2c rather than Wire.
static constexpr uint32_t I2C_FREQ = 400000;
static uint8_t exio_state = 0;
static bool sd_ok = false;

static void ch422g_write(uint8_t addr, uint8_t val) {
  lgfx::i2c::transactionWrite(I2C_PORT, addr, &val, 1, I2C_FREQ);
}

void exio_set(uint8_t bit, bool v) {
  if (v) exio_state |= (1 << bit); else exio_state &= ~(1 << bit);
  ch422g_write(I2C_ADDR_CH422G_OC, exio_state);   // OC output register
}

void board_init() {
  lgfx::i2c::init(I2C_PORT, PIN_I2C_SDA, PIN_I2C_SCL);
  ch422g_write(I2C_ADDR_CH422G_SYS, 0x01);         // OC pins as push-pull outputs

  // GT911: INT low while reset releases -> address I2C_ADDR_GT911 (0x5D)
  pinMode(PIN_TP_INT, OUTPUT);
  digitalWrite(PIN_TP_INT, LOW);

  exio_state = 0;
  exio_set(EXIO_SD_CS, true);
  exio_set(EXIO_LCD_RST, true);
  exio_set(EXIO_USB_SEL, ENABLE_CAN ? true : false);
  exio_set(EXIO_TP_RST, false);
  delay(20);
  exio_set(EXIO_TP_RST, true);
  delay(60);
  pinMode(PIN_TP_INT, INPUT);
  exio_set(EXIO_LCD_BL, true);
}

int board_i2c_scan(uint8_t *addrs, int max) {
  int n = 0;
  for (uint8_t a = 0x08; a < 0x78 && n < max; a++) {
    uint8_t dummy = 0;
    // zero-length write is not supported by every driver; a 1-byte read works as a probe
    auto r = lgfx::i2c::transactionRead(I2C_PORT, a, &dummy, 1, I2C_FREQ);
    if (r.has_value()) addrs[n++] = a;
  }
  return n;
}

// ---------------- microSD ----------------
// CS is on the expander, which SD.begin() can't toggle. Only one device sits on
// this SPI bus, so hold CS low permanently and pass no CS pin to the driver.
bool sd_begin() {
  exio_set(EXIO_SD_CS, false);
  SPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, -1);
  sd_ok = SD.begin(-1, SPI, 4000000);
  return sd_ok;
}
bool sd_mounted() { return sd_ok; }
uint64_t sd_size_mb() { return sd_ok ? SD.cardSize() / (1024ULL * 1024ULL) : 0; }

// ---------------- RS485 ----------------
void rs485_begin(uint32_t baud) {
  Serial1.begin(baud, SERIAL_8N1, PIN_RS485_RX, PIN_RS485_TX);
}

// ---------------- CAN ----------------
bool can_begin(uint32_t bitrate) {
#if ENABLE_CAN
  exio_set(EXIO_USB_SEL, true);
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT((gpio_num_t)PIN_CAN_TX, (gpio_num_t)PIN_CAN_RX, TWAI_MODE_NORMAL);
  twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS();
  if (bitrate == 250000) t = TWAI_TIMING_CONFIG_250KBITS();
  else if (bitrate == 1000000) t = TWAI_TIMING_CONFIG_1MBITS();
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install(&g, &t, &f) != ESP_OK) return false;
  return twai_start() == ESP_OK;
#else
  (void)bitrate;
  return false;
#endif
}
