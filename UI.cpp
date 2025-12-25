#include <U8g2lib.h>
#include "UI.h"
#include "Drawings.h"

extern U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2;

void drawStatusBar(int battery, const char* title) {
  u8g2.setFont(u8g2_font_6x10_tf); // Use ONE font everywhere
  u8g2.setDrawColor(1);
  u8g2.drawBox(0, 0, 128, 12);
  u8g2.setDrawColor(0);
  u8g2.drawStr(4, 10, title);
  u8g2.setDrawColor(1);
}

void drawDHT(float temp, int hum, int battery) {
  drawStatusBar(battery, "DHT11");
  u8g2.setCursor(10, 30);
  u8g2.print(F("T: ")); u8g2.print(temp, 1); u8g2.print(F("C"));
  u8g2.setCursor(10, 50);
  u8g2.print(F("H: ")); u8g2.print(hum); u8g2.print(F("%"));
}

void drawMenu(int selected, int battery) {
  drawStatusBar(battery, "MENU");
  const char* items[] = { "Tester", "DHT11", "IR Receiver", "Temp Sensor", "Freq Count", "Wave Gen", "Settings" };
  for (int i = 0; i < 4; i++) {
    int idx = (selected >= 4) ? (selected - 3 + i) : i;
    if (idx > 6) break;
    int yPos = 26 + (i * 12);
    if (idx == selected) u8g2.drawStr(2, yPos, ">");
    u8g2.drawStr(12, yPos, items[idx]);
  }
}


void drawIR(const char* hexCode, const char* protocol, int bits, int battery) {
  drawStatusBar(battery, "IR ANALYZER");

  u8g2.setFont(u8g2_font_6x10_tr);  // Standard font

  // Label for Protocol
  u8g2.drawStr(5, 25, "PROT:");
  u8g2.setCursor(40, 25);
  u8g2.print(protocol);  // Shows NEC, SONY, etc.

  // Label for Bit Length
  u8g2.drawStr(5, 38, "BITS:");
  u8g2.setCursor(40, 38);
  u8g2.print(bits);

  // Label for Data (The Hex Value)
  u8g2.drawStr(5, 52, "DATA:");
  u8g2.setCursor(40, 52);
  u8g2.print(hexCode);  // Shows the actual command like 0xFF30CF

  // Footer Hint
  u8g2.setFont(u8g2_font_5x7_tr);
  u8g2.drawStr(10, 63, "Click button to exit");
}
void drawTempSensor(float current, float min, float max, int battery) {
  drawStatusBar(battery, "TEMP SENSOR");
  u8g2.setCursor(30, 40);
  u8g2.print(current, 1);
  u8g2.print(F(" C"));
  u8g2.setCursor(10, 60);
  u8g2.print(F("Min:"));
  u8g2.print(min, 1);
  u8g2.setCursor(70, 60);
  u8g2.print(F("Max:"));
  u8g2.print(max, 1);
}

void drawFreqCounter(long frequency, int battery) {
  drawStatusBar(battery, "FREQ COUNTER");
  u8g2.setCursor(20, 45);
  u8g2.print(frequency);
  u8g2.print(F(" Hz"));
}


void drawHomeScreen(int battery, int hold) {
  drawStatusBar(battery, "NANOLAB");
  if (hold > 0) {
    u8g2.drawStr(20, 45, "Loading...");
    u8g2.drawBox(0, 60, map(hold, 0, 100, 0, 128), 3);
  } else {
    u8g2.drawStr(25, 45, "Click to Start");
  }
}

void drawTestingScreen(int progress) {
  u8g2.drawStr(30, 30, "TESTING...");
  u8g2.drawFrame(14, 45, 100, 10);
  u8g2.drawBox(16, 47, map(progress, 0, 100, 0, 96), 6);
}

void drawComponent(int id, const char* name, const char* val1, const char* val2, const char* pins) {
  if (id == 0) renderNPN(5, 18);
  else renderResistor(5, 18);
  u8g2.drawStr(45, 25, name);
  u8g2.drawStr(45, 40, val1);
  u8g2.drawStr(5, 60, pins);
}

void drawFuncGen(long freq, int type, int duty, int battery, int mode) {
  drawStatusBar(battery, "WAVE GENERATOR");

  // 1. Waveform Selection Section
  u8g2.drawStr(10, 28, "WAVE:");
  if (mode == 1) u8g2.drawStr(2, 28, ">");  // Selection Indicator
  u8g2.setCursor(50, 28);
  if (type == 0) u8g2.print(F("SINE"));
  else if (type == 1) u8g2.print(F("SQUARE"));
  else u8g2.print(F("TRIANGLE"));

  // Visual representation of wave (calls Drawings.cpp)
  renderWaveform(100, 18, type);

  // 2. Frequency Selection Section
  u8g2.drawStr(10, 44, "FREQ:");
  if (mode == 0) u8g2.drawStr(2, 44, ">");
  u8g2.setCursor(50, 44);
  u8g2.print(freq);
  u8g2.print(F(" Hz"));

  // 3. Duty Cycle Selection Section
  u8g2.drawStr(10, 60, "DUTY:");
  if (mode == 2) u8g2.drawStr(2, 60, ">");
  u8g2.setCursor(50, 60);
  u8g2.print(duty);
  u8g2.print(F(" %"));

  u8g2.drawHLine(0, 14, 128);
}

void drawErrorScreen(const char* msg) {
  u8g2.drawStr(20, 40, msg);
}
void drawSettings(int i, bool f, bool inv, bool b) {
  drawStatusBar(100, "SETTINGS");
  u8g2.drawStr(10, 35, "Back to Menu");
}
void drawBootScreen() {
  for (int i = 0; i <= 100; i += 5) {
    u8g2.firstPage();
    do {
      // Draw Title
      u8g2.setFont(u8g2_font_6x12_tr); // Use a smaller font to save memory
      u8g2.drawStr(35, 25, "NANOLAB");
      
      u8g2.setFont(u8g2_font_5x7_tr);
      u8g2.drawStr(40, 35, "SYSTEM V1.2");
      
      // Progress Bar Outline
      u8g2.drawFrame(14, 45, 100, 6);
      // Filling Progress Bar
      u8g2.drawBox(16, 47, map(i, 0, 100, 0, 96), 2);
      
    } while (u8g2.nextPage());
    delay(30); 
  }
  delay(300); // Brief pause before entering home screen
}