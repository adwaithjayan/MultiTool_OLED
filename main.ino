#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "UI.h"

// --- WIRING SETTINGS ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 
#define SCREEN_ADDRESS 0x3C 

// Pins
#define CLK_PIN 2
#define DT_PIN  3
#define SW_PIN  4
#define BUZZER_PIN 6

// Objects
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- STATE DEFINITIONS ---
enum DeviceState {
  STATE_HOME, STATE_TESTING, STATE_RESULT, STATE_ERROR, 
  STATE_MENU, STATE_DHT11, STATE_IR, STATE_TEMP, 
  STATE_FREQ, STATE_FUNC_GEN, STATE_SETTINGS, 
  STATE_CALIBRATION, STATE_CONFIG 
};

DeviceState currentState = STATE_HOME; 
int menuIndex = 0;
int lastMenuIndex = -1;
float simulatedBattery = 59.0; 

// --- SLEEP & SOUND ---
unsigned long lastActivityTime = 0;
const unsigned long SLEEP_TIMEOUT = 10000; // 10 Seconds
bool isAsleep = false;
bool configSound = true; // Default ON


// --- SETTINGS ---
bool settingFlip = false;
bool settingInvert = false;
bool settingHighBright = true;
int settingsIndex = 0; 
int configStartMode = 0; 
int calibIndex = 0;      
int configIndex = 0;     

// --- TESTER DATA ---
int detectedComponentID = -1; 
unsigned long testStartTime = 0;
const int TEST_DURATION = 1500; 

// --- DUMMY DATA ---
float minTempRec = 100.0; 
float maxTempRec = -100.0;
float dummyTemp = 24.5;
int dummyHum = 65;

// Inputs
int lastClk = HIGH;
unsigned long lastButtonPress = 0;
unsigned long lastUpdate = 0; 
unsigned long pressStartTime = 0;
const int HOLD_TIME_REQ = 2000; 

// --- HELPER FUNCTIONS ---

void playBeep(int duration) {
  if (configSound) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(duration); 
    digitalWrite(BUZZER_PIN, LOW);
  }
}
void updateActivity() {
  lastActivityTime = millis();
}

void goToSleep() {
  isAsleep = true;
  display.ssd1306_command(SSD1306_DISPLAYOFF); 
  if (configSound) {
    // Descending chirp effect
    playBeep(30); delay(30); playBeep(20); delay(20); playBeep(10);
  }
  digitalWrite(BUZZER_PIN, LOW); 
}

