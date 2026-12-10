#include "turkey.h"

// Draws an 800x480 cartoon Thanksgiving scene using only LovyanGFX primitives.
void draw_turkey_scene(lgfx::LovyanGFX &g) {
  auto C = [&](uint8_t r, uint8_t gr, uint8_t b) { return g.color565(r, gr, b); };

  
  const uint16_t TABLE = C(139, 90, 43), TABLE_DK = C(105, 66, 30), CLOTH = C(190, 60, 40);
  const uint16_t BROWN = C(139, 87, 42), BROWN_DK = C(100, 60, 28), BELLY = C(196, 140, 80);
  const uint16_t BLACK = C(30, 30, 30), WHITE = C(255, 255, 255);

  // ---- background gradient ----
  for (int y = 0; y < 340; y++) {
    uint8_t t = y * 255 / 340;
    g.drawFastHLine(0, y, 800, C(255, 214 + (26 * t / 255), 140 + (60 * t / 255)));
  }

  // ---- falling autumn leaves ----
  const int leaves[][3] = {{40, 60, 0}, {120, 150, 1}, {70, 260, 2}, {730, 70, 1}, {680, 170, 0},
                           {760, 280, 2}, {200, 40, 2}, {600, 40, 0}, {30, 200, 1}, {770, 160, 2}};
  const uint16_t leafCol[] = {C(200, 70, 20), C(230, 140, 20), C(160, 40, 20)};
  for (auto &l : leaves) {
    g.fillEllipse(l[0], l[1], 14, 8, leafCol[l[2]]);
    g.drawLine(l[0] - 14, l[1], l[0] + 14, l[1], BROWN_DK);
  }

  // ---- title ----
  g.setFont(&fonts::FreeSerifBoldItalic24pt7b);
  g.setTextDatum(lgfx::top_center);
  g.setTextColor(C(120, 50, 10));
  g.drawString("Happy Thanksgiving!", 402, 12);
  g.setTextColor(C(200, 70, 20));
  g.drawString("Happy Thanksgiving!", 400, 10);
  g.setTextDatum(lgfx::top_left);

  // ---- tail feathers (fan behind the body) ----
  const int cx = 400, cy = 270;
  const uint16_t fcol[] = {C(200, 40, 30), C(235, 120, 20), C(245, 190, 30), C(120, 150, 40), C(150, 80, 30)};
  for (int ring = 0; ring < 2; ring++) {
    int len = ring == 0 ? 190 : 150;
    for (int i = -4; i <= 4; i++) {
      float a = i * 18.0f * DEG_TO_RAD;
      if (ring) a = (i * 18.0f + 9.0f) * DEG_TO_RAD;
      if (ring && i == 4) continue;
      int tx = cx + (int)(sinf(a) * len);
      int ty = cy - (int)(cosf(a) * len);
      int px = (int)(cosf(a) * 28), py = (int)(sinf(a) * 28);
      uint16_t col = fcol[(i + 4 + ring * 2) % 5];
      g.fillTriangle(cx - px, cy - py, cx + px, cy + py, tx, ty, col);
      g.fillCircle(tx, ty, 26, col);
      g.fillCircle(tx, ty, 14, C(60, 40, 120));
      g.fillCircle(tx, ty, 6, C(240, 240, 255));
    }
  }

  // ---- table ----
  g.fillRect(0, 335, 800, 145, TABLE);
  for (int y = 350; y < 480; y += 22) g.drawFastHLine(0, y, 800, TABLE_DK);
  g.fillRect(0, 335, 800, 10, TABLE_DK);
  g.fillRect(60, 345, 680, 135, CLOTH);
  for (int x = 60; x < 740; x += 34)
    for (int y = 345; y < 480; y += 34) g.fillRect(x, y, 17, 17, C(215, 85, 60));

  // ---- turkey legs / feet ----
  for (int s = -1; s <= 1; s += 2) {
    int lx = cx + s * 38;
    g.fillRect(lx - 4, 330, 8, 22, C(235, 150, 20));
    g.fillTriangle(lx, 352, lx - 24, 366, lx - 12, 350, C(235, 150, 20));
    g.fillTriangle(lx, 352, lx + 24, 366, lx + 12, 350, C(235, 150, 20));
    g.fillTriangle(lx, 352, lx - 6, 370, lx + 6, 370, C(235, 150, 20));
  }

  // ---- body ----
  g.fillEllipse(cx, cy + 30, 105, 92, BROWN);
  g.fillEllipse(cx, cy + 48, 72, 62, BELLY);
  // wing tips
  g.fillEllipse(cx - 92, cy + 28, 26, 52, BROWN_DK);
  g.fillEllipse(cx + 92, cy + 28, 26, 52, BROWN_DK);
  // breast feather scallops
  for (int r = 0; r < 3; r++)
    for (int c = -2; c <= 2; c++)
      g.drawArc(cx + c * 24 + (r & 1) * 12, cy + 18 + r * 24, 10, 12, 20, 160, BROWN_DK);

  // ---- head ----
  g.fillCircle(cx, cy - 78, 44, BROWN);
  // wattle + beak
  g.fillEllipse(cx + 2, cy - 38, 10, 22, C(210, 30, 30));
  g.fillTriangle(cx - 14, cy - 80, cx + 14, cy - 80, cx, cy - 52, C(250, 170, 20));
  g.fillTriangle(cx - 14, cy - 80, cx + 14, cy - 80, cx, cy - 66, C(235, 140, 10));
  // eyes
  for (int s = -1; s <= 1; s += 2) {
    g.fillCircle(cx + s * 18, cy - 96, 12, WHITE);
    g.fillCircle(cx + s * 18 + s * -2, cy - 94, 6, BLACK);
    g.fillCircle(cx + s * 18 + s * -4, cy - 97, 2, WHITE);
  }
  g.drawLine(cx - 32, cy - 114, cx - 8, cy - 108, BLACK);   // eyebrows
  g.drawLine(cx + 32, cy - 114, cx + 8, cy - 108, BLACK);

  // ---- pilgrim hat ----
  g.fillRect(cx - 34, cy - 160, 68, 50, BLACK);
  g.fillEllipse(cx, cy - 112, 58, 11, BLACK);
  g.fillRect(cx - 34, cy - 128, 68, 11, C(180, 120, 40));
  g.fillRect(cx - 9, cy - 131, 18, 17, C(250, 220, 60));
  g.fillRect(cx - 5, cy - 127, 10, 9, C(180, 120, 40));

  // ---- cranberry sauce bowl (left of turkey) ----
  g.fillEllipse(210, 400, 60, 16, C(235, 235, 245));
  g.fillArc(210, 395, 0, 58, 0, 180, C(245, 245, 255));
  g.fillEllipse(210, 392, 52, 12, C(165, 20, 45));
  for (int i = 0; i < 9; i++) g.fillCircle(176 + i * 9, 388 + (i % 3) * 4, 5, C(200, 30, 60));

  // ---- pumpkin pie (far left) ----
  g.fillEllipse(110, 420, 78, 20, C(210, 160, 90));
  g.fillEllipse(110, 412, 70, 16, C(230, 130, 30));
  g.fillCircle(110, 405, 11, C(255, 250, 240));
  g.fillCircle(100, 409, 8, C(255, 250, 240));
  g.fillCircle(122, 409, 8, C(255, 250, 240));
  for (int i = 0; i < 18; i++) g.fillCircle(46 + i * 4, 427 - (int)(sinf(i / 17.0f * PI) * 0), 4, C(180, 130, 70));

  // ---- mashed potatoes with butter (right of turkey) ----
  g.fillEllipse(590, 400, 60, 16, C(235, 235, 245));
  g.fillCircle(590, 390, 40, C(250, 240, 200));
  g.fillRect(550, 390, 80, 10, C(250, 240, 200));
  g.fillRect(580, 372, 20, 12, C(255, 225, 90));
  g.fillRect(548, 395, 84, 4, C(90, 50, 20));   // gravy line

  // ---- pumpkin (far right) ----
  for (int i = -2; i <= 2; i++) g.fillEllipse(690 + i * 16, 410, 22, 36, i & 1 ? C(235, 110, 20) : C(250, 130, 30));
  g.fillRect(686, 366, 8, 16, C(60, 110, 30));
  g.drawArc(698, 372, 8, 10, 180, 320, C(60, 140, 40));

  // ---- corn cobs ----
  for (int k = 0; k < 2; k++) {
    int ox = 335 + k * 30, oy = 428;
    g.fillEllipse(ox, oy, 40, 14, C(250, 215, 40));
    for (int i = -3; i <= 3; i++) g.drawFastVLine(ox + i * 10, oy - 10, 20, C(220, 170, 20));
    g.fillTriangle(ox - 50, oy, ox - 28, oy - 14, ox - 28, oy + 14, C(80, 140, 40));
  }

  // ---- dinner rolls ----
  for (int i = 0; i < 4; i++) g.fillEllipse(455 + i * 28, 440, 18, 12, C(220, 160, 90));
  for (int i = 0; i < 3; i++) g.fillEllipse(469 + i * 28, 426, 18, 12, C(235, 175, 100));

  // ---- acorns / small leaves on the cloth ----
  g.fillEllipse(145, 458, 9, 6, C(160, 100, 40));
  g.fillEllipse(760, 456, 12, 7, C(200, 70, 20));
}
