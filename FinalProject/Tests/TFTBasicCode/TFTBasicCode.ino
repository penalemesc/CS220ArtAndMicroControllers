#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

// Pin definitions
#define TFT_CS     10
#define TFT_RST    9
#define TFT_DC     8

// Create GC9A01 object
Adafruit_GC9A01A tft = Adafruit_GC9A01A(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(9600);
  Serial.println("Initializing GC9A01...");
  delay(1000);

  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));

  tft.begin();
  Serial.println("Initialization complete.");

  tft.setRotation(2); // Landscape mode
  tft.fillScreen(GC9A01A_BLACK);

  // Display Title
  tft.setTextColor(GC9A01A_WHITE);
  tft.setTextSize(3);
 tft.setCursor(30, 60);
  tft.print("GC9A01 Demo");
  delay(1000);

  // Animation 1: Circle Expansion
  for (int r = 10; r <= 100; r += 10) {
    tft.drawCircle(120, 120, r, GC9A01A_CYAN);
    delay(100);
  }
  delay(500);
  tft.fillScreen(GC9A01A_BLACK);

  // Animation 2: Colorful Rectangles
  for (int i = 0; i < 5; i++) {
    tft.fillRect(20 + (i * 30), 60, 50, 50, GC9A01A_RED + (i * 1000));
    delay(300);
  }
  delay(500);
  tft.fillScreen(GC9A01A_BLACK);

  // Animation 3: Moving Line
  for (int x = 0; x < 240; x += 10) {
    tft.drawLine(x, 0, 239 - x, 239, GC9A01A_YELLOW);
    delay(100);
  }
  delay(500);
  tft.fillScreen(GC9A01A_BLACK);

  // Animation 4: Spinning Wheel
  for (int angle = 0; angle < 360; angle += 30) {
    int x1 = 120 + cos(radians(angle)) * 100;
    int y1 = 120 + sin(radians(angle)) * 100;
    tft.drawLine(120, 120, x1, y1, GC9A01A_MAGENTA);
    delay(100);
  }
  delay(500);
tft.fillScreen(GC9A01A_BLACK);

  for (int x = 0; x < 240; x += 10) {
    tft.drawLine(x, 0, 239 - x, 239, GC9A01A_YELLOW);
    delay(100);
  }
  delay(500);
tft.fillScreen(GC9A01A_BLACK);


  for (int angle = 0; angle < 360; angle += 30) {
    int x1 = 120 + cos(radians(angle)) * 100;
    int y1 = 120 + sin(radians(angle)) * 100;
    tft.drawLine(120, 120, x1, y1, GC9A01A_MAGENTA);
    delay(100);
  }

  delay(1000);
  tft.fillScreen(GC9A01A_BLACK);
  tft.setTextSize(2);
  tft.setCursor(50, 100);
  tft.print("Demo Complete");
  tft.setTextSize(1);
  tft.setCursor(50, 150);
  tft.print("DoIt.20");
}

void loop() {
  // No loop actions
}