#pragma once
#include <gamma.h>
#include <RGBmatrixPanel.h>
#include <Adafruit_GFX.h>
#include "engine.h"
#include "menu.h"
#include "invadersgame.h"
#include "flappygame.h"
#include "dinosaurgame.h"
#include "icon.h"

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
  const int PLAYER_HEIGHT = 15;

// Constants: Space Invaders
  const int FRAME_DELAY = 25;
  const int DID_NOT_HIT_INVADER = -1;
  const int INVADER_MOVE = 50;
  const int WIDTH = 32;
  const int MAX_X = 31;
  const int JITTER_DEADZONE = 50;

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

// Constants: Engine
  const int NUM_GAMES = 3;
  const int NUM_MENUS = 1;
  const int NUM_MODES = NUM_GAMES + NUM_MENUS;
  const int MAIN_MENU_INDEX = 3;
  const int DEFAULT_START_FRAME = -1;

//declares global rgb matrix panel
RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);

// Constants: Helper
const int STANDARD_DELAY = 3000;
const int STANDARD_SIZE = 1;
const int NUM_COLORS_RAINBOW = 6;
const Color RAINBOW[NUM_COLORS_RAINBOW] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};
const int STANDARD_FRAMETIME = 100;
const int STANDARD_FRAME_NUM = 30;

// Mode Instances
  Engine engine;
  InvadersGame invaders_game;
  FlappyGame flappy_game;
  DinosaurGame dinosaur_game;
  Menu main_menu;
  Mode* modes[NUM_MODES] = {nullptr};
    modes[0] = &invaders_game;
    modes[1] = &flappy_game;
    modes[2] = &dinosaur_game;
    modes[3] = &main_menu;
    
  Icon invaders_icon(LIGHT_PURPLE, PURPLE);
    for (int frame = 0; frame < 5; frame++) {

      int shift = 0;

      Color main = RED;
      Color comp = AQUA;

      if (frame % 2 != 0) {
        if (frame == 1) {
          shift = -1;
        }
        else {
          shift = 1;
        }
      }

      if (frame == IDOL_FRAME) {
        main = DARK_RED;
        comp = BLUE;
      }

      for (int col = 2; col < 8; col++) {
        paint(main, 2 + shift, col, frame);
      }

      for (int row = 3; row < 10; row++) {
        for (int col = 1; col < 9; col++) {
          paint(main, row + shift, col, frame);
        }
      }

      for (int row = 10; row < 13; row++) {
        for (int col = 1; col < 4; col++) {
          paint(main, row + shift, col, frame);
        }
        for (int col = 7; col < 10; col++) {
          paint(main, row + shift, col, frame);
        }
      }

      for (int col = 2; col < 4; col++) {
        paint(comp, 4 + shift, col, frame);
      }
      for (int col = 6; col < 8; col++) {
        paint(comp, 4 + shift, col, frame);
      }

    }

  Icon flappy_icon(AQUA, BLUE);
  Icon dinosaur_icon(GREEN, DARK_GREEN);


  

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









