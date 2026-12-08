#include "../../global.h"
#include "../../apps.h"

void setColor(int pos, int selected, bool dark) {
  if (pos == selected) {
    tft.setTextColor(
      dark ? COLOR_DARK_GRAY : COLOR_WHITE,
      COLOR_GRAY
    );
  } else {
    tft.setTextColor(
      dark ? COLOR_GRAY : COLOR_WHITE,
      COLOR_BLACK
    );
  }
}

//bios
void startBios() {
  int selected = 0;
  int on = -1;
  while (true) {
    tft.fillScreen(COLOR_BLACK);
    tft.setTextSize(1);
    tft.setTextColor(COLOR_WHITE);
    tft.setCursor(5, 5);
    tft.print("BIOS (sesp-game-os 0.1)");
    if (on == -1) {
      setColor(0, selected, false);
      tft.setCursor(5, 30);
      tft.print("Stick 1");
      setColor(1, selected, true);
      tft.setCursor(5, 45);
      tft.print("Stick 2");
      setColor(2, selected, false);
      tft.setCursor(5, 60);
      tft.print("SD-Card");
    }
    if (on == 0) {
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
    }
    joyStick1.read();
    if (joyStick1.yPos == 1 && selected > 0) {
      selected -= 1;
    }
    if (joyStick1.yPos == -1 && selected < 2) {
      selected += 1;
    }
    if (joyStick1.xPos == -1) {
      on = -1;
      selected = 0;
    }
    if (
      joyStick1.xPos == 1 &&
      !(selected == 1)
    ) {
      on = selected;
      selected = 0;
    }
    delay(150);
  }
}