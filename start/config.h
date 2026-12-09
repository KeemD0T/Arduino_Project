#pragma once
#include <gamma.h>
#include <RGBmatrixPanel.h>
#include <Adafruit_GFX.h>


// define the wiring of the LED screen
const uint8_t CLK  = 8;
const uint8_t LAT = A3;
const uint8_t OE = 9;
const uint8_t A = A0;
const uint8_t B = A1;
const uint8_t C = A2;


// player constants:
const int PLAYER_HEIGHT = 15;

// Constants:
const int FRAME_DELAY = 25;
const int DID_NOT_HIT_INVADER = -1;
const int INVADER_MOVE = 50;
const int WIDTH = 32;
const int MAX_X = 31;
const int HEIGHT = 16;
const int MAX_Y = 15;
const int JITTER_DEADZONE = 50;

// define the wiring of the inputs
const int POTENTIOMETER_PIN_NUMBER = 5;
const int BUTTON_PIN_NUMBER = 10;

// global constant for the number of Invaders in the game
const int NUM_ENEMIES = 16;


// Flappy Bird constants:
// the bird's y is stored in hundredths of a pixel (Y_SCALE) so it can
// move less than one pixel per frame. GRAVITY, FLAP_VELOCITY and
// MAX_FALL_SPEED are in hundredths of a pixel per frame.
const int Y_SCALE = 100;
const int BIRD_X = 5;            // column of the bird's left edge
const int BIRD_SIZE = 2;         // the bird is BIRD_SIZE x BIRD_SIZE pixels
const int GRAVITY = 3;           // added to velocity every frame
const int FLAP_VELOCITY = -42;   // velocity right after a flap (negative = up)
const int MAX_FALL_SPEED = 60;   // velocity never goes above this

const int PIPE_WIDTH = 3;                   // columns per pipe
const int GAP_SIZE = 8;                     // rows in the opening
const int GAP_MIN = 1;                      // highest row the opening can start on
const int GAP_MAX = HEIGHT - GAP_SIZE - 1;  // lowest row the opening can start on
const int NUM_PIPES = 3;          // pipes on (or just off) the screen at once
const int PIPE_SPACING = 12;      // columns from one pipe's left edge to the next
const int PIPE_MOVE = 5;          // pipes move one column every PIPE_MOVE frames


// declares a global variable that represents the LED screen
// (it is defined once, in start.ino)
extern RGBmatrixPanel matrix;
