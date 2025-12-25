#include "Drawings.h"
#include "Images.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Access the display object defined in the main file
extern Adafruit_SSD1306 display;

void renderNPN(int x, int y) {
    display.fillRect(x+6, y+8, 2, 16, SSD1306_WHITE); // Base
    display.drawLine(x, y+16, x+6, y+16, SSD1306_WHITE); // Pin
    display.drawLine(x+8, y+11, x+20, y+5, SSD1306_WHITE); // Coll
    display.drawLine(x+20, y+5, x+20, y, SSD1306_WHITE);
    display.drawLine(x+8, y+21, x+20, y+27, SSD1306_WHITE); // Emit
    display.drawLine(x+20, y+27, x+20, y+32, SSD1306_WHITE);
    // Arrow Out
    display.drawLine(x+20, y+27, x+14, y+26, SSD1306_WHITE);
    display.drawLine(x+20, y+27, x+17, y+21, SSD1306_WHITE);
    // Labels
    display.setTextSize(1);
    display.setCursor(x, y+6);   display.print(F("B"));
    display.setCursor(x+24, y);  display.print(F("C"));
    display.setCursor(x+24, y+26); display.print(F("E"));
}

void renderPNP(int x, int y) {
    display.fillRect(x+6, y+8, 2, 16, SSD1306_WHITE); 
    display.drawLine(x, y+16, x+6, y+16, SSD1306_WHITE);
    display.drawLine(x+8, y+11, x+20, y+5, SSD1306_WHITE);
    display.drawLine(x+20, y+5, x+20, y, SSD1306_WHITE);
    display.drawLine(x+8, y+21, x+20, y+27, SSD1306_WHITE); 
    display.drawLine(x+20, y+27, x+20, y+32, SSD1306_WHITE);
    // Arrow In
    display.drawLine(x+8, y+21, x+14, y+22, SSD1306_WHITE);
    display.drawLine(x+8, y+21, x+11, y+27, SSD1306_WHITE);
    // Labels
    display.setTextSize(1);
    display.setCursor(x, y+6);   display.print(F("B"));
    display.setCursor(x+24, y);  display.print(F("C"));
    display.setCursor(x+24, y+26); display.print(F("E"));
}

void renderNMOS(int x, int y) {
    display.drawLine(x+8, y+6, x+8, y+26, SSD1306_WHITE);  // Gate
    display.drawLine(x, y+16, x+8, y+16, SSD1306_WHITE);   
    display.drawLine(x+12, y+6,  x+12, y+10, SSD1306_WHITE); // Channel
    display.drawLine(x+12, y+14, x+12, y+18, SSD1306_WHITE); 
    display.drawLine(x+12, y+22, x+12, y+26, SSD1306_WHITE); 
    display.drawLine(x+12, y+6,  x+22, y+6,  SSD1306_WHITE); // Connections
    display.drawLine(x+22, y+6,  x+22, y,    SSD1306_WHITE); 
    display.drawLine(x+12, y+26, x+22, y+26, SSD1306_WHITE); 
    display.drawLine(x+22, y+26, x+22, y+32, SSD1306_WHITE); 
    display.drawLine(x+12, y+16, x+22, y+16, SSD1306_WHITE); // Body
    display.drawLine(x+22, y+16, x+22, y+26, SSD1306_WHITE); 
    // Arrow Left
    display.drawLine(x+12, y+16, x+15, y+13, SSD1306_WHITE);
    display.drawLine(x+12, y+16, x+15, y+19, SSD1306_WHITE);
    // Labels
    display.setTextSize(1);
    display.setCursor(x, y+6);   display.print(F("G"));
    display.setCursor(x+24, y);  display.print(F("D"));
    display.setCursor(x+24, y+26); display.print(F("S"));
}

void renderPMOS(int x, int y) {
    display.drawLine(x+8, y+6, x+8, y+26, SSD1306_WHITE);
    display.drawLine(x, y+16, x+8, y+16, SSD1306_WHITE);
    display.drawLine(x+12, y+6,  x+12, y+10, SSD1306_WHITE);
    display.drawLine(x+12, y+14, x+12, y+18, SSD1306_WHITE);
    display.drawLine(x+12, y+22, x+12, y+26, SSD1306_WHITE);
    display.drawLine(x+12, y+6,  x+22, y+6,  SSD1306_WHITE);
    display.drawLine(x+22, y+6,  x+22, y,    SSD1306_WHITE);
    display.drawLine(x+12, y+26, x+22, y+26, SSD1306_WHITE);
    display.drawLine(x+22, y+26, x+22, y+32, SSD1306_WHITE);
    display.drawLine(x+12, y+16, x+22, y+16, SSD1306_WHITE);
    display.drawLine(x+22, y+16, x+22, y+26, SSD1306_WHITE);
    // Arrow Right
    display.drawLine(x+16, y+16, x+13, y+13, SSD1306_WHITE);
    display.drawLine(x+16, y+16, x+13, y+19, SSD1306_WHITE);
    display.drawLine(x+12, y+16, x+16, y+16, SSD1306_WHITE);
    // Labels
    display.setTextSize(1);
    display.setCursor(x, y+6);   display.print(F("G"));
    display.setCursor(x+24, y);  display.print(F("D"));
    display.setCursor(x+24, y+26); display.print(F("S"));
}

