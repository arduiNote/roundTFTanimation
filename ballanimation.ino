#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

#define TFT_DC 7
#define TFT_CS 10

Adafruit_GC9A01A tft(TFT_CS, TFT_DC);

void setup() {
  tft.begin();
  
  // Fill background with gray (128,128,128)
  uint16_t gray = tft.color565(128, 128, 128);
  tft.fillScreen(gray);
}

void loop() {
  bounceBall();
}

// 🧠 Red ball that erases gray background to black
void bounceBall() {
  int x = 40, y = 40;
  int dx = 3, dy = 2;
  int r = 12;

  for (int i = 0; i < 300; i++) {
    // "Erase" old position by leaving it black
    tft.fillCircle(x, y, r, GC9A01A_BLACK);

    // Update position
    x += dx;
    y += dy;

    // Bounce off edges
    if (x < r || x > tft.width() - r) dx = -dx;
    if (y < r || y > tft.height() - r) dy = -dy;

    // Draw new red ball
    tft.fillCircle(x, y, r, GC9A01A_RED);

    delay(16); // ~60 FPS
  }
}
