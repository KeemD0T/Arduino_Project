#pragma once
#include "mode.h"
#include "config.h"
#include "library.h"

class Menu : public Mode {
  public:
    Menu() :
      Mode(MAIN_MENU_INDEX, 0, 1),
      selected(false) {}
      
    void erase() override {
      if (stick_position == 0) {
        invaders_icon.inactive();
      }
      else {
        flappy_icon.inactive();
      }
    
    }

    void draw() override {
      if (stick_position == 0) {
        invaders_icon.active();
      }
      else {
        flappy_icon.active();
      }
    }

    void end_begin() override {
      Serial.println(F("4"));// FIXME - TESTING
      invaders_icon.inactive();
      flappy_icon.inactive();
    }

    bool start_exit() override {
      return selected;
    }

    void end_exit() override {
      selected = false;
    }

    void act() override {
      selected = true;
      exit_index = stick_position;
    }

  private:
    bool selected;
};

Menu main_menu; 
