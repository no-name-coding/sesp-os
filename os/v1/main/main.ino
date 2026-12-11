// SESP GAME OS 0.1
#include "global.h"
#include "apps.h"
// display initialisation
Adafruit_ST7735 tft = Adafruit_ST7735(
  TFT_CS,
  TFT_DC,
  TFT_RST
);

SPIClass sdSPI(HSPI);

joyStick joyStick1 = joyStick((int[]){JOY_SW, JOY_VRX, JOY_VRY});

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
  showBootScreen(150);
  int i = 0;
  while (!initSD() && i<10) {
    delay(100);
    i++;
  }
  if (i > 9) {
    showError(201, "SD-startup-error");
    delay(99999999);
  }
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



// sd-setup
bool initSD() {
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  delay(200);
  sdSPI.begin(SD_SCLK, SD_MISO, SD_MOSI, SD_CS);
  delay(200);
  if (!SD.begin(SD_CS, sdSPI, 400000)) {
    return false;
  }
  return true;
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
    case 2: startNetwork(); break;
    default:
    showError(101, "app-selection-error");
    delay(1000);
    break;
  }
}