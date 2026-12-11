// define the wiring of the inputs
const int POTENTIOMETER_PIN_NUMBER = 5;
const int BUTTON_PIN_NUMBER = 10;
const uint8_t BUZZER_PIN_NUMBER = 8;
const unsigned int BUZZER_FREQUENCY = 1000;
const unsigned long BUZZER_DURATION = 100;

#include "buzzer.h"

Buzzer buzzer(8);

void setup() {


  Serial.begin(9600);
  pinMode(BUTTON_PIN_NUMBER, INPUT);

  // tone(BUZZER_PIN_NUMBER, BUZZER_FREQUENCY, BUZZER_DURATION);

  // for (uint8_t i = 0; i < 6; i++) {
  //   // int t = 50 - (t * 7);
  //   tone(BUZZER_PIN_NUMBER, 7000 - (i * 1000), 15);
  //   delay(15);
  // }

  // tone(BUZZER_PIN_NUMBER, 3000 - 400, 100);
  // delay(500);
  // tone(BUZZER_PIN_NUMBER, 3000 - 800, 100);
  // delay(500);
  // tone(BUZZER_PIN_NUMBER, 3000 - 1600, 100);

  // FIXME - TEST - REMOVE
  // pinMode(BUZZER_PIN_NUMBER, OUTPUT);
  // digitalWrite(BUZZER_PIN_NUMBER, HIGH);
  // delay(100);
  // float v = analogRead(A0) * 5.0 / 1023;
  // digitalWrite(BUZZER_PIN_NUMBER, LOW);
  // Serial.print("v: ");
  // Serial.println(v);

  // testing for accidentally broken pin?
  // pinMode(7, OUTPUT);
  // digitalWrite(7, HIGH);
  // delay(500);
  // digitalWrite(7, LOW);


  buzzer.blip(7500);
  // buzzer.descending_pew(4000, 15);
}

// see https://www.arduino.cc/reference/en/language/structure/sketch/loop/
void loop() {
  int potentiometer_value = analogRead(POTENTIOMETER_PIN_NUMBER);
  bool button_pressed = (digitalRead(BUTTON_PIN_NUMBER) == HIGH);

}

