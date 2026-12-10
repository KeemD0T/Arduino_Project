#pragma once
#include <gamma.h>
#include <RGBmatrixPanel.h>
#include <Adafruit_GFX.h>
#include "screen.h"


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
// NOTE - not using D, just a placeholder to make the RGBmatrixPanel's
// overloaded constructor choose the one for the larger screens
#define D   A3

//declares RGBmatrixPanel for new Screen class to use
RGBmatrixPanel wideScreen(A, B, C, D, CLK, LAT, OE, false, 64);

// declares new square screen to be used in place of prev matrix
// wrapper for Adafruit_GFX
// contains needed passthrough functions for RGBmatrixPanel
Screen matrix(wideScreen);

// player constants:
const int PLAYER_HEIGHT = 31;




// Constants:
const int FRAME_DELAY = 25;
const int DID_NOT_HIT_INVADER = -1;
const int INVADER_MOVE = 50;
const int WIDTH = 32;
const int MAX_X = 31;
const int JITTER_DEADZONE = 50;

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

// //declares global rgb matrix panel
// RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);







