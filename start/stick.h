#pragma once
#include "config.h"

class Stick {
  public:
    //CONSTRUCTOR
      Stick() :
        spaces(SPACES_DEFAULT),
        value(VALUE_DEFAULT) {}
    
    //INITIALIZES POSITION
      uint8_t initialize(uint16_t valueIn) {
        uint8_t newSpace = valueIn * spaces / MAX_POTENTIOMETER_VALUE;

        newSpace = inRange(newSpace);

        value = valueIn;
        return newSpace;

      }

    //UPDATES POSITION AFTER INITIALIZATION
      uint8_t movesTo(uint16_t valueIn) {
        uint8_t oldSpace = value * spaces / MAX_POTENTIOMETER_VALUE;
        uint8_t newSpace = valueIn * spaces / MAX_POTENTIOMETER_VALUE;

        newSpace = inRange(newSpace);

        if (oldSpace == newSpace || (abs(valueIn - value) <= JITTER_DEADZONE)) {
          newSpace = noStickMovement;
        }      

        value = valueIn;
        return newSpace;

      }

    //SET
      void setSpaces(uint8_t spacesIn) {
        spaces = spacesIn;
      }

  private:
    uint8_t spaces; 
    uint16_t value;

    uint8_t inRange(uint8_t spaceIn) {
      if (spaceIn < SPACE_DEFAULT) {
        return SPACE_DEFAULT;
      }
      else if (spaceIn >= spaces) {
        return spaces - 1;
      }
      else {
        return spaceIn;
      }
    }
};