#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

String buf = "";
int lastShown = -1;

void clearScreen() {
  display.clearDisplay();
  display.display();
}

void showOnScreen(int fingers) {
  fingers = constrain(fingers, 0, 5);
  if (fingers == lastShown) return;
  lastShown = fingers;

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.print("Fingers: ");
  display.println(fingers);

  // Якщо треба намалювати картинку/іконку (bitmap) під числом:
  // display.drawBitmap(x, y, myBitmap, width, height, SSD1306_WHITE);

  display.display();
}

void setup() {
  Serial.begin(9600);
  buf.reserve(32);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED not found"));
    for (;;) {}
  }

  clearScreen(); // Очищаємо екран на початку
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Ready..."));
  display.display();
}

void loop() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n') {
      buf.trim();
      if (buf.startsWith("F:")) {
        int val = buf.substring(2).toInt();
        showOnScreen(val);
      }
      buf = "";
    } else if (buf.length() < 28) {
      buf += c;
    } else {
      buf = "";
    }
  }
}