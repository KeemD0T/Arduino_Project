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

//DEFINE THE WIRING OF THE LED SCREEN
  #define CLK 11 // USE THIS ON ARDUINO MEGA
  #define OE   9
  #define LAT 10
  #define A   A0
  #define B   A1
  #define C   A2
  #define D   A3

//DEFINE THE WIRING OF THE INPUTS
  const uint8_t POTENTIOMETER_PIN_NUMBER = 5;
  const uint8_t BUTTON_PIN_NUMBER = 12;

//RGB MATRIX PANEL AND SCREEN DECLARATIONS
  RGBmatrixPanel wideScreen(A, B, C, D, CLK, LAT, OE, false, 64);
  Screen matrix(wideScreen);

// ENGINE
  const uint8_t NUM_GAMES = 2;
  const uint8_t NUM_MENUS = 1;
  const uint8_t NUM_MODES = NUM_GAMES + NUM_MENUS;

  const uint8_t INDEX_INVADERS = 0;
  const uint8_t INDEX_FLAPPY = 1;
  const uint8_t INDEX_MENU = NUM_GAMES;

  const uint8_t INDEX_DEFAULT = INDEX_MENU;

// TIME
  const uint8_t TIME_DEFAULT = 0;
  const uint8_t FRAME_DEFAULT = 0;

  const uint8_t FRAME_TIME_INVADERS = 25;
  const uint8_t FRAME_TIME_FLAPPY = 50;
  const uint8_t FRAME_TIME_MENU = 40;
  const uint8_t FRAME_TIME_DEFAULT = FRAME_TIME_MENU;

  const uint16_t TIME_ANIMATION = 3000;

  uint8_t frameTime = FRAME_TIME_DEFAULT;
  uint16_t framesAnimation = TIME_ANIMATION / FRAME_TIME_DEFAULT;
  
//declare buzzer stuff
// const uint8_t INVADERS_BUZZER_PIN = 52;
// const uint8_t FLAPPY_BUZZER_PIN = 53;
Buzzer buzzer(13);

// SCREEN
  const uint8_t SCREEN_HEIGHT = 32;
  const uint8_t SCREEN_WIDTH = 32;
  const uint8_t STANDARD_SIZE = 1;

// STICK
  const uint8_t STICK_POSITION_DEFAULT = 0;

  const uint8_t SPACES_INVADERS = SCREEN_WIDTH;
  const uint8_t SPACES_FLAPPY = 1;
  const uint8_t SPACES_MENU = NUM_GAMES;
  const uint8_t SPACES_DEFAULT = SPACES_MENU; 
  const uint8_t SPACE_DEFAULT = 0;

  uint16_t noStickMovement = SPACES_DEFAULT;
  const uint16_t MAX_POTENTIOMETER_VALUE = 1023;
  const uint16_t VALUE_DEFAULT = 0;
  const uint8_t JITTER_DEADZONE = 5;

// GAMEBASE
  const uint8_t LEVEL_DEFAULT = 1;
  const uint8_t SCORE_DEFAULT = 0;

  const uint8_t LIVES_DEFAULT = 1;
  const uint8_t LIVES_INVADERS = 3;
  const uint8_t LIVES_FLAPPY = LIVES_DEFAULT;

// SPACE INVADERS
  const uint8_t NUM_ENEMIES = 16;
  const uint8_t DID_NOT_HIT_INVADER = NUM_ENEMIES;
  const uint8_t INVADER_MOVE = 20;
  const uint8_t PLAYER_HEIGHT = SCREEN_HEIGHT - 1; 
  const uint8_t HAS_NO_STRENGTH = 0;
  const uint16_t COLOR_CHANGE_PLAYER = 500;

// FLAPPY
  const uint8_t BIRD_HEIGHT = 1;
  const uint8_t BIRD_HEIGHT_MOT = 2;
  const uint8_t BIRD_WIDTH = 2;
  const uint8_t BIRD_X = 2;
  const uint8_t FLAP_RATE = 2;
  const uint8_t FALL_RATE = 1;
  const uint8_t FALL_MOVE = 3;
  const uint8_t PIPE_MOVE = 1;
  const uint8_t PIPE_DISTANCE = 2;
  const uint8_t MIN_GAP = 10;
  const uint8_t MAX_GAP = SCREEN_HEIGHT - 2 * PIPE_DISTANCE; 
  const uint8_t BIRD_START_HEIGHT = (SCREEN_HEIGHT - 1) / 2;
  const uint8_t PIPE_WIDTH = 5;
  const uint8_t START_PIPE_X = (SCREEN_WIDTH - 1) + PIPE_WIDTH;
  const uint8_t NUM_COLORS_PIPE = 7;








