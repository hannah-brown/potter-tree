#ifndef SIMON_H
#define SIMON_H
#include "types.h"
#include <FastLED.h>

extern volatile LedMode currentMode;
extern CRGB leds[];
extern GamePhase gamePhase;

void handlePlayerInput(uint8_t gameMode);
void handleGame(int NUM_LEDS);

#endif