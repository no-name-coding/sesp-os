#ifndef SHARED_H
#define SHARED_H

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <ArduinoJson.h>

// Display
#define TFT_CS    5
#define TFT_DC    16
#define TFT_RST   17
#define TFT_SCLK  18
#define TFT_MOSI  23
extern Adafruit_ST7735 tft;
#define SCREEN_WIDTH  160
#define SCREEN_HEIGHT 128

// SD-Karten-Shield
#define SD_CS    27
#define SD_SCLK  26
#define SD_MISO  19
#define SD_MOSI  21
extern SPIClass sdSPI;

// Mikrofon
#define MIC_PIN   32

// Farben
#define COLOR_BLACK            0x0000  // schwarz
#define COLOR_DARK_GRAY        0x39E7  //dunkelgrau
#define COLOR_GRAY             0x8410  // grau
#define COLOR_LIGHT_GRAY       0xC618  // hellgrau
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

void renderMenu(String menusAll[], int length, int &retVar);
void showMenu(String menus[], int selected);
void showError(int num, String text);
void getListElement(String list[], String result[], int element, int length, int listLength);

// Joystick
class joyStick {
  public:
    joyStick(int pins[]);
    void read();
    int xPos;
    int yPos;
  private:
    int posX;
    int posY;
    int pins[3];
};
#define JOY_SW    25
#define JOY_VRY   34
#define JOY_VRX   35
extern joyStick joyStick1;

//network
class Network {
  public:
    Network();
    void startup();
    JsonDocument savedNetworks();
    JsonDocument localNetworks();
    void connect(String ssid, String password);
  private:
    String connected[2];
    JsonDocument storage;
};

#endif