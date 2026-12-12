#pragma once
#include "config.h"

class Stick {
  public:
    Stick() 
      : dividers(1),
        value(0) {}
    
    //E: returns the numerical position of the scroll wheel, corrected for jitter
    int initially_moves_to(int value_in) {
      int new_space = value_in * (dividers + 1) / MAX_POTENTIOMETER_VALUE;

      if (new_space < 0) {
        new_space = 0;
      }
      else if (new_space > dividers) {
        new_space = dividers;
      }

      value = value_in;
      return new_space;

    }

    int moves_to(int value_in) {
      int old_space = value * (dividers + 1) / MAX_POTENTIOMETER_VALUE;
      int new_space = value_in * (dividers + 1) / MAX_POTENTIOMETER_VALUE;

      if (old_space == new_space) {
        new_space = STICK_DID_NOT_MOVE;
      }      
      else if (abs(value_in - value) > JITTER_DEADZONE) {
        if (new_space < 0) {
          new_space = 0;
        }
        else if (new_space > dividers) {
          new_space = dividers;
        }
      }
      else {
        new_space = STICK_DID_NOT_MOVE;
      }

      value = value_in;
      return new_space;

    }

    void set_dividers(int dividers_in) {
      dividers = dividers_in;
    }

  private:
    // num of "walls", num of spaces - 1
    int dividers; 
    // potentiometer value
    int value;
};