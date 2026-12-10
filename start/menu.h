#pragma once
#include "mode.h"
#include "config.h"
#include "engine.h"

class Menu : public Mode {
  public:
    Menu() :
      Mode(MAIN_MENU_INDEX, 0, NUM_GAMES - 1),
      selected(false) {}
      
    void erase() override {
      modes[stick_position]->get_icon().stop_animation();
    }

    void draw() override {
      modes[stick_position]->get_icon().load_animation();
    }

    void tick(int frame_in) override {
      if (frame_in % 5 == 0) {
         modes[stick_position]->get_icon().play_animation();
      }
    }

    bool finish() override {
      return selected;
    }

    void reset() override {
      selected = false;
      matrix.fillScreen(BLACK.to_333());
    }

    void act() override {
      selected = true;
      exit_index = stick_position;
    }

  private:
    bool selected;
};

Menu main_menu;  
modes[3] = &main_menu;
