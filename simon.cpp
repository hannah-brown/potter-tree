#include "Arduino.h"
#include "simon.h"
#include "types.h"
#include <FastLED.h>

/// GAME 
unsigned long previousMillis = 0;
const long interval = 1000;
bool flashed = false;

const int MAX_SEQUENCE = 20;
uint8_t sequence[MAX_SEQUENCE];  // stores mode/color codes
int sequenceLength = 0;          // how many items in the current round
int playerStep = 0;              // which step the player is at
unsigned long phaseStartTime = 0;

void gameOverAnimation(int NUM_LEDS) {
    static uint8_t stage = 0;
    static unsigned long lastChange = 0;
    static uint8_t blinkCount = 0;

    const unsigned long interval = 120;
    unsigned long now = millis();

    if (now - lastChange < interval) return;
    lastChange = now;

    switch(stage) {

        // --- Stage 0: Flash missed colour 3 times ---
        case 0: {
            static bool on = false;

            CRGB missedColor;
            switch(sequence[playerStep]) {
                case MODE_GAME_RED:    missedColor = CRGB::Red; break;
                case MODE_GAME_GREEN:  missedColor = CRGB::Green; break;
                case MODE_GAME_YELLOW: missedColor = CRGB::Yellow; break;
                case MODE_GAME_BLUE:   missedColor = CRGB::Blue; break;
                default:               missedColor = CRGB::Red; break;
            }

            fill_solid(leds, NUM_LEDS, on ? missedColor : CRGB::Black);
            FastLED.show();

            on = !on;
            blinkCount++;

            if (blinkCount >= 6) { // 3 flashes
                blinkCount = 0;
                stage = 1;
            }
            break;
        }

        // --- Stage 1: Fast angry red strobe ---
        case 1: {
            static bool on = false;
            fill_solid(leds, NUM_LEDS, on ? CRGB::Red : CRGB::Black);
            FastLED.show();
            on = !on;

            blinkCount++;
            if (blinkCount >= 10) {
                blinkCount = 0;
                stage = 2;
            }
            break;
        }

        // --- Stage 2: Dramatic fade out ---
        case 2: {
            static uint8_t brightness = 255;

            fill_solid(leds, NUM_LEDS, CRGB(brightness, 0, 0));
            FastLED.show();

            if (brightness > 10)
                brightness -= 15;
            else {
                brightness = 255;
                stage = 0;
                gamePhase = PHASE_IDLE;
            }
            break;
        }
    }
}

void playStartupAnimation(int NUM_LEDS) {
    static uint8_t stage = 0;
    static unsigned long lastChange = 0;
    static uint8_t blinkCount = 0;

    const unsigned long interval = 120;
    unsigned long now = millis();

    if (now - lastChange < interval) return;
    lastChange = now;

    switch(stage) {
        case 0: {
            static bool on = false;
            fill_solid(leds, NUM_LEDS, on ? CRGB::Purple : CRGB::Black);
            FastLED.show();
            on = !on;

            blinkCount++;
            if (blinkCount >= 10) {
                blinkCount = 0;
                stage = 1;
            }
            break;
        }

        case 1: {
            static uint8_t brightness = 255;
            
            CRGB purple = CRGB(128, 0, 128);
            purple.nscale8(brightness);

            fill_solid(leds, NUM_LEDS, purple);
            FastLED.show();

            if (brightness > 15)
                brightness -= 15;
            else {
                brightness = 255;
                stage = 0;
                gamePhase = PHASE_CALL;
                phaseStartTime = millis();
            }
            break;
        }
    }
}

void addRandomStep() {
    uint8_t next = random(MODE_GAME_RED, MODE_GAME_BLUE + 1); // pick a random color
    sequence[sequenceLength++] = next;
}

void playSequence(int NUM_LEDS) {
    const unsigned long startDelay = 300;
    static unsigned long stepStart = 0;
    static int currentStep = 0;
    static bool ledOn = false;

    const unsigned long flashTime = 400;
    const unsigned long gapTime = 300;

    unsigned long now = millis();

    // Wait before starting
    if (now - phaseStartTime < startDelay) {
        return;
    }
    if (currentStep >= sequenceLength) {
        currentStep = 0;
        gamePhase = PHASE_RESPONSE;
        return;
    }

    if (!ledOn && now - stepStart >= gapTime) {
        // Turn LED on
        switch(sequence[currentStep]) {
            case MODE_GAME_RED:    fill_solid(leds, NUM_LEDS, CRGB::Red); break;
            case MODE_GAME_GREEN:  fill_solid(leds, NUM_LEDS, CRGB::Green); break;
            case MODE_GAME_YELLOW: fill_solid(leds, NUM_LEDS, CRGB::Yellow); break;
            case MODE_GAME_BLUE:   fill_solid(leds, NUM_LEDS, CRGB::Blue); break;
        }
        FastLED.show();
        ledOn = true;
        stepStart = now;
    }

    else if (ledOn && now - stepStart >= flashTime) {
        // Turn LED off
        fill_solid(leds, NUM_LEDS, CRGB::Black);
        FastLED.show();
        ledOn = false;
        stepStart = now;
        currentStep++;
    }
}


void handlePlayerInput(uint8_t gameMode) {
    if (gamePhase != PHASE_RESPONSE) return;
    // check if correct
    if (gameMode == sequence[playerStep]) {
        playerStep++;
        if (playerStep >= sequenceLength) {
            // player completed sequence
            gamePhase = PHASE_CALL;
            phaseStartTime = millis();
            playerStep = 0;
            addRandomStep();          // extend sequence
        }
    } else {
        gamePhase = PHASE_GAMEOVER; // wrong input
    }
}

void resetGame() {
    sequenceLength = 0;          // how many items in the current round
    playerStep = 0;              // which step the player is at
}

void handleGame(int NUM_LEDS) {
    switch(gamePhase) {
        case PHASE_STARTUP:
            resetGame();
            addRandomStep();
            playStartupAnimation(NUM_LEDS);
            break;
        case PHASE_CALL:
            playSequence(NUM_LEDS);
            break;
        case PHASE_RESPONSE:
            break;
        case PHASE_GAMEOVER:
            gameOverAnimation(NUM_LEDS);
            break;
        case PHASE_IDLE:
        default:
            break;
    }
}
