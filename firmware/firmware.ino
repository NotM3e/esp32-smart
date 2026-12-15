#include <U8g2lib.h>
#include <Wire.h>

// Ten sam typ wyświetlacza i piny I2C, co w Twoim zegarku
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
  U8G2_R0,
  U8X8_PIN_NONE
);

void setup() {
  Wire.begin(21, 22);
  u8g2.begin();
}

void loop() {
  // 1. Cały ekran czarny
  u8g2.clearBuffer();
  u8g2.sendBuffer();
  delay(1500);

  // 2. Cały ekran świeci — sprawdź, czy wszystkie piksele działają
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  u8g2.drawBox(0, 0, 128, 64);
  u8g2.sendBuffer();
  delay(1500);

  // 3. Szachownica — pokaże ewentualne martwe linie lub obszary
  u8g2.clearBuffer();
  for (int y = 0; y < 64; y += 8) {
    for (int x = 0; x < 128; x += 8) {
      if (((x / 8) + (y / 8)) % 2 == 0) {
        u8g2.drawBox(x, y, 8, 8);
      }
    }
  }
  u8g2.sendBuffer();
  delay(1500);

  // 4. Naprzemienne poziome pasy
  u8g2.clearBuffer();
  for (int y = 0; y < 64; y += 8) {
    if ((y / 8) % 2 == 0) {
      u8g2.drawBox(0, y, 128, 8);
    }
  }
  u8g2.sendBuffer();
  delay(1500);
}
