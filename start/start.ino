#pragma once
#include "config.h"
#include "engine.h"

// see https://www.arduino.cc/reference/en/language/structure/sketch/setup/
void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN_NUMBER, INPUT);
  matrix.begin();
}

// see https://www.arduino.cc/reference/en/language/structure/sketch/loop/
void loop() {
  uint16_t potentiometerValue = analogRead(POTENTIOMETER_PIN_NUMBER);
  bool buttonPressed = (digitalRead(BUTTON_PIN_NUMBER) == HIGH);
  engine.update(potentiometerValue, buttonPressed);
}



