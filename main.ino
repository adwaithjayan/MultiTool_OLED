#include <Arduino.h>   // MUST be first to define uint16_t, etc.
#include <Wire.h>

// --- IRremote OPTIMIZATION ---
// These MUST come after Arduino.h but BEFORE IRremote.hpp
#define DECODE_NEC
#define EXCLUDE_UNIVERSAL_PROTOCOLS
#define EXCLUDE_EXOTIC_PROTOCOLS

#include <IRremote.hpp> 
#include <U8g2lib.h>
#include "UI.h"

#define CLK_PIN 2
#define DT_PIN  3
#define SW_PIN  4
#define BUZZER_PIN 6
#define IR_RECEIVE_PIN 11

U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

enum DeviceState : byte { STATE_HOME, STATE_TESTING, STATE_RESULT, STATE_ERROR, STATE_MENU, STATE_DHT11, STATE_IR, STATE_SETTINGS, STATE_TEMP, STATE_FREQ, STATE_FUNC_GEN };
DeviceState currentState = STATE_HOME; 

// Navigation and Button
int menuIndex = 0;
int lastClk = HIGH;
unsigned long pressStartTime = 0;
bool buttonActive = false;
const int HOLD_TIME = 1000; 

// Tester Logic Variables
unsigned long testStartTime = 0;
int detectedComponentID = -1;
const int TEST_DURATION = 1500;

// Wave Gen Variables
int genEditMode = 0; 
long genFreq = 1000;
int waveType = 0;    
int dutyCycle = 50;

// IR Variables
String irHexData = "0x0000";
String irProtocol = "NONE";
int irBits = 0;

void playBeep(int d) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(d); 
  digitalWrite(BUZZER_PIN, LOW);
}

void setup() {
  pinMode(CLK_PIN, INPUT);
  pinMode(DT_PIN, INPUT);
  pinMode(SW_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  
  u8g2.begin();
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  drawBootScreen(); 
}

void loop() {
  int btnState = digitalRead(SW_PIN);
  int currentClk = digitalRead(CLK_PIN);
  int holdProgress = 0;

  // --- 1. BUTTON INPUT & STATE TRANSITIONS ---
  if (btnState == LOW) {
    if (!buttonActive) { pressStartTime = millis(); buttonActive = true; }
    unsigned long dur = millis() - pressStartTime;
    
    if (currentState == STATE_HOME || currentState == STATE_FUNC_GEN) {
      holdProgress = map(dur, 0, HOLD_TIME, 0, 100);
      if (dur > HOLD_TIME) { 
        playBeep(100); currentState = STATE_MENU;
        buttonActive = false; pressStartTime = 0;
        while(digitalRead(SW_PIN) == LOW); 
      }
    }
  } else if (buttonActive) { 
    unsigned long dur = millis() - pressStartTime;
    if (dur > 50) { 
      if (currentState == STATE_HOME) {
        playBeep(50); currentState = STATE_TESTING;
        testStartTime = millis();
      } else if (currentState == STATE_RESULT || currentState == STATE_ERROR) {
        playBeep(30); currentState = STATE_HOME;
      } else if (currentState == STATE_MENU) {
        playBeep(50);
        switch(menuIndex) {
          case 0: currentState = STATE_HOME; break;
          case 1: currentState = STATE_DHT11; break;
          case 2: currentState = STATE_IR; break;
          case 3: currentState = STATE_TEMP; break;
          case 4: currentState = STATE_FREQ; break;
          case 5: currentState = STATE_FUNC_GEN; genEditMode = 0; break;
          case 6: currentState = STATE_SETTINGS; break;
        }
      } else if (currentState == STATE_FUNC_GEN) {
        playBeep(30);
        genEditMode++; if (genEditMode > 2) genEditMode = 0;
      } else {
        currentState = STATE_MENU;
      }
    }
    buttonActive = false; pressStartTime = 0;
  }

  // --- 2. ENCODER ROTATION ---
  if (currentClk != lastClk && currentClk == LOW) {
    int dir = (digitalRead(DT_PIN) != currentClk) ? 1 : -1;
    if (currentState == STATE_MENU) {
      menuIndex += dir;
      if (menuIndex > 6) menuIndex = 0; if (menuIndex < 0) menuIndex = 6;
      playBeep(5);
    } 
    else if (currentState == STATE_FUNC_GEN) {
      playBeep(5);
      if (genEditMode == 0) genFreq = constrain(genFreq + (dir * 100), 10, 20000);
      else if (genEditMode == 1) { waveType = (waveType + dir) % 3; if (waveType < 0) waveType = 2; }
      else if (genEditMode == 2) dutyCycle = constrain(dutyCycle + (dir * 5), 5, 95);
    }
  }
  lastClk = currentClk;

  // --- 3. IR SENSOR LOGIC ---
  if (currentState == STATE_IR) {
    if (IrReceiver.decode()) {
        playBeep(20);
        irHexData = "0x" + String(IrReceiver.decodedIRData.decodedRawData, HEX);
        irHexData.toUpperCase();
        irProtocol = String(IrReceiver.getProtocolString());
        irBits = IrReceiver.decodedIRData.numberOfBits;
        IrReceiver.resume(); 
    }
  }

  // --- 4. TESTER LOGIC ---
  if (currentState == STATE_TESTING) {
    if (millis() - testStartTime > TEST_DURATION) {
      detectedComponentID = random(0, 9); 
      currentState = STATE_RESULT;
      playBeep(60);
    }
  }

  // --- 5. REFRESH DISPLAY ---
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tr);
    switch (currentState) {
      case STATE_HOME:     drawHomeScreen(85, holdProgress); break;
      case STATE_MENU:     drawMenu(menuIndex, 85); break;
      case STATE_TESTING:  
        {
          int p = map(millis() - testStartTime, 0, TEST_DURATION, 0, 100);
          drawTestingScreen(p > 100 ? 100 : p); 
        }
        break;
      case STATE_RESULT:   drawComponent(detectedComponentID, "NPN BJT", "hFE: 250", "Vf: 0.6V", "1=E 2=B 3=C"); break;
      case STATE_DHT11:    drawDHT(24.5, 65, 85); break;
      case STATE_IR:       drawIR(irHexData.c_str(), irProtocol.c_str(), irBits, 85); break;
      case STATE_TEMP:     drawTempSensor(24.5, 20.0, 30.0, 85); break;
      case STATE_FREQ:     drawFreqCounter(1000, 85); break;
      case STATE_FUNC_GEN: drawFuncGen(genFreq, waveType, dutyCycle, 85, genEditMode); break;
      case STATE_SETTINGS: drawSettings(0, false, false, true); break;
      case STATE_ERROR:    drawErrorScreen("No Component"); break;
    }
    if (currentState == STATE_FUNC_GEN && holdProgress > 0) {
      u8g2.drawBox(0, 62, map(holdProgress, 0, 100, 0, 128), 2);
    }
  } while (u8g2.nextPage());
}