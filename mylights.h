#ifndef MYLIGHTS_H
#define MYLIGHTS_H
#include <FastLED.h>

extern CRGB leds[];

void wave(int NUM_LEDS);
void colourCycle(int NUM_LEDS);
void canopy(int NUM_LEDS);
void twinkle(int NUM_LEDS);

#endif