void wakeUp() {
  isAsleep = false;
  display.ssd1306_command(SSD1306_DISPLAYON); 
  updateActivity();
  if (configSound) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(50);
    digitalWrite(BUZZER_PIN, LOW);
    delay(50);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(50);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void setup() {
  pinMode(CLK_PIN, INPUT);
  pinMode(DT_PIN, INPUT);
  pinMode(SW_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
lastActivityTime = millis();
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for(;;); 
  }
  
  drawBootScreen();
  updateActivity();
  currentState = STATE_HOME;
}

void loop() {
  int btnState = digitalRead(SW_PIN);

  // 1. WAKE UP LOGIC
  if (isAsleep) {
    if (btnState == LOW) {
      delay(50);
      while(digitalRead(SW_PIN) == LOW);
      wakeUp();
    }
    return;
  }

  // 2. AUTO SLEEP TIMER
  if (millis() - lastActivityTime > SLEEP_TIMEOUT) {
    goToSleep();
    return;
  }

  // 3. GLOBAL BUTTON LOGIC (Home Screen)
  int holdProgress = 0; 
  if (currentState == STATE_HOME) {
      if (btnState == LOW) {
          updateActivity();
          if (pressStartTime == 0) {
              delay(20); 
              if (digitalRead(SW_PIN) == LOW) pressStartTime = millis();
          }
          if (pressStartTime != 0) {
              unsigned long duration = millis() - pressStartTime;
              holdProgress = map(duration, 0, HOLD_TIME_REQ, 0, 100);
              if (holdProgress > 100) holdProgress = 100;
              if (duration > HOLD_TIME_REQ) {
                  playBeep(100);
                  currentState = STATE_MENU;
                  lastMenuIndex = -1;
                  pressStartTime = 0; 
                  while(digitalRead(SW_PIN) == LOW); 
                  return; 
              }
          }
      } 
      else if (btnState == HIGH && pressStartTime != 0) {
          long duration = millis() - pressStartTime;
          pressStartTime = 0; 
          if (duration > 50 && duration < HOLD_TIME_REQ) {
              playBeep(50);
              currentState = STATE_TESTING;
              testStartTime = millis();
          }
      }
  }

  // 4. STATE MACHINE
  switch (currentState) {
    
    case STATE_HOME:
      if (pressStartTime != 0 || millis() - lastUpdate > 500) { 
        drawHomeScreen((int)simulatedBattery, holdProgress);
        lastUpdate = millis();
      }
      break;

    case STATE_TESTING:
      {
        unsigned long elapsed = millis() - testStartTime;
        int progress = map(elapsed, 0, TEST_DURATION, 0, 100);
        drawTestingScreen(progress > 100 ? 100 : progress);
        if (elapsed > TEST_DURATION) {
       
            int randResult = random(0, 9); 
            if (randResult > 8) {
        // SAD BEEP: One long, low-pitch style sound (or just one long beep)
        playBeep(400); 
        currentState = STATE_ERROR; 
    } else {
        // HAPPY BEEP: Two quick chirps
        playBeep(50); delay(50); playBeep(50);
        detectedComponentID = randResult;
        currentState = STATE_RESULT; 
    }
            detectedComponentID = randResult;
            currentState = (random(0,10) > 8) ? STATE_ERROR : STATE_RESULT;
            testStartTime = millis();
        }
      }
      break;

    case STATE_RESULT:
      if (millis() - lastUpdate > 100) {
         if (detectedComponentID == 0)      drawComponent(0, "NPN BJT",    "hFE: 250",  "Vf: 0.68V", "1=E 2=B 3=C");
         else if (detectedComponentID == 1) drawComponent(1, "PNP BJT",    "hFE: 180",  "Vf: 0.65V", "1=E 2=B 3=C");
         else if (detectedComponentID == 2) drawComponent(2, "N-MOSFET",   "Vt: 3.0V",  "C: 1nF",    "1=G 2=D 3=S");
         else if (detectedComponentID == 3) drawComponent(3, "P-MOSFET",   "Vt: 2.8V",  "C: 1nF",    "1=G 2=D 3=S");
         else if (detectedComponentID == 4) drawComponent(4, "Resistor",   "220 Ohm",   "",          "1-3");
         else if (detectedComponentID == 5) drawComponent(5, "Ceramic Cap","100 nF",    "",          "1-3");
         else if (detectedComponentID == 6) drawComponent(6, "Elec. Cap",  "47 uF",     "ESR:0.5",   "1=+ 3=-");
         else if (detectedComponentID == 7) drawComponent(7, "Diode",      "Vf: 0.6V",  "Ir:5uA",    "1-A 2-K");
         else if (detectedComponentID == 8) drawComponent(8, "Inductor",   "10 mH",     "R: 2.1",    "1-2");
         lastUpdate = millis();
      }
      if (digitalRead(SW_PIN) == LOW) {
          playBeep(50); updateActivity();
          delay(200); currentState = STATE_HOME;
      }
      break;

    case STATE_ERROR:
      drawErrorScreen("No Component!");
      if (millis() - testStartTime > 2000) currentState = STATE_HOME;
      break;

    case STATE_MENU:
      {
          int newClk = digitalRead(CLK_PIN);
          if (newClk != lastClk && newClk == LOW) {
            updateActivity();
            playBeep(5);
            if (digitalRead(DT_PIN) != newClk) { menuIndex++; if(menuIndex > 6) menuIndex=0; }
            else { menuIndex--; if(menuIndex < 0) menuIndex=6; }
          }
          lastClk = newClk;
          if (menuIndex != lastMenuIndex) { drawMenu(menuIndex, (int)simulatedBattery); lastMenuIndex = menuIndex; }

          if (digitalRead(SW_PIN) == LOW && millis() - lastButtonPress > 200) {
            playBeep(50); updateActivity();
            lastButtonPress = millis();
            switch (menuIndex) {
                case 0: currentState = STATE_HOME; break;
                case 1: currentState = STATE_DHT11; break;
                case 2: currentState = STATE_IR; break;
                case 3: currentState = STATE_TEMP; break;
                case 4: currentState = STATE_FREQ; break;
                case 5: currentState = STATE_FUNC_GEN; break;
                case 6: currentState = STATE_SETTINGS; break;
            }
            display.clearDisplay();
          }
      }
      break;

    case STATE_SETTINGS:
      {
        int newClk = digitalRead(CLK_PIN);
        if (newClk != lastClk && newClk == LOW) {
           updateActivity();
           playBeep(5);
           if (digitalRead(DT_PIN) != newClk) { settingsIndex++; if(settingsIndex > 5) settingsIndex = 0; }
           else { settingsIndex--; if(settingsIndex < 0) settingsIndex = 5; }
        }
        lastClk = newClk;
        if (digitalRead(SW_PIN) == LOW && millis() - lastButtonPress > 300) {
            playBeep(50); updateActivity();
            lastButtonPress = millis();
            if (settingsIndex == 0) { settingFlip = !settingFlip; display.setRotation(settingFlip ? 2 : 0); }
            else if (settingsIndex == 1) { settingInvert = !settingInvert; display.invertDisplay(settingInvert); }
            else if (settingsIndex == 2) { settingHighBright = !settingHighBright; display.dim(!settingHighBright); }
            else if (settingsIndex == 3) { currentState = STATE_CALIBRATION; calibIndex = 0; }
            else if (settingsIndex == 4) { currentState = STATE_CONFIG; configIndex = 0; }
            else if (settingsIndex == 5) { currentState = STATE_MENU; lastMenuIndex = -1; }
        }
        if (millis() - lastUpdate > 100) { drawSettings(settingsIndex, settingFlip, settingInvert, settingHighBright); lastUpdate = millis(); }
      }
      break;

    case STATE_CALIBRATION:
      {
        int newClk = digitalRead(CLK_PIN);
        if (newClk != lastClk && newClk == LOW) {
          playBeep(5);
           updateActivity();
           if (digitalRead(DT_PIN) != newClk) { calibIndex++; if(calibIndex > 3) calibIndex = 0; }
           else { calibIndex--; if(calibIndex < 0) calibIndex = 3; }
        }
        lastClk = newClk;
        if (digitalRead(SW_PIN) == LOW && millis() - lastButtonPress > 300) {
            playBeep(50); updateActivity();
            lastButtonPress = millis();
            if (calibIndex == 3) currentState = STATE_SETTINGS;
            else { display.clearDisplay(); display.setCursor(10,30); display.print(F("Calibrating...")); display.display(); delay(1000); }
        }
        if (millis() - lastUpdate > 100) { drawCalibrationMenu(calibIndex); lastUpdate = millis(); }
      }
      break;

    case STATE_CONFIG:
      {
        int newClk = digitalRead(CLK_PIN);
        if (newClk != lastClk && newClk == LOW) {
          playBeep(5);
           updateActivity();
           if (digitalRead(DT_PIN) != newClk) { configIndex++; if(configIndex > 2) configIndex = 0; }
           else { configIndex--; if(configIndex < 0) configIndex = 2; }
        }
        lastClk = newClk;
        if (digitalRead(SW_PIN) == LOW && millis() - lastButtonPress > 300) {
            playBeep(50); updateActivity();
            lastButtonPress = millis();
            if (configIndex == 0) { configStartMode = !configStartMode; } 
            else if (configIndex == 1) { configSound = !configSound; }    
            else if (configIndex == 2) { currentState = STATE_SETTINGS; }
        }
        if (millis() - lastUpdate > 100) { drawConfigMenu(configIndex, configStartMode, configSound); lastUpdate = millis(); }
      }
      break;

    case STATE_DHT11:
    case STATE_IR:
    case STATE_TEMP:
    case STATE_FREQ:
      if (digitalRead(SW_PIN) == LOW && millis() - lastButtonPress > 200) {
          playBeep(50); updateActivity();
          currentState = STATE_MENU; lastMenuIndex = -1;
          lastButtonPress = millis();
      }
      if (currentState == STATE_DHT11) drawDHT(dummyTemp, dummyHum, (int)simulatedBattery);
      else if (currentState == STATE_IR) drawIR("0xFFA25D", "NEC", 32, (int)simulatedBattery);
      else if (currentState == STATE_TEMP) drawTempSensor(dummyTemp, minTempRec, maxTempRec, (int)simulatedBattery);
      else if (currentState == STATE_FREQ) {
           static long fCounter = 0;
           fCounter += 100; if(fCounter>20000) fCounter=0;
           drawFreqCounter(fCounter, (int)simulatedBattery);
      }
      break;

    case STATE_FUNC_GEN:
      {
        static long genFreq = 1000; static int waveType = 0; static int editMode = 0; static int dutyCycle = 50;
        if (digitalRead(SW_PIN) == LOW) {
            playBeep(50); updateActivity();
            unsigned long pressStart = millis();
            while(digitalRead(SW_PIN) == LOW); 
            if (millis() - pressStart > 600) { currentState = STATE_MENU; lastMenuIndex = -1; }
            else { editMode++; if (editMode > 2) editMode = 0; }
        }
        int newClk = digitalRead(CLK_PIN);
        if (newClk != lastClk && newClk == LOW) { 
          playBeep(5);
           updateActivity();
           int direction = (digitalRead(DT_PIN) != newClk) ? 1 : -1;
           if (editMode == 0) { genFreq += (direction * 100); if (genFreq < 1) genFreq = 1; } 
           else if (editMode == 1) { waveType = (waveType + direction) % 3; if (waveType < 0) waveType = 2; }
           else { dutyCycle = constrain(dutyCycle + (direction * 5), 0, 100); }
        }
        lastClk = newClk;
        drawFuncGen(genFreq, waveType, dutyCycle, (int)simulatedBattery, editMode);
      }
      break;
  }
}