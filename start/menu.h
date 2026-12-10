#pragma once
#include "mode.h"
#include "config.h"
#include "library.h"

class Menu : public Mode {
  public:
    Menu() :
      Mode(MAIN_MENU_INDEX, 0, NUM_GAMES - 1),
      selected(false) {}
      
    void erase() override {
      if (stick_position == 0) {
        invaders_game.icon.inactive();
      }
      else {
        flappy_game.icon.inactive();
      }
    
    }

    void draw() override {
      if (stick_position == 0) {
        invaders_game.icon.active();
      }
      else {
        flappy_game.icon.active();
      }
    }

    void end_begin() override {
      invaders_game.icon.inactive();
      flappy_game.icon.inactive)();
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
