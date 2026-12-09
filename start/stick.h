#pragma once
#include "config.h"

class Stick {
  public:
    Stick() 
      : dividers(0),
        space(0),
        value(0) {}

    int moves_to(int value_in) {
      int new_space = 0;

      if (abs(value_in - value) > JITTER_DEADZONE) {
        if (value_in < 0) {
          new_space = 0;
        }
        else if (value_in >= 1000) {
          new_space = dividers;
        }
        else {
          new_space = value_in * (dividers + 1) / 1000;
        }
      }
      else {
        new_space = space;
      }

      value = value_in;
      return new_space;

    }

    void set_dividers(int dividers_in) {
      space = 0;
      dividers = dividers_in;
    }

  private:
    // num of "walls", num of spaces - 1
    int dividers; 
    // 0 - dividers
    int space;
    // potentiometer value
    int value;
};