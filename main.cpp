#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

String currentVal = "--";

void drawScreen() {
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.print(currentVal);
 
  float num = currentVal.toFloat();
  if (num < 0.0f) num = 0.0f;
  if (num > 100.0f) num = 100.0f;
  int barW = (int)((num / 100.0f) * (SCREEN_WIDTH - 4));

  display.drawRect(2, 50, SCREEN_WIDTH - 4, 10, SSD1306_WHITE);
  display.fillRect(2, 50, barW, 10, SSD1306_WHITE);

  display.display();
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(50);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (true) {}
  }

  drawScreen();
}

void loop() {
  if (Serial.available() > 0) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.length() > 0) {
      currentVal = line;
      drawScreen();
    }
  }
}