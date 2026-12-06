
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// TFT-Pins
#define TFT_CS 5
#define TFT_DC 16
#define TFT_RST 17
#define TFT_SCLK 18
#define TFT_MOSI 23

// SD-Karten-Pins (deine bisherigen Pins)
#define SD_SCLK 26
#define SD_MISO 19
#define SD_MOSI 21
#define SD_CS 27

#define COLOR_BLACK 0x0000
#define COLOR_WHITE 0xFFFF
#define COLOR_RED   0xF800
#define COLOR_GREEN 0x07E0

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

// Eigener SPI-Bus für die SD-Karte
SPIClass sdSPI(HSPI);

void setup() {
  Serial.begin(115200);

  // TFT-SPI initialisieren
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(COLOR_BLACK);

  tft.setTextSize(1);
  tft.setTextColor(COLOR_WHITE);
  tft.setCursor(5, 5);
  tft.println("SD-Karten-Test");

  // SD-SPI separat initialisieren
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  sdSPI.begin(SD_SCLK, SD_MISO, SD_MOSI, SD_CS);

  tft.setCursor(5, 25);
  tft.println("Initialisiere SD...");

  if (!SD.begin(SD_CS, sdSPI, 1000000)) {
    Serial.println("SD-Initialisierung fehlgeschlagen!");

    tft.setTextColor(COLOR_RED);
    tft.setCursor(5, 45);
    tft.println("SD Fehler!");
    return;
  }

  Serial.println("SD-Karte erkannt!");

  tft.setTextColor(COLOR_GREEN);
  tft.setCursor(5, 45);
  tft.println("SD erkannt!");

  Serial.print("Kartengroesse: ");
  Serial.print(SD.cardSize() / (1024 * 1024));
  Serial.println(" MB");

  tft.setCursor(5, 65);
  tft.println("SD-Karte erkannt!");
}

void loop() {
}
