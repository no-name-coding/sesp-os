#include "global.h"



//joyStick
joyStick::joyStick(int pins[]) {
  for (int i = 0; i < 3; i++) {
    this->pins[i] = pins[i];
  }
  pinMode(pins[0], INPUT_PULLUP);
  pinMode(pins[1], INPUT);
  pinMode(pins[2], INPUT);
}
void joyStick::read() {
  posX = analogRead(pins[1]);
  posY = analogRead(pins[2]);
  if (posX > 3500) {
    xPos = -1;
  } else {
    if (posX < 500) {
      xPos = 1;
    } else {
      xPos = 0;
    }
  }
  if (posY > 3500) {
    yPos = -1;
  } else {
    if (posY < 500) {
      yPos = 1;
    } else {
      yPos = 0;
    }
  }
}



//menu rendering
void renderMenu(String menusAll[], int length, int &retVar) {
  String menus[4];
  getListElement(menusAll, menus, 0, 4, length);
  int selected = 0;
  int down = 0;
  showMenu(menus, selected);
  bool draw = false;
  bool joyXwR = false;
  bool loopOut = true;
  while (
    digitalRead(JOY_SW) == HIGH
    && loopOut
  ) {
    joyStick1.read();
    if (joyStick1.yPos == 1) {
      selected -= 1;
      draw = true;
    }
    if (joyStick1.yPos == -1) {
      selected += 1;
      draw = true;
    }
    if (draw) {
      if (selected < 0) {
        if (down > 0) {
          selected = 0;
          down -= 1;
        } else {
          selected = 3;
          down = max(length - 4, 0);
        }
      }
      if (selected > 3) {
       if (down < max(length - 4, 0)) {
        selected = 3;
         down += 1;
        } else {
          selected = 0;
          down = 0;
        }
      }
      getListElement(menusAll, menus, down, 4, length);
      showMenu(menus, selected);
      while (!(joyStick1.yPos == 0)) {
        joyStick1.read();
        delay(10);
      }
      draw = false;
    }
    bool joyXR = (joyStick1.xPos == 1);
    if (joyXR) {
      joyXwR = true;
    }
    if (!(joyXR) && joyXwR) {
      loopOut = false;
    }
  delay(10);
  }
  retVar = selected + down;
}
void showMenu(String menus[], int selected) {
    tft.fillScreen(COLOR_BLACK);
    int menuCount = 4;
    int boxWidth = 130;
    int boxHeight = 24;
    int spacing = 5;
    int startX = (160 - boxWidth) / 2;
    int startY = 7;
    for (int i = 0; i < menuCount; i++) {
        int y = startY + i * (boxHeight + spacing);
        // background
        uint16_t bgColor = (i == selected)
                           ? COLOR_GREEN
                           : COLOR_DARK_GREEN;
        uint16_t textColor = COLOR_WHITE;
        tft.fillRoundRect(startX, y, boxWidth, boxHeight, 6, bgColor);
        // centered text
        tft.setTextSize(1);
        tft.setTextColor(textColor);
        int16_t x1, y1;
        uint16_t w, h;
        tft.getTextBounds(
            menus[i],
            0, 0,
            &x1, &y1,
            &w, &h
        );
        int textX = startX + (boxWidth - w) / 2;
        int textY = y + (boxHeight - h) / 2;
        tft.setCursor(textX, textY);
        tft.print(menus[i]);
    }
}



//error
void showError(int num, String text) {
  tft.fillScreen(COLOR_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(COLOR_RED);
  tft.setCursor(10, 10);
  tft.print(String(num) + ": " + text);
}



//utils
void getListElement(
  String list[],
  String result[],
  int element,
  int length,
  int listLength
) {
  for (int i = 0; i < length; i++) {
    if (i + element < listLength) {
      result[i] = list[i + element];
    } else {
      result[i] = "";
    }
  }
}