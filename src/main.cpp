#include <Arduino.h>
#include "board.h"
#include "LGFX_WS43.hpp"
#include "turkey.h"
#if ENABLE_CAN
#include <driver/twai.h>
#endif

LGFX gfx;

static char i2c_line[96] = "I2C: -";
static bool can_ok = false;
static bool show_status = true;
static uint32_t rs485_rx = 0, rs485_tx = 0, can_rx = 0;

static void status(int row, uint16_t color, const char *fmt, ...) {
  char buf[96];
  va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
  if (!show_status) { Serial.println(buf); return; }
  gfx.setTextSize(2);
  gfx.setTextColor(color, TFT_BLACK);
  gfx.fillRect(20, 100 + row * 28, 760, 26, TFT_BLACK);
  gfx.setCursor(20, 100 + row * 28);
  gfx.print(buf);
  Serial.println(buf);
}

void setup() {
  Serial.begin(115200);
  delay(500);

  board_init();               // I2C + CH422G + touch reset + backlight
  gfx.init();
  gfx.fillScreen(TFT_BLACK);

  const uint16_t cols[] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_WHITE};
  for (int i = 0; i < 4; i++) gfx.fillRect(i * 200, 0, 200, 60, cols[i]);

  // I2C scan (touch 0x5D/0x14, CH422G 0x24/0x38 and anything on the header)
  uint8_t addrs[16];
  int n = board_i2c_scan(addrs, 16);
  int len = snprintf(i2c_line, sizeof i2c_line, "I2C devices (%d):", n);
  for (int i = 0; i < n && len < (int)sizeof i2c_line - 6; i++)
    len += snprintf(i2c_line + len, sizeof i2c_line - len, " %02X", addrs[i]);
  status(0, TFT_CYAN, "%s", i2c_line);

  if (sd_begin()) status(1, TFT_GREEN, "SD: OK, %llu MB", sd_size_mb());
  else            status(1, TFT_RED,   "SD: no card / init failed");

  rs485_begin(115200);
  status(2, TFT_GREEN, "RS485: UART1 115200 (TX15 RX16)");

#if ENABLE_CAN
  can_ok = can_begin(500000);
  status(3, can_ok ? TFT_GREEN : TFT_RED, "CAN: %s (500k)", can_ok ? "started" : "failed");
#else
  status(3, TFT_YELLOW, "CAN: disabled (build with -DENABLE_CAN=1)");
#endif

  status(5, TFT_WHITE, "Touch the screen...");

  // Test picture: hold the peripheral status for a few seconds, then draw the turkey
  delay(4000);
  show_status = false;
  draw_turkey_scene(gfx);
}

void loop() {
  static uint32_t last_tx = 0;
  static uint16_t hue = 0;

  // RS485: send a heartbeat once a second, count whatever comes back
  if (millis() - last_tx > 1000) {
    last_tx = millis();
    Serial1.printf("hello %lu\r\n", (unsigned long)rs485_tx++);
    status(2, TFT_GREEN, "RS485: tx=%lu rx=%lu bytes", (unsigned long)rs485_tx, (unsigned long)rs485_rx);
#if ENABLE_CAN
    if (can_ok) {
      twai_message_t m = {};
      m.identifier = 0x123; m.data_length_code = 4;
      memcpy(m.data, &rs485_tx, 4);
      twai_transmit(&m, 0);
    }
#endif
  }
  while (Serial1.available()) { Serial1.read(); rs485_rx++; }

#if ENABLE_CAN
  if (can_ok) {
    twai_message_t m;
    while (twai_receive(&m, 0) == ESP_OK) {
      can_rx++;
      status(4, TFT_GREEN, "CAN rx: id=0x%03X dlc=%d (total %lu)", (unsigned)m.identifier, m.data_length_code, (unsigned long)can_rx);
    }
  }
#endif

  // Touch
  lgfx::touch_point_t tp[5];
  int n = gfx.getTouchRaw(tp, 5);
  for (int i = 0; i < n; i++) {
    gfx.fillCircle(tp[i].x, tp[i].y, 12, gfx.color565((hue + i * 60) & 0xFF, 255 - (hue & 0xFF), 128 + i * 20));
    status(5, TFT_YELLOW, "Touch %d: x=%d y=%d", i, tp[i].x, tp[i].y);
  }
  if (n) hue += 3;
  delay(10);
}
