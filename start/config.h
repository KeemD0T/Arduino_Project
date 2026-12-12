#pragma once
#include <gamma.h>
#include <RGBmatrixPanel.h>
#include <Adafruit_GFX.h>
#include "screen.h"
#include "buzzer.h"
// #include "engine.h"
// #include "menu.h"
// #include "invadersgame.h"
// #include "flappygame.h"
// #include "dinosaurgame.h"
// #include "icon.h"

// // define the wiring of the LED screen
// const uint8_t CLK  = 8;
// const uint8_t LAT = A3;
// const uint8_t OE = 9;
// const uint8_t A = A0;
// const uint8_t B = A1;
// const uint8_t C = A2;

// define the wiring of the LED screen
#define CLK 11 // USE THIS ON ARDUINO MEGA
#define OE   9
#define LAT 10
#define A   A0
#define B   A1
#define C   A2
#define D   A3



// player constants:

  const int SCREEN_HEIGHT = 32;
  const int PLAYER_HEIGHT = SCREEN_HEIGHT - 1;

// stick constants:
  const int STICK_DID_NOT_MOVE = -1;
  const int MAX_POTENTIOMETER_VALUE = 1023;

// Constants: Space Invaders
  const int FRAME_DELAY = 50;
  const int DID_NOT_HIT_INVADER = -1;
  const int INVADER_MOVE = 10;
  const int WIDTH = 32;
  const int MAX_X = 31;
  const int JITTER_DEADZONE = 5;

//   //declares global rgb matrix panel
// RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);

  //rgb matrix panel and screen declarations
RGBmatrixPanel wideScreen(A, B, C, D, CLK, LAT, OE, false, 64);
Screen matrix(wideScreen);

//declare buzzer
Buzzer buzzer(53);

// Constants: Flappy
  const int BIRD_HEIGHT = 1;
  const int BIRD_HEIGHT_MOT = 2;
  const int BIRD_WIDTH = 2;
  const int BIRD_X = 1;
  const int FLAP_RATE = 1;
  const int FALL_RATE = 1;
  const int FALL_MOVE = 7;
  const int PIPE_MOVE = 3;
  // so the gap doesnt go off screen
  const int PIPE_DISTANCE = 2;
  const int MIN_GAP = 7;
  const int MAX_GAP = SCREEN_HEIGHT - 2 * PIPE_DISTANCE; 
  const int BIRD_START_HEIGHT = SCREEN_HEIGHT / 2;
  const int START_PIPE_X = 34;

// Constants: Icon
  const int ROWS_ICON = 16;
  const int COLS_ICON = 10;
  const int MAX_FRAME_ICON_ANI = 4;
  const int MAX_FRAME_ICON = MAX_FRAME_ICON_ANI + 1;
  const int IDOL_FRAME = MAX_FRAME_ICON_ANI;

// Constants: Gamebase
  const int MIN_SCORE = 0;
  const int ANIMATION_TIME = 3000;
  const int ANIMATION_FRAMES = ANIMATION_TIME / FRAME_DELAY;
  const int RAINBOW_SPEED = 5;

// Constants: Engine
  const int NUM_GAMES = 2;
  const int NUM_MENUS = 1;
  const int NUM_MODES = NUM_GAMES + NUM_MENUS;
  const int MAIN_MENU_INDEX = 2;
  const int DEFAULT_START_FRAME = -1;

// Constants: Helper
const int STANDARD_SIZE = 1;
const int NUM_COLORS_RAINBOW = 6;


// // define the wiring of the inputs
// const int POTENTIOMETER_PIN_NUMBER = 5;
// const int BUTTON_PIN_NUMBER = 10;

// define the wiring of the inputs
const int POTENTIOMETER_PIN_NUMBER = 5;
const int BUTTON_PIN_NUMBER = 12;


// global constant for the number of Invaders in the game
  const int NUM_ENEMIES = 16;

// declares avaialbility of a global variable that represents the LED screen
//extern RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);









