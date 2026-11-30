#include "global.h"
#include "apps.h"

//bios
void startBios() {
  tft.fillScreen(COLOR_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(COLOR_WHITE);
  tft.setCursor(5, 5);
  tft.print("BIOS (sesp-game-os 0.1)");
}

