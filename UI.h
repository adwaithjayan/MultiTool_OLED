#ifndef UI_H
#define UI_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// External reference to the display object defined in the .ino
extern Adafruit_SSD1306 display;
extern bool configSound;

// --- BOOT & HOME ---
void drawBootScreen();
void drawHomeScreen(int battery, int holdProgress);

// --- TESTER SCREENS ---
void drawTestingScreen(int progress);
void drawComponent(int id, const char* name, const char* val, const char* extra, const char* pins);
void drawErrorScreen(const char* message);

// --- MENU & NAVIGATION ---
void drawMenu(int index, int battery);
void drawSettings(int index, bool flip, bool invert, bool bright);
void drawCalibrationMenu(int index);
void drawConfigMenu(int index, int startMode, bool sound);

// --- TOOL SCREENS ---
void drawDHT(float temp, int hum, int battery);
void drawIR(const char* code, const char* protocol, int bits, int battery);
void drawTempSensor(float current, float min, float max, int battery);
void drawFreqCounter(long frequency, int battery);
void drawFuncGen(long freq, int waveType, int duty, int battery, int editMode);

#endif