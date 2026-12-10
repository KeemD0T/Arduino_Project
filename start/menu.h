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
      if (stick_position == 0) {
        invaders_game.icon.stop_animation(0);
      }
      else if (stick_position == 1) {
        flappy_game.icon.stop_animation(1);
      }
      else {
        dinosaur_game.icon.stop_animation(2);
      }
    }

    void draw() override {
      if (stick_position == 0) {
        invaders_game.icon.load_animation();
      }
      else if (stick_position == 1) {
        flappy_game.icon.load_animation();
      }
      else {
        dinosaur_game.icon.load_animation();
      }
    }

    void tick(int frame_in) override {
      if (frame_in % 5 == 0) {
        if (stick_position == 0) {
          invaders_game.icon.play_animation(0);
        }
        else if (stick_position == 1) {
          flappy_game.icon.play_animation(1);
        }
        else {
          dinosaur_game.icon.play_animation(2);
        }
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
