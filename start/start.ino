// #include <gamma.h>
// #include <RGBmatrixPanel.h>
// #include <Adafruit_GFX.h>
#pragma once
#include "config.h"
#include "engine.h"

// // a global variable that represents the LED screen
// RGBmatrixPanel matrix(A, B, C, CLK, LAT, OE, false);

// the following functions are for printing messages
// void print_level(int level);
// void print_lives(int lives);
// void game_over();


// // a global variable that represents the game Space Invaders
// Game game;

// see https://www.arduino.cc/reference/en/language/structure/sketch/setup/
void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN_NUMBER, INPUT);
  matrix.begin();

  // Mode Instances
  Engine engine;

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
      invaders_icon.paint(main, 2 + shift, col, frame);
    }

    for (int row = 3; row < 10; row++) {
      for (int col = 1; col < 9; col++) {
        invaders_icon.paint(main, row + shift, col, frame);
      }
    }

    for (int row = 10; row < 13; row++) {
      for (int col = 1; col < 4; col++) {
        invaders_icon.paint(main, row + shift, col, frame);
      }
      for (int col = 7; col < 10; col++) {
        invaders_icon.paint(main, row + shift, col, frame);
      }
    }

    for (int col = 2; col < 4; col++) {
      invaders_icon.paint(comp, 4 + shift, col, frame);
    }
    for (int col = 6; col < 8; col++) {
      invaders_icon.paint(comp, 4 + shift, col, frame);
    }

  }

  modes[0]->set_icon(invaders_icon);

  Icon flappy_icon(AQUA, BLUE);

  modes[1]->set_icon(flappy_icon);

  Icon dinosaur_icon(GREEN, DARK_GREEN);

  modes[2]->set_icon(dinosaur_icon);
  
}

// see https://www.arduino.cc/reference/en/language/structure/sketch/loop/
void loop() {
  int potentiometer_value = analogRead(POTENTIOMETER_PIN_NUMBER);
  bool button_pressed = (digitalRead(BUTTON_PIN_NUMBER) == HIGH);

  engine.update(potentiometer_value, button_pressed);
}



