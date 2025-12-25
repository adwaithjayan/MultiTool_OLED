#ifndef UI_H
#define UI_H

#include <Arduino.h>
#include <U8g2lib.h>

extern U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2;

// Header / Status
void drawStatusBar(int battery, const char* title);
void drawBootScreen(); // Ensure this is here

// Main Screens
void drawHomeScreen(int battery, int holdProgress);
void drawMenu(int selected, int battery);
void drawTestingScreen(int progress);
void drawErrorScreen(const char* msg);

// Result Screen
void drawComponent(int id, const char* name, const char* v1, const char* v2, const char* pins);

// Tool Screens
void drawDHT(float temp, int hum, int battery);
void drawIR(const char* code, const char* protocol, int bits, int battery);
void drawTempSensor(float current, float min, float max, int battery);
void drawFreqCounter(long frequency, int battery);
void drawSettings(int idx, bool f, bool inv, bool b);

// --- THE FIXED FUNCTION GENERATOR PROTOTYPE ---
void drawFuncGen(long freq, int type, int duty, int battery, int mode);

#endif