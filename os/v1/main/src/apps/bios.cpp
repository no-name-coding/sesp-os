#include "../../global.h"
#include "../../apps.h"

//bios
void startBios() {
  while (true) {
    tft.fillScreen(COLOR_BLACK);
    tft.setTextSize(1);
    tft.setTextColor(COLOR_WHITE);
    tft.setCursor(5, 5);
    tft.print("BIOS (sesp-game-os 0.1)");
  //live values
    tft.setTextColor(COLOR_WHITE);
    tft.setCursor(5, 30);
    tft.print("stick1-x: ");
    tft.print(analogRead(JOY_VRX));
    tft.print("    ");
    tft.setCursor(5, 45);
    tft.print("stick1-y: ");
    tft.print(analogRead(JOY_VRY));
    tft.print("    ");
    tft.setCursor(5, 60);
    tft.print("stick1-sw: ");
    tft.print(digitalRead(JOY_SW) == LOW ? "PRESSED " : "RELEASED");
    delay(50);
  }
}