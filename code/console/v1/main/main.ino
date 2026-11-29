// SESP GAME OS 0.1
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>


// hardware-config
#define TFT_CS    5
#define TFT_DC    16
#define TFT_RST   17
#define TFT_SCLK  18
#define TFT_MOSI  23

#define JOY_SW    25
#define JOY_VRY   34
#define JOY_VRX   35

#define MIC_PIN   32

// display initialisation
Adafruit_ST7735 tft = Adafruit_ST7735(
  TFT_CS,
  TFT_DC,
  TFT_RST
);
#define SCREEN_WIDTH  160
#define SCREEN_HEIGHT 128

#define COLOR_BLACK            0x0000  // schwarz
#define COLOR_WHITE            0xFFFF  // weiß
#define COLOR_RED              0xF800  // rot
#define COLOR_TURQUOISE_GREEN  0x06B0  // Türkisgrün
#define COLOR_GREEN            0x07E0  // Grün
#define COLOR_DARK_GREEN       0x03E0  // Dunkelgrün
#define COLOR_TURQUOISE        0x06FF  // Türkis
#define COLOR_DARK_TURQUOISE   0x03EF  // Dunkeltürkis
#define COLOR_DARK_BLUE        0x0010  // Dunkelblau
#define COLOR_BLUE             0x001F  // blau
#define COLOR_YELLOW           0xFFE0  // gelb
#define COLOR_CYAN             0x07FF  // cyan
#define COLOR_MAGENTA          0xF81F  // magenta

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
  for (int i=0 ; i<5 ; i++) {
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
    openBios();
  }
}

// main
void loop() {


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

//bios
void openBios() {
  tft.fillScreen(COLOR_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(COLOR_WHITE);
  tft.setCursor(5, 5);
  tft.print("BIOS (sesp-game-os 0.1)");
}