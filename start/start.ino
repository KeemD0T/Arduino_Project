// #include <gamma.h>
// #include <RGBmatrixPanel.h>
// #include <Adafruit_GFX.h>
#pragma once
#include "config.h"
#include "game.h"

#include "color.h" // FIXME - FOR TESTING
// a global variable that represents the LED screen
// RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);

// the following functions are for printing messages
void print_level(int level);
void print_lives(int lives);
void game_over();



// const Color BLACK(0, 0, 0);
// const Color RED(4, 0, 0);
// const Color ORANGE(6, 1, 0);
// const Color YELLOW(4, 4, 0);
// const Color GREEN(0, 4, 0);
// const Color BLUE(0, 0, 4);
// const Color PURPLE(1, 0, 2);
// const Color WHITE(4, 4, 4);
// const Color LIME(2, 4, 0);
// const Color AQUA(0, 4, 4);



// // Constants:
// const int FRAME_DELAY = 25;
// const int DID_NOT_HIT_INVADER = -1;
// const int INVADER_MOVE = 50;
// const int WIDTH = 32;
// const int MAX_X = 31;
// const int JITTER_DEADZONE = 50;



// // a global variable that represents the game Space Invaders
// Game game;

// see https://www.arduino.cc/reference/en/language/structure/sketch/setup/
void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN_NUMBER, INPUT);
  matrix.begin();


  matrix.drawPixel(0, 15, RED.to_333());
    
  delay(10000); // FIXME
  game.setupGame();



}

// see https://www.arduino.cc/reference/en/language/structure/sketch/loop/
void loop() {
  int potentiometer_value = analogRead(POTENTIOMETER_PIN_NUMBER);
  bool button_pressed = (digitalRead(BUTTON_PIN_NUMBER) == HIGH);
  game.update(potentiometer_value, button_pressed);
}



