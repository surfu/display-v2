#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

struct Butterfly {
  const char* line1;
  const char* line2;
  const char* line3;
};

const Butterfly butterflies[] = {
  { "___   ___", "\\  \\,/  /", "(__/\\__)" },
  { "(@ \\Y/ @)", "\\__+|+__/", "{_/   \\_}" },
  { "((o)\\,/(o))", "\\__ | __/", "{_/'\\_}" },
  { "(@ \\v/ m)", "\\__+|+__/", "{_/   \\_}" },
  { "{~ \\,/ ~}", "\\_~_!_~_/", "(_/'\\_)" },
  { "((0)\\w/(0))", "\\__ | __/", "{@/'\\*}" },
  { "(s  \\Y/  s)", "\\_<>!<>_/", "(_/'\\_)" },
  { "{q \\W/ p}", "\\_#|#_/", "<_/ \\_>" }
};

const int BUTTERFLY_COUNT = sizeof(butterflies) / sizeof(butterflies[0]);

void drawButterflyExact(const Butterfly& b) {
  const int charW = 6;
  const int startY = 20;
  const int rowStep = 12;

  display.setTextSize(1);
  display.setTextWrap(false);

  const char* rows[3] = { b.line1, b.line2, b.line3 };

  for (int r = 0; r < 3; r++) {
    int len = strlen(rows[r]);
    int textWidth = len * charW;
    int x = (SCREEN_WIDTH - textWidth) / 2;
    if (x < 0) x = 0;

    int y = startY + r * rowStep;
    display.setCursor(x, y);
    display.print(rows[r]);
  }
}

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("Помилка ініціалізації SSD1306"));
    for (;;);
  }
  
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  for (int i = 0; i < BUTTERFLY_COUNT; i++) {
    display.clearDisplay();
    drawButterflyExact(butterflies[i]);
    display.display();
    delay(2000);
  }
}