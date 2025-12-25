#ifndef DRAWINGS_H
#define DRAWINGS_H

#include <Arduino.h>

// Function Prototypes - This makes them visible to other files
void renderNPN(int x, int y);
void renderPNP(int x, int y);
void renderNMOS(int x, int y);
void renderPMOS(int x, int y);
void renderResistor(int x, int y);
void renderCeramicCap(int x, int y);
void renderPolarizedCap(int x, int y);
void renderInductor(int x, int y);
void renderDiode(int x, int y);
void renderWaveform(int x, int y, int type);

#endif