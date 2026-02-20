#ifndef TYPES_H
#define TYPES_H

enum RemoteButton {
    ONE, 
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    PLAY,
    STOP,
    A,
    B,
    C,
    D
};

constexpr uint32_t RemoteValues[] = {
    0xFB040707, //1
    0xFA050707, //2
    0xF9060707, //3
    0xF7080707, //4
    0xF6090707, //5
    0xF50A0707, //6
    0xF30C0707, //7
    0xF20D0707, //8
    0xF10E0707, //9
    0xB8470707, //PLAY
    0xB9460707, //STOP
    0x936C0707, //A
    0xEB140707, //B
    0xEA150707, //C
    0xE9160707 //d
};

enum LedMode {
  MODE_OFF,
  MODE_GREEN,
  MODE_YELLOW,
  MODE_COLOUR_WAVE,
  MODE_COLOUR_CYCLE,
  MODE_CANOPY,
  MODE_TWINKLE,
  MODE_GAME_START
};

enum GameColour {
  MODE_GAME_RED,
  MODE_GAME_GREEN,
  MODE_GAME_YELLOW,
  MODE_GAME_BLUE
};

enum GamePhase {
  PHASE_IDLE,      // waiting for start
  PHASE_STARTUP,   // show wave
  PHASE_CALL,      // Arduino shows pattern
  PHASE_RESPONSE,  // player responds
  PHASE_GAMEOVER   // show over amindation
};

#endif