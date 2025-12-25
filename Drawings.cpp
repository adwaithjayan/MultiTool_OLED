#include "Drawings.h"
#include "Images.h"
#include <U8g2lib.h>

// Access the u8g2 object defined in your main file
// Assuming the object is named 'u8g2'
extern U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2;

void renderNPN(int x, int y) {
    u8g2.drawBox(x+6, y+8, 2, 16); // Base (fillRect -> drawBox)
    u8g2.drawLine(x, y+16, x+6, y+16); // Pin
    u8g2.drawLine(x+8, y+11, x+20, y+5); // Coll
    u8g2.drawLine(x+20, y+5, x+20, y);
    u8g2.drawLine(x+8, y+21, x+20, y+27); // Emit
    u8g2.drawLine(x+20, y+27, x+20, y+32);
    // Arrow Out
    u8g2.drawLine(x+20, y+27, x+14, y+26);
    u8g2.drawLine(x+20, y+27, x+17, y+21);
    
    // Labels (U8g2 uses drawStr, coordinates are baseline-based)
    u8g2.setFont(u8g2_font_5x8_tf);
    u8g2.drawStr(x, y+6, "B");
    u8g2.drawStr(x+24, y+8, "C");
    u8g2.drawStr(x+24, y+32, "E");
}

void renderPNP(int x, int y) {
    u8g2.drawBox(x+6, y+8, 2, 16); 
    u8g2.drawLine(x, y+16, x+6, y+16);
    u8g2.drawLine(x+8, y+11, x+20, y+5);
    u8g2.drawLine(x+20, y+5, x+20, y);
    u8g2.drawLine(x+8, y+21, x+20, y+27); 
    u8g2.drawLine(x+20, y+27, x+20, y+32);
    // Arrow In
    u8g2.drawLine(x+8, y+21, x+14, y+22);
    u8g2.drawLine(x+8, y+21, x+11, y+27);
    
    u8g2.setFont(u8g2_font_5x8_tf);
    u8g2.drawStr(x, y+6, "B");
    u8g2.drawStr(x+24, y+8, "C");
    u8g2.drawStr(x+24, y+32, "E");
}

void renderNMOS(int x, int y) {
    u8g2.drawLine(x+8, y+6, x+8, y+26);  // Gate
    u8g2.drawLine(x, y+16, x+8, y+16);   
    u8g2.drawLine(x+12, y+6,  x+12, y+10); // Channel
    u8g2.drawLine(x+12, y+14, x+12, y+18); 
    u8g2.drawLine(x+12, y+22, x+12, y+26); 
    u8g2.drawLine(x+12, y+6,  x+22, y+6); // Connections
    u8g2.drawLine(x+22, y+6,  x+22, y); 
    u8g2.drawLine(x+12, y+26, x+22, y+26); 
    u8g2.drawLine(x+22, y+26, x+22, y+32); 
    u8g2.drawLine(x+12, y+16, x+22, y+16); // Body
    u8g2.drawLine(x+22, y+16, x+22, y+26); 
    // Arrow Left
    u8g2.drawLine(x+12, y+16, x+15, y+13);
    u8g2.drawLine(x+12, y+16, x+15, y+19);
    
    u8g2.setFont(u8g2_font_5x8_tf);
    u8g2.drawStr(x, y+6, "G");
    u8g2.drawStr(x+24, y+8, "D");
    u8g2.drawStr(x+24, y+32, "S");
}

void renderPMOS(int x, int y) {
    u8g2.drawLine(x+8, y+6, x+8, y+26);
    u8g2.drawLine(x, y+16, x+8, y+16);
    u8g2.drawLine(x+12, y+6,  x+12, y+10);
    u8g2.drawLine(x+12, y+14, x+12, y+18);
    u8g2.drawLine(x+12, y+22, x+12, y+26);
    u8g2.drawLine(x+12, y+6,  x+22, y+6);
    u8g2.drawLine(x+22, y+6,  x+22, y);
    u8g2.drawLine(x+12, y+26, x+22, y+26);
    u8g2.drawLine(x+22, y+26, x+22, y+32);
    u8g2.drawLine(x+12, y+16, x+22, y+16);
    u8g2.drawLine(x+22, y+16, x+22, y+26);
    // Arrow Right
    u8g2.drawLine(x+16, y+16, x+13, y+13);
    u8g2.drawLine(x+16, y+16, x+13, y+19);
    u8g2.drawLine(x+12, y+16, x+16, y+16);
    
    u8g2.setFont(u8g2_font_5x8_tf);
    u8g2.drawStr(x, y+6, "G");
    u8g2.drawStr(x+24, y+8, "D");
    u8g2.drawStr(x+24, y+32, "S");
}

