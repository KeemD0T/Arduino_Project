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
  //Serial.println(F("11 - NEW BOOT"));// FIXME - TESTING
  pinMode(BUTTON_PIN_NUMBER, INPUT);
  matrix.begin();
}

// see https://www.arduino.cc/reference/en/language/structure/sketch/loop/
void loop() {
  int potentiometer_value = analogRead(POTENTIOMETER_PIN_NUMBER);
  bool button_pressed = (digitalRead(BUTTON_PIN_NUMBER) == HIGH);

  // Serial.print("pot val: ");
  // Serial.println(potentiometer_value);
  // Serial.print("result: ");
  // Serial.println(test.moves_to(potentiometer_value));
  

  //Serial.println(F("10"));// FIXME - TESTING
  engine.update(potentiometer_value, button_pressed);
  //Serial.println(potentiometer_value);
}



