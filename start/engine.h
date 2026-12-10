#pragma once
#include "config.h"
#include "gamebase.h"
#include "mode.h"
#include "color.h"
#include "invadersgame.h"
#include "flappygame.h"
#include "dinosaurgame.h"
#include "button.h"
#include "stick.h"

  InvadersGame invaders_game;
  FlappyGame flappy_game;
  DinosaurGame dinosaur_game;

  Mode* modes[NUM_MODES] = {nullptr};
  modes[0] = &invaders_game;
  modes[1] = &flappy_game;
  modes[2] = &dinosaur_game;

  #include "menu.h"

  Menu main_menu;  
  modes[3] = &main_menu;

class Engine {

  public:
    Engine() 
      : index(MAIN_MENU_INDEX),
        time(0),
          last_time(0),
        frame(0),
          start_frame(0) {}

    void update(int potentiometer_value, bool button_pressed) {

      // get current time after mode changed
      time = millis();

      // updating if button pressed during time in between frames
      if (button_pressed) {
        button.becomes_pressed();
      }

      // updating the frame
      if (time >= last_time + FRAME_DELAY) {
        last_time = time;
        frame++;
        
        // check if next or end
      if (modes[index]->transition()) {
        if (start_frame == DEFAULT_START_FRAME) {
          start_frame = frame;
        }
        if (modes[index]->next(frame - start_frame)) {
          modes[index]->setup();
          modes[index]->draw();
          frame = 0;
          start_frame = DEFAULT_START_FRAME;
        }
      }
      else if (modes[index]->finish()) {
        if (start_frame == DEFAULT_START_FRAME) {
          start_frame = frame;
        }
        if (modes[index]->end(frame - start_frame)) {
          modes[index]->reset();
          button.becomes_unlocked();
          index = modes[index]->get_exit_index();
          move.set_dividers(modes[index]->get_dividers());
          frame = 0;
          start_frame = DEFAULT_START_FRAME;
          last_time = 0;
        }
      }
    
      // continue the mode
      else {

      // button

        if (button.is_pressed()) {
          if (button.is_active()) {
            button.becomes_inactive();
            if (button.is_unlocked()) {
              modes[index]->act();
            }
          }
        }
        else {
          button.becomes_active();
        }

        // resets button
          button.becomes_unpressed();

      // move
      int new_space_local = stick.moves_to(potentiometer_value);

        if (new_space_local != modes[index]->get_stick_position()) {
          modes[index]->erase();
          modes[index]->set_stick_position(new_space_local);
          modes[index]->draw();
        }

      modes[index]->tick(frame);

      if (button.is_unlocked()) {
        if (modes[index]->lock()) {
          button.becomes_locked();
        }
      }
      else {
        if (modes[index]->unlock()) {
          button.becomes_unlocked();
        }
      }

        }
      }
    }

  private:
    int index;
    int time;
    int last_time;
    int frame;
    int start_frame;

    Button button;
    Stick stick;

};