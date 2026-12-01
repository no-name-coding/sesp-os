// SESP GAME OS 0.1
#include "global.h"
#include "apps.h"
// display initialisation
Adafruit_ST7735 tft = Adafruit_ST7735(
  TFT_CS,
  TFT_DC,
  TFT_RST
);



// setup
void setup() {
  //display
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(COLOR_BLACK);
  showBootScreen(90);
  //init
  pinMode(JOY_SW, INPUT_PULLUP);
  pinMode(JOY_VRX, INPUT);
  pinMode(JOY_VRY, INPUT);
  pinMode(MIC_PIN, INPUT);
  for (int i=0 ; i<2 ; i++) {
    delay(80);
    showBootScreen(150);
    delay(80);
    showBootScreen(270);
    delay(80);
    showBootScreen(330);
    delay(80);
    showBootScreen(90);
  }
  if (digitalRead(JOY_SW) == LOW) {
    startBios();
  }
}



// main
void loop() {
  openMainMenu();
}



// start-screen
void showBootScreen(float rotation) {
  tft.fillScreen(COLOR_BLACK);
  // midpoint
  int cx = 80;
  int cy = 56;
  // outer radius
  int r = 34;
  // triangles
  uint16_t colors[6] = {
    COLOR_DARK_BLUE,
    COLOR_DARK_TURQUOISE,
    COLOR_TURQUOISE_GREEN,
    COLOR_TURQUOISE,
    COLOR_GREEN,
    COLOR_DARK_GREEN
  };
  for (int i = 0; i < 6; i++) {
    float a1 = radians(i * 60 - 30 + rotation);
    float a2 = radians((i + 1) * 60 - 30 - rotation);
    int x1 = cx + cos(a1) * r;
    int y1 = cy + sin(a1) * r;
    int x2 = cx + cos(a2) * r;
    int y2 = cy + sin(a2) * r;
    tft.fillTriangle(
      cx, cy,
      x1, y1,
      x2, y2,
      colors[i]
    );
  }
  //boarder
  for (int i = 0; i < 6; i++) {
    float a1 = radians(i * 60 - 30 + rotation);
    float a2 = radians((i + 1) * 60 - 30 - rotation);
    int x1 = cx + cos(a1) * r;
    int y1 = cy + sin(a1) * r;
    int x2 = cx + cos(a2) * r;
    int y2 = cy + sin(a2) * r;
    tft.drawLine(x1, y1, x2, y2, COLOR_WHITE);
  }
  //midpoint
  tft.fillCircle(cx, cy, 3, COLOR_WHITE);
  // version
  tft.setTextSize(1);
  tft.setTextColor(COLOR_WHITE);
  tft.setCursor(60, 118);
  tft.print("sesp-game-os 0.1");
}



//main-menu
void openMainMenu() {
  String menus[] = {
    "Games",
    "Store",
    "Netzwerk",
    "Settings"
  };
  int openApp = -1;
  renderMenu(menus, 4, openApp);
  switch (openApp) {
    case 2: showError(000, "opened network app"); break;
    default:
    showError(101, "app-selection-error");
    delay(1000);
    break;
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
  while (digitalRead(JOY_SW) == HIGH) {
    int joyY = analogRead(JOY_VRY);
    if (joyY < 1000) {
      selected -= 1;
      draw = true;
    }
    if (joyY > 3000) {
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
      while (joyY < 1000 || joyY > 3000) {
        joyY = analogRead(JOY_VRY);
        delay(10);
      }
      draw = false;
    }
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