void renderResistor(int x, int y) {
    display.drawLine(x, y+16, x+4, y+16, SSD1306_WHITE); 
    display.drawLine(x+4, y+16, x+8, y+8, SSD1306_WHITE);  
    display.drawLine(x+8, y+8, x+12, y+24, SSD1306_WHITE); 
    display.drawLine(x+12, y+24, x+16, y+8, SSD1306_WHITE); 
    display.drawLine(x+16, y+8, x+20, y+24, SSD1306_WHITE); 
    display.drawLine(x+20, y+24, x+24, y+8, SSD1306_WHITE); 
    display.drawLine(x+24, y+8, x+28, y+16, SSD1306_WHITE); 
    display.drawLine(x+28, y+16, x+32, y+16, SSD1306_WHITE); 
}

void renderCeramicCap(int x, int y) {
    display.drawLine(x, y+16, x+12, y+16, SSD1306_WHITE); 
    display.drawLine(x+12, y+6, x+12, y+26, SSD1306_WHITE); 
    display.drawLine(x+16, y+6, x+16, y+26, SSD1306_WHITE); 
    display.drawLine(x+16, y+16, x+28, y+16, SSD1306_WHITE); 
}

void renderPolarizedCap(int x, int y) {
    display.drawLine(x+10, y+6, x+10, y+26, SSD1306_WHITE); 
    display.drawLine(x, y+16, x+10, y+16, SSD1306_WHITE); 
    display.drawLine(x+14, y+6,  x+17, y+11, SSD1306_WHITE); 
    display.drawLine(x+17, y+11, x+17, y+21, SSD1306_WHITE); 
    display.drawLine(x+17, y+21, x+14, y+26, SSD1306_WHITE); 
    display.drawLine(x+17, y+16, x+32, y+16, SSD1306_WHITE); 
    display.drawLine(x+4, y+8, x+8, y+8, SSD1306_WHITE); // +
    display.drawLine(x+6, y+6, x+6, y+10, SSD1306_WHITE);
}

void renderInductor(int x, int y) {
    display.drawLine(x, y+20, x+4, y+20, SSD1306_WHITE);
    // Arc 1
    display.drawLine(x+4, y+20, x+6, y+12, SSD1306_WHITE);
    display.drawLine(x+6, y+12, x+10, y+12, SSD1306_WHITE);
    display.drawLine(x+10, y+12, x+12, y+20, SSD1306_WHITE);
    // Arc 2
    display.drawLine(x+12, y+20, x+14, y+12, SSD1306_WHITE);
    display.drawLine(x+14, y+12, x+18, y+12, SSD1306_WHITE);
    display.drawLine(x+18, y+12, x+20, y+20, SSD1306_WHITE);
    // Arc 3
    display.drawLine(x+20, y+20, x+22, y+12, SSD1306_WHITE);
    display.drawLine(x+22, y+12, x+26, y+12, SSD1306_WHITE);
    display.drawLine(x+26, y+12, x+28, y+20, SSD1306_WHITE);
    display.drawLine(x+28, y+20, x+32, y+20, SSD1306_WHITE);
}

void renderDiode(int x, int y) {
    display.drawBitmap(x, y, icon_diode, 32, 32, SSD1306_WHITE);
}

// 0=Sine, 1=Square, 2=Triangle
void renderWaveform(int x, int y, int type) {
    // Box frame
    display.drawRect(x, y, 24, 20, SSD1306_WHITE);
    
    int yMid = y + 10;
    
    if (type == 1) { // Square Wave
        display.drawLine(x+2, yMid, x+2, y+4, SSD1306_WHITE);     // Up
        display.drawLine(x+2, y+4, x+10, y+4, SSD1306_WHITE);     // Top
        display.drawLine(x+10, y+4, x+10, y+16, SSD1306_WHITE);   // Down
        display.drawLine(x+10, y+16, x+18, y+16, SSD1306_WHITE);  // Bottom
        display.drawLine(x+18, y+16, x+18, y+4, SSD1306_WHITE);   // Up
        display.drawLine(x+18, y+4, x+22, y+4, SSD1306_WHITE);    // Top
    } 
    else if (type == 2) { // Triangle Wave
        display.drawLine(x+2, yMid, x+7, y+4, SSD1306_WHITE);     // Up
        display.drawLine(x+7, y+4, x+12, yMid, SSD1306_WHITE);    // Down
        display.drawLine(x+12, yMid, x+17, y+16, SSD1306_WHITE);  // Down
        display.drawLine(x+17, y+16, x+22, yMid, SSD1306_WHITE);  // Up
    }
    else { // Sine Wave (Approximate with lines)
        display.drawPixel(x+2, yMid, SSD1306_WHITE);
        display.drawLine(x+3, yMid-2, x+5, yMid-5, SSD1306_WHITE); // Up slope
        display.drawLine(x+6, yMid-5, x+8, yMid-2, SSD1306_WHITE); // Peak down
        display.drawLine(x+9, yMid, x+11, yMid+3, SSD1306_WHITE);  // Cross zero
        display.drawLine(x+12, yMid+3, x+14, yMid+5, SSD1306_WHITE); // Low
        display.drawLine(x+15, yMid+5, x+17, yMid+2, SSD1306_WHITE); // Up slope
        display.drawPixel(x+18, yMid, SSD1306_WHITE);
    }
}