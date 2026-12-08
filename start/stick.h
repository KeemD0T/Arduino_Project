#pragma once
#include "config.h"

class Stick {
  public:
    Stick() 
      : spaces(0),
        last_space(0),
        last_value(0) {}

    int moves_to(int value_in) {
      int new_space = 0;

      if (abs(value_in - last_value) > JITTER_DEADZONE) {
        if (value_in < 0) {
          new_space = 0;
        }
        else if (value_in >= 1000) {
          new_space = spaces - 1;
        }
        else {
          new_space = value_in * spaces / 1000;
        }
      }
      else {
        new_space = last_space;
      }

      last_value = value_in;
      return new_space;

    }

    void set_spaces(int spaces_in) {
      last_space *= spaces_in / spaces;
      spaces = spaces_in;
    }

  private:
    int spaces;
    int last_value;
};