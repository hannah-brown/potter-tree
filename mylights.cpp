#include "Arduino.h"
#include "mylights.h"
#include <FastLED.h>


//---- multicolor wave ----//
#define default_start_color 0;
#define default_last_Update 0;


uint8_t startColour = default_start_color;
const uint8_t colorStep = 3;
unsigned long lastUpdate = default_last_Update;
const unsigned long timeStep = 50;


void wave(int NUM_LEDS) {
    static unsigned long lastUpdate = 0;
    static uint8_t startColour = 0;
    unsigned long now = millis();
    if (now - lastUpdate < timeStep) return;
    lastUpdate = now;

    for (int i = NUM_LEDS - 1; i > 0; i--) {
        leds[i] = leds[i - 1];
    }

    leds[0] = CHSV(startColour, 255, 255);
    startColour += colorStep;

    FastLED.show();
}

void colourCycle(int NUM_LEDS) {
    static unsigned long lastUpdate = 0;
    static uint8_t startColour = 0;
    unsigned long now = millis();
    unsigned int time = 100;
    if (now - lastUpdate < time) return;
    lastUpdate = now;
    fill_solid(leds, NUM_LEDS, CHSV(startColour, 255, 255));
    startColour += colorStep;

    FastLED.show();
}

void canopy(int NUM_LEDS) {
    static unsigned long lastUpdate = 0;
    unsigned long now = millis();
    if (now - lastUpdate < 40) return;
    lastUpdate = now;

    // 1. Gently fade everything
    for (int i = 0; i < NUM_LEDS; i++) {
        leds[i].fadeToBlackBy(15);
    }

    // 2. Static green canopy sections
    fill_solid(leds + 10, 10, CRGB::Green); // middle canopy 
    fill_solid(leds + 20, 10, CRGB::Green); // left canopy 
    fill_solid(leds + 30, 10, CRGB::Green); // middle canopy 
    fill_solid(leds + 40, 10, CRGB::Green); // right canopy 
    
    // fill_solid(leds, 10,  CRGB(255, 180, 0));// trunk
    // fill_solid(leds + 50, 10,  CRGB(255, 180, 0));// trunk
    
    // 3. Gentle yellow twinkles (both ends)
    if (random8() < 25) {
        leds[random8(0, 10)] += CRGB(255, 180, 0);   // left end
    }

    if (random8() < 25) {
        leds[random8(50, 60)] += CRGB(255, 180, 0);  // right end
    }

    FastLED.show();
}

void twinkle(int NUM_LEDS) {
    static unsigned long lastUpdate = 0;
    unsigned long now = millis();
    if (now - lastUpdate < 60) return;
    lastUpdate = now;

    // 1. Gently fade everything
    for (int i = 0; i < NUM_LEDS; i++) {
        leds[i].fadeToBlackBy(15);
    }

    if (random8() < 80) {
        leds[random16(NUM_LEDS)] += CRGB(255, 180, 0);
    }
    if (random8() < 80) {
        leds[random16(NUM_LEDS)] += CRGB(255, 180, 0);
    }

    FastLED.show();
}

