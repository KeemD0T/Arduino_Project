// #include <gamma.h>
// #include <RGBmatrixPanel.h>
// #include <Adafruit_GFX.h>
#pragma once
#include "config.h"
#include "game.h"

// the following functions are for printing messages
void print_level(int level);
void print_lives(int lives);
void game_over();

// see https://www.arduino.cc/reference/en/language/structure/sketch/setup/
void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN_NUMBER, INPUT);
  matrix.begin();
  game.setupGame();
}

// see https://www.arduino.cc/reference/en/language/structure/sketch/loop/
void loop() {
  int potentiometer_value = analogRead(POTENTIOMETER_PIN_NUMBER);
  bool button_pressed = (digitalRead(BUTTON_PIN_NUMBER) == HIGH);
  game.update(potentiometer_value, button_pressed);
}



