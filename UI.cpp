#include "UI.h"
#include "Images.h"
#include "Drawings.h" 

extern Adafruit_SSD1306 display;
extern bool configSound; 

const char* menuItems[] = {
  "Components", "DHT11", "IR Test", "Temperature", "Freq. Counter", "Func. Gen", "Settings"
};
const int menuLength = 7;

// --- BITMAPS FOR STATUS BAR ---

// --- HELPER: UNIVERSAL STATUS BAR ---
void drawStatusBar(int batteryPercent, const char* title) {
    // 1. Draw the white header bar
    display.fillRect(0, 0, 128, 14, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    display.setTextSize(1);
    
    // 2. Draw Title
    display.setCursor(4, 3);
    display.print(title);

    // 3. Draw Sound Icon (Only if it exists in Images.h)
    // We use a safe check here
    if (configSound) {
        display.drawBitmap(82, 3, icon_speaker_bits, 10, 8, SSD1306_BLACK);
    } else {
        display.drawBitmap(82, 3, icon_speaker_bits, 10, 8, SSD1306_BLACK);
        display.drawBitmap(93, 4, icon_mute_bits, 7, 7, SSD1306_BLACK); 
    }

    // 4. Draw Battery (Safe Map)
    int safeBattery = constrain(batteryPercent, 0, 100);
    display.drawRect(106, 3, 16, 8, SSD1306_BLACK); 
    display.fillRect(122, 5, 2, 4, SSD1306_BLACK);  
    int barWidth = map(safeBattery, 0, 100, 0, 12);
    display.fillRect(108, 5, barWidth, 4, SSD1306_BLACK); 
}

// --- SCREEN 1: MENU ---
void drawMenu(int selectedIndex, int batteryPercent) {
    display.clearDisplay();
    drawStatusBar(batteryPercent, "Menu");

    int startItem = 0;
    if (selectedIndex >= 4) {
        startItem = selectedIndex - 3;
    }

    int yStart = 17;
    int rowHeight = 12;
    display.setTextColor(SSD1306_WHITE);

    for (int i = 0; i < 4; i++) {
        int itemIndex = startItem + i; 
        if (itemIndex >= menuLength) break;
        int yPos = yStart + (i * rowHeight);

        if (itemIndex == selectedIndex) {
            display.setCursor(2, yPos);
            display.print(F(">"));
        }
        display.setCursor(12, yPos);
        display.print(menuItems[itemIndex]);
    }

    display.drawLine(127, 15, 127, 63, SSD1306_WHITE); 
    int scrollY = map(selectedIndex, 0, menuLength-1, 15, 55);
    display.fillRect(125, scrollY, 3, 8, SSD1306_WHITE); 

    display.display();
}

// --- SCREEN 2: DHT11 ---
void drawDHT(float temp, int hum, int batteryPercent) {
    display.clearDisplay();
    drawStatusBar(batteryPercent, "DHT11");

    display.drawBitmap(20, 20, image_weather_temperature_bits, 16, 16, SSD1306_WHITE);
    display.drawBitmap(92, 20, image_weather_humidity_bits, 11, 16, SSD1306_WHITE);
    display.drawLine(69, 18, 69, 57, SSD1306_WHITE);

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(6, 42);
    display.print(temp, 1);
    display.setTextSize(1);
    display.setCursor(56, 48);
    display.print(F("C"));

    display.setTextSize(2);
    display.setCursor(84, 42);
    display.print(hum);
    display.setTextSize(1);
    display.setCursor(110, 48);
    display.print(F("%"));

    display.display();
}

// --- SCREEN 3: COMPONENT TESTER ---
void drawComponent(int compID, const char* name, const char* val1, const char* val2, const char* pinout) {
    display.clearDisplay();
    int x = 0; int y = 4; 

    switch (compID) {
        case 0: renderNPN(x, y); break;
        case 1: renderPNP(x, y); break;
        case 2: renderNMOS(x, y); break;
        case 3: renderPMOS(x, y); break;
        case 4: renderResistor(x, y); break;
        case 5: renderCeramicCap(x, y); break;
        case 6: renderPolarizedCap(x, y); break;
        case 7: renderDiode(x, y); break;
        case 8: renderInductor(x, y); break;
        default: display.drawRect(x, y, 32, 32, SSD1306_WHITE); break;
    }

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(41, 2);
    display.print(name); 
    display.setCursor(41, 18);
    display.print(val1);
    display.setCursor(41, 31);
    display.print(val2);

    if (pinout && pinout[0] != '\0') {
        display.setCursor(10, 47);
        display.print(pinout);
    }
    display.display();
}

// --- SCREEN 4: TEMPERATURE ---
void drawTempSensor(float currentTemp, float minTemp, float maxTemp, int batteryPercent) {
    display.clearDisplay();
    drawStatusBar(batteryPercent, "Temp Sensor");

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(3);
    display.setCursor(21, 23);
    display.print(currentTemp, 1);
    display.setTextSize(2);
    display.setCursor(98, 30);
    display.print(F("C"));

    display.drawLine(7, 48, 118, 48, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(7, 52);
    display.print(F("Min"));
    display.setCursor(28, 52);
    display.print(minTemp, 1);
    display.setCursor(75, 52);
    display.print(F("Max"));
    display.setCursor(96, 52);
    display.print(maxTemp, 1);

    display.display();
}

// --- SCREEN 5: IR DECODER ---
void drawIR(const char* hexCode, const char* protocol, int bits, int batteryPercent) {
    display.clearDisplay();
    drawStatusBar(batteryPercent, "IR Decoder");

    display.drawBitmap(60, 3, image_wifi_bits, 10, 8, SSD1306_BLACK);
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(39, 16);
    display.print(F("HEX CODE"));

    display.setTextSize(2);
    display.setCursor(16, 25);
    if (hexCode && hexCode[0] != '\0') {
       display.print(hexCode);
    } else {
       display.setTextSize(1);
       display.print(F("Waiting..."));
    }

    display.setTextSize(1);
    display.setCursor(5, 49);
    display.print(F("Type: "));
    display.print(protocol);
    display.setCursor(75, 49);
    display.print(F("Bits: "));
    display.print(bits);

    display.display();
}

// --- SCREEN 6: FUNCTION GENERATOR ---
void drawFuncGen(long frequency, int waveType, int dutyCycle, int batteryPercent, int selectionMode) {
    display.clearDisplay();
    drawStatusBar(batteryPercent, "Func Gen");

    renderWaveform(10, 25, waveType);
    display.setTextColor(SSD1306_WHITE);
    if (selectionMode == 1) {
        display.setCursor(2, 30);
        display.print(F(">"));
    }

    display.setTextSize(2);
    int numX = 45; int numY = 25;
    display.setCursor(numX, numY);
    display.print(frequency);
    if (selectionMode == 0) {
        display.setCursor(numX - 12, numY);
        display.print(F(">"));
    }

    display.setTextSize(1);
    display.setCursor(numX + (String(frequency).length() * 12) + 4, numY + 7);
    display.print(F("Hz"));

    display.setCursor(45, 48);
    display.print(F("Duty: "));
    display.print(dutyCycle); 
    display.print(F("%"));
    if (selectionMode == 2) {
        display.setCursor(35, 48);
        display.print(F(">"));
    }
    display.display();
}

// --- SCREEN 7: FREQUENCY COUNTER ---
void drawFreqCounter(long frequency, int batteryPercent) {
    display.clearDisplay();
    drawStatusBar(batteryPercent, "Freq Counter");

    display.setTextColor(SSD1306_WHITE);
    float displayVal = frequency;
    const char* unit = "Hz";
    if (frequency >= 1000000) { displayVal = frequency / 1000000.0; unit = "MHz"; }
    else if (frequency >= 1000) { displayVal = frequency / 1000.0; unit = "kHz"; }

    display.setTextSize(2);
    display.setCursor(10, 25);
    display.print(displayVal, (frequency < 1000) ? 0 : 2); 
    display.setTextSize(1);
    display.setCursor(100, 32);
    display.print(unit);

    display.drawLine(0, 45, 128, 45, SSD1306_WHITE); 
    display.setCursor(5, 52);
    display.print(F("Period: "));
    if (frequency > 0) {
        display.print(1000.0 / frequency, 3);
        display.print(F(" ms"));
    } else { display.print(F("---")); }

    if (frequency > 0 && (millis() / 500) % 2 == 0) display.fillCircle(118, 55, 4, SSD1306_WHITE); 
    else display.drawCircle(118, 55, 4, SSD1306_WHITE); 

    display.display();
}

// --- SCREEN 8: BOOT SCREEN ---
void drawBootScreen() {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(20, 15);
    display.print(F("NANOLAB"));
    display.setTextSize(1);
    display.setCursor(35, 35);
    display.print(F("v1.0 Pro"));
    display.display();
    delay(800); 

    for (int i = 0; i < 128; i+=4) {
        display.clearDisplay();
        display.setTextSize(2);
        display.setCursor(20, 15);
        display.print(F("NANOLAB"));
        display.setTextSize(1);
        display.setCursor(35, 35);
        display.print(F("v1.0 Pro"));
        display.drawRect(14, 50, 100, 6, SSD1306_WHITE);
        display.fillRect(16, 52, map(i, 0, 128, 0, 96), 2, SSD1306_WHITE);
        display.display();
        delay(10); 
    }
}

// --- SCREEN 9: HOME ---
void drawHomeScreen(int batteryPercent, int holdProgress) {
    display.clearDisplay();
    drawStatusBar(batteryPercent, "Ready");

    display.drawRect(40, 25, 48, 24, SSD1306_WHITE);
    display.drawLine(40, 37, 88, 37, SSD1306_WHITE);
    display.fillRect(44, 25, 4, 6, SSD1306_WHITE);   
    display.fillRect(44, 43, 4, 6, SSD1306_WHITE);   
    display.drawLine(88, 30, 95, 25, SSD1306_WHITE); 
    display.fillCircle(95, 25, 2, SSD1306_WHITE);

    display.setTextColor(SSD1306_WHITE);
    if (holdProgress > 0) {
        display.setCursor(20, 54);
        display.print(F("Hold for Menu..."));
        display.fillRect(0, 62, map(holdProgress, 0, 100, 0, 128), 2, SSD1306_WHITE);
    } else {
        display.setCursor(20, 54); 
        display.print(F("Press to Start"));
    }
    display.display();
}

// --- SCREEN 10: TESTING ---
void drawTestingScreen(int progress) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(10, 20);
    display.print(F("Testing..."));
    display.drawRect(14, 45, 100, 8, SSD1306_WHITE);
    display.fillRect(16, 47, map(progress, 0, 100, 0, 96), 4, SSD1306_WHITE);
    display.display();
}

// --- SCREEN 11: ERROR ---
void drawErrorScreen(const char* msg) {
    display.clearDisplay();
    display.drawLine(50, 10, 78, 38, SSD1306_WHITE);
    display.drawLine(78, 10, 50, 38, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(25, 45);
    display.print(msg);
    display.display();
}

// --- SCREEN 12: SETTINGS ---
void drawSettings(int selectedIndex, bool isFlipped, bool isInverted, bool isHighBrightness) {
    display.clearDisplay();
    drawStatusBar(95, "Settings");

    const int totalItems = 6; 
    int yStart = 18;
    for (int i = 0; i < 3; i++) {
        int idx = (selectedIndex < 3) ? i : (selectedIndex - 2 + i);
        if (idx >= totalItems) break;
        int yPos = yStart + (i * 15);
        display.setCursor(idx == selectedIndex ? 2 : 10, yPos);
        if (idx == selectedIndex) display.print(F(">"));
        switch (idx) {
            case 0: display.print(F("Flip Scrn: ")); display.print(isFlipped ? F("[ON]") : F("[OFF]")); break;
            case 1: display.print(F("Invert UI: ")); display.print(isInverted ? F("[ON]") : F("[OFF]")); break;
            case 2: display.print(F("Bright:   ")); display.print(isHighBrightness ? F("[HI]") : F("[LO]")); break;
            case 3: display.print(F("Calibration >")); break;
            case 4: display.print(F("Sys Config  >")); break;
            case 5: display.print(F("Back to Menu")); break;
        }
    }
    display.display();
}

// --- SCREEN 13 & 14 (Calibration & Config) ---
void drawCalibrationMenu(int selectedIndex) {
    display.clearDisplay();
    drawStatusBar(95, "Calibration");
    const char* items[] = {"Calib: Freq", "Calib: Cap", "Calib: Volt", "Back"};
    for(int i=0; i<4; i++) {
        display.setCursor(i == selectedIndex ? 2 : 10, 20 + (i*12));
        if(i == selectedIndex) display.print(F(">"));
        display.print(items[i]);
    }
    display.display();
}

void drawConfigMenu(int selectedIndex, int startMode, bool soundEnabled) {
    display.clearDisplay();
    drawStatusBar(95, "Sys Config");
    int y = 20;
    display.setCursor(selectedIndex == 0 ? 2 : 10, y); if(selectedIndex == 0) display.print(F(">"));
    display.print(F("Start: ")); display.print(startMode==0 ? F("[Home]") : F("[Menu]"));
    display.setCursor(selectedIndex == 1 ? 2 : 10, y+12); if(selectedIndex == 1) display.print(F(">"));
    display.print(F("Sound: ")); display.print(soundEnabled ? F("[ON]") : F("[OFF]"));
    display.setCursor(selectedIndex == 2 ? 2 : 10, y+24); if(selectedIndex == 2) display.print(F(">"));
    display.print(F("Back"));
    display.display();
}