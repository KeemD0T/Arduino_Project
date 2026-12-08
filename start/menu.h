#pragma once
#include "mode.h"
#include "config.h"

class Menu : public Mode {
  public:
    Menu()
      : Mode(MAIN_MENU_INDEX, NUM_GAMES),
        selected(false) {}
      
    void erase_moves() override {}

    void print_moves() override {}

    void prints() override {}

    void attacks() override {}

    bool transitions() override {}

    bool finishes() override {
      return selected;
    }

    bool setsup() override {
      selected = false;
      selected_index = 0;
      exit_index = 0;
    }

    void acts() override {
      selected = true;
      exit_index = selected_index;
    }

  private:
    bool selected;
    int selected_index;
};
