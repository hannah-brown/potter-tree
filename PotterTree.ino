#include <Arduino.h>

#define DECODE_SAMSUNG
#define FASTLED_ALLOW_INTERRUPTS 1


#include "PinDefinitionsAndMore.h"
#include <IRremote.hpp>
#include <FastLED.h>

#include "types.h"
#include "simon.h"
#include "mylights.h"

#define LED_PIN     6
#define NUM_LEDS    60
#define BRIGHTNESS  200
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB

CRGB leds[NUM_LEDS];
GamePhase gamePhase = PHASE_IDLE;

volatile LedMode currentMode = MODE_OFF;

void lights() {
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  fill_solid(leds, NUM_LEDS, CRGB::Black);
}


void handleLeds() {
    if (currentMode == MODE_OFF) {
        fill_solid(leds, NUM_LEDS, CRGB::Black);
        FastLED.show();
    }

    if (currentMode == MODE_GREEN) {
        fill_solid(leds, NUM_LEDS, CRGB::Green);
        FastLED.show();
    }

    if (currentMode == MODE_YELLOW) {
        fill_solid(leds, NUM_LEDS, CRGB(255, 120, 0));
        FastLED.show();
    }

    if (currentMode == MODE_COLOUR_WAVE) {
        wave(NUM_LEDS);
    }

    if (currentMode == MODE_COLOUR_CYCLE) {
        colourCycle(NUM_LEDS);
    }

    if (currentMode == MODE_CANOPY) {
        canopy(NUM_LEDS);
    }

    if (currentMode == MODE_TWINKLE) {  
        twinkle(NUM_LEDS);
    }

    if (currentMode == MODE_GAME_START) {
       handleGame(NUM_LEDS);
    }

}

void handleRemote() {
    if (IrReceiver.decode()) {
        if (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT) {
            IrReceiver.resume();
            return;
        }

        // Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
        uint8_t gameMode = 255;

        if (IrReceiver.decodedIRData.protocol == SAMSUNG) {

            switch (IrReceiver.decodedIRData.decodedRawData) {
                case RemoteValues[STOP]: 
                    currentMode = MODE_OFF;
                    break;
                case RemoteValues[ONE]:
                    currentMode = MODE_GREEN;
                    break;
                case RemoteValues[TWO]:
                    currentMode = MODE_YELLOW;
                    break;
                case RemoteValues[THREE]:
                    currentMode = MODE_COLOUR_WAVE;
                    break;
                case RemoteValues[FOUR]:
                    currentMode = MODE_COLOUR_CYCLE;
                    break;
                case RemoteValues[FIVE]:
                    currentMode = MODE_CANOPY;
                    break;
                case RemoteValues[SIX]:
                    currentMode = MODE_TWINKLE;
                    break;
                case RemoteValues[PLAY]:
                    gamePhase = PHASE_STARTUP;
                    currentMode = MODE_GAME_START;
                    break;
                case RemoteValues[A]:
                    gameMode = MODE_GAME_RED;
                    break;
                case RemoteValues[B]:
                    gameMode = MODE_GAME_GREEN;
                    break;
                case RemoteValues[C]:
                    gameMode = MODE_GAME_YELLOW;
                    break;
                case RemoteValues[D]:
                    gameMode = MODE_GAME_BLUE;
                    break;
            }
        }

        IrReceiver.resume();

        // pass pressed mode to game input
        if (gamePhase == PHASE_RESPONSE && gameMode != 255) {
            handlePlayerInput(gameMode);
        }
    }
}

void setup() {
    Serial.begin(115200);

   // if analog input pin 0 is unconnected, random analog
   // noise will cause the call to randomSeed() to generate
   // different seed numbers each time the sketch runs.
   // randomSeed() will then shuffle the random function.
   randomSeed(analogRead(0));

    // Just to know which program is running on my Arduino
    Serial.println(F("START " __FILE__ " from " __DATE__ "\r\nUsing library version " VERSION_IRREMOTE));

    // Start the receiver and if not 3. parameter specified, take LED_BUILTIN pin from the internal boards definition as default feedback LED
    IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);

    Serial.print(F("Ready to receive IR signals of protocols: "));
    printActiveIRProtocols(&Serial);
    Serial.println(F("at pin " STR(IR_RECEIVE_PIN)));
    FastLED.clear();
    
    lights();
}

void loop() {
    handleRemote();
    handleLeds();
}