void renderResistor(int x, int y) {
    u8g2.drawLine(x, y+16, x+4, y+16); 
    u8g2.drawLine(x+4, y+16, x+8, y+8);  
    u8g2.drawLine(x+8, y+8, x+12, y+24); 
    u8g2.drawLine(x+12, y+24, x+16, y+8); 
    u8g2.drawLine(x+16, y+8, x+20, y+24); 
    u8g2.drawLine(x+20, y+24, x+24, y+8); 
    u8g2.drawLine(x+24, y+8, x+28, y+16); 
    u8g2.drawLine(x+28, y+16, x+32, y+16); 
}

void renderCeramicCap(int x, int y) {
    u8g2.drawLine(x, y+16, x+12, y+16); 
    u8g2.drawLine(x+12, y+6, x+12, y+26); 
    u8g2.drawLine(x+16, y+6, x+16, y+26); 
    u8g2.drawLine(x+16, y+16, x+28, y+16); 
}

void renderPolarizedCap(int x, int y) {
    u8g2.drawLine(x+10, y+6, x+10, y+26); 
    u8g2.drawLine(x, y+16, x+10, y+16); 
    u8g2.drawLine(x+14, y+6,  x+17, y+11); 
    u8g2.drawLine(x+17, y+11, x+17, y+21); 
    u8g2.drawLine(x+17, y+21, x+14, y+26); 
    u8g2.drawLine(x+17, y+16, x+32, y+16); 
    u8g2.drawLine(x+4, y+8, x+8, y+8); // +
    u8g2.drawLine(x+6, y+6, x+6, y+10);
}

void renderInductor(int x, int y) {
    u8g2.drawLine(x, y+20, x+4, y+20);
    u8g2.drawLine(x+4, y+20, x+6, y+12);
    u8g2.drawLine(x+6, y+12, x+10, y+12);
    u8g2.drawLine(x+10, y+12, x+12, y+20);
    u8g2.drawLine(x+12, y+20, x+14, y+12);
    u8g2.drawLine(x+14, y+12, x+18, y+12);
    u8g2.drawLine(x+18, y+12, x+20, y+20);
    u8g2.drawLine(x+20, y+20, x+22, y+12);
    u8g2.drawLine(x+22, y+12, x+26, y+12);
    u8g2.drawLine(x+26, y+12, x+28, y+20);
    u8g2.drawLine(x+28, y+20, x+32, y+20);
}

void renderDiode(int x, int y) {
    // Note: ensure icon_diode is formatted for U8g2 (XBM format is preferred)
    u8g2.drawBitmap(x, y, 4, 32, icon_diode); 
}

void renderWaveform(int x, int y, int type) {
  u8g2.drawFrame(x, y, 24, 16); 
  int m = y + 8; 
  if (type == 0) { // Sine
    u8g2.drawPixel(x+2, m); u8g2.drawPixel(x+4, m-3);
    u8g2.drawPixel(x+6, m-5); u8g2.drawPixel(x+8, m-3);
    u8g2.drawPixel(x+10, m); u8g2.drawPixel(x+12, m+3);
    u8g2.drawPixel(x+14, m+5); u8g2.drawPixel(x+16, m+3);
    u8g2.drawPixel(x+18, m);
  } 
  else if (type == 1) { // Square
    u8g2.drawLine(x+4, m+4, x+4, m-4);
    u8g2.drawLine(x+4, m-4, x+12, m-4);
    u8g2.drawLine(x+12, m-4, x+12, m+4);
    u8g2.drawLine(x+12, m+4, x+20, m+4);
  } 
  else { // Triangle
    u8g2.drawLine(x+2, m+4, x+8, m-4);
    u8g2.drawLine(x+8, m-4, x+14, m+4);
    u8g2.drawLine(x+14, m+4, x+20, m-4);
  }
}

