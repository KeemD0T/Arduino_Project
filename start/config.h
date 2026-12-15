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

// global frame rate variable for engine
  uint8_t FRAME_RATE_DEFAULT = 40;
  const int FRAME_RATE_INVADERS = 15;
  const int FRAME_RATE_FLAPPY = 50;
  const int FRAME_RATE_MENU = 40;
  uint8_t global_frame_rate = FRAME_RATE_DEFAULT;
  const int ANIMATION_TIME = 3000;
  int ANIMATION_FRAMES = ANIMATION_TIME / global_frame_rate;

// player constants:

  const int SCREEN_HEIGHT = 32;
  const int SCREEN_WIDTH = 32;

// stick constants:
  const int STICK_DID_NOT_MOVE = -1;
  const int MAX_POTENTIOMETER_VALUE = 1023;
  const int JITTER_DEADZONE = 5;

// Constants: Space Invaders
  const int DID_NOT_HIT_INVADER = -1;
  const int INVADER_MOVE = 30;
  const int PLAYER_HEIGHT = SCREEN_HEIGHT - 1; 
  const int NUM_ENEMIES = 16;

//   //declares global rgb matrix panel
// RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);

  //rgb matrix panel and screen declarations
RGBmatrixPanel wideScreen(A, B, C, D, CLK, LAT, OE, false, 64);
Screen matrix(wideScreen);

//declare buzzer stuff
// const uint8_t INVADERS_BUZZER_PIN = 52;
// const uint8_t FLAPPY_BUZZER_PIN = 53;
Buzzer buzzer(33);

// Constants: Flappy
  const int BIRD_HEIGHT = 1;
  const int BIRD_HEIGHT_MOT = 2;
  const int BIRD_WIDTH = 2;
  const int BIRD_X = 2;
  const int FLAP_RATE = 2;
  const int FALL_RATE = 1;
  const int FALL_MOVE = 3;
  const int PIPE_MOVE = 1;
  const int PIPE_DISTANCE = 2;
  const int MIN_GAP = 10;
  const int MAX_GAP = SCREEN_HEIGHT - 2 * PIPE_DISTANCE; 
  const int BIRD_START_HEIGHT = (SCREEN_HEIGHT - 1) / 2;
  const int START_PIPE_X = 34;
  const int PIPE_WIDTH = 4;
  const int NUM_PIPE_COLORS = 7;

// Constants: Gamebase
  const int NUM_COLORS_RAINBOW = 5;

// Constants: Engine
  const int NUM_GAMES = 2;
  const int NUM_MENUS = 1;
  const int NUM_MODES = NUM_GAMES + NUM_MENUS;
  const int MAIN_MENU_INDEX = 2;
  const int DEFAULT_START_FRAME = -1;

// Constants: Helper
  const int STANDARD_SIZE = 1;

// // define the wiring of the inputs
// const int POTENTIOMETER_PIN_NUMBER = 5;
// const int BUTTON_PIN_NUMBER = 10;

// define the wiring of the inputs
  const int POTENTIOMETER_PIN_NUMBER = 5;
  const int BUTTON_PIN_NUMBER = 12;


// global constant for the number of Invaders in the game

// declares avaialbility of a global variable that represents the LED screen
//extern RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);









