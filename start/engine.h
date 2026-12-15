#pragma once
#include "config.h"
#include "gamebase.h"
#include "mode.h"
#include "color.h"
#include "button.h"
#include "stick.h"
#include "library.h"
#include "menu.h"

class Engine {

  public:
    Engine() 
      : index(MAIN_MENU_INDEX),
        time(0),
        last_time(0),
        frame(DEFAULT_START_FRAME),
        loading_begin(true),
        loading_next(false),
        loading_exit(false) {}

    void update(int potentiometer_value, bool button_pressed) {

      // get current time after mode changed
      time = millis();

      // updating if button pressed during time in between frames
      if (button_pressed) {
        button.becomes_pressed();
      }

      // updating the frame
      if (time >= last_time + global_frame_rate) {
        last_time = time;
        frame++;

        if (loading_begin) {

          bool begin_transition_ended;

          if (index == 0) {
            begin_transition_ended = invaders_game.begin_transition_ended(frame);
          }
          else if (index == 1) {
            begin_transition_ended = flappy_game.begin_transition_ended(frame);
          }
          else {
            begin_transition_ended = main_menu.begin_transition_ended(frame);
          }

          if (begin_transition_ended) {

            matrix.fillScreen(BLACK.to_333());

            if (index == 0) {
              invaders_game.end_begin();
              stick.set_dividers(invaders_game.get_dividers());
              initially_moving(potentiometer_value);
              global_frame_rate = FRAME_RATE_INVADERS;
            }
            else if (index == 1) {
              flappy_game.end_begin();
              stick.set_dividers(flappy_game.get_dividers());
              initially_moving(potentiometer_value);
              global_frame_rate = FRAME_RATE_FLAPPY;
            }
            else {
              main_menu.end_begin();
              stick.set_dividers(main_menu.get_dividers());
              initially_moving(potentiometer_value);
              global_frame_rate = FRAME_RATE_MENU;
            }

            ANIMATION_FRAMES = ANIMATION_TIME / global_frame_rate;

            button.becomes_unlocked();
            button.becomes_unpressed();
            frame = DEFAULT_START_FRAME;
            loading_begin = false;

          }
        }
        else if (loading_next) {

          bool next_transition_ended;

          if (index == 0) {
            next_transition_ended = invaders_game.next_transition_ended(frame);
          }
          else if (index == 1) {
            next_transition_ended = flappy_game.next_transition_ended(frame);
          }
          else {
            next_transition_ended = main_menu.next_transition_ended(frame);
          }

          if (next_transition_ended) {

             matrix.fillScreen(BLACK.to_333());

            if (index == 0) {
              invaders_game.end_next();
              initially_moving(potentiometer_value);
            }
            else if (index == 1) {
              flappy_game.end_next();
              initially_moving(potentiometer_value);
            }
            else {
              main_menu.end_next();
              initially_moving(potentiometer_value);
            }

            button.becomes_unlocked();
            button.becomes_unpressed();
            frame = DEFAULT_START_FRAME;
            loading_next = false;

          }
        }

        else if (loading_exit) {

          bool exit_transition_ended;

          if (index == 0) {
            exit_transition_ended = invaders_game.exit_transition_ended(frame);
          }
          else if (index == 1) {
            exit_transition_ended = flappy_game.exit_transition_ended(frame);
          }
          else {
            exit_transition_ended = main_menu.exit_transition_ended(frame);
          }

          if (exit_transition_ended) {

            if (index == 0) {
              invaders_game.end_exit();
              index = invaders_game.get_exit_index();
            }
            else if (index == 1) {
              flappy_game.end_exit();
              index = flappy_game.get_exit_index();
            }
            else {
              main_menu.end_exit();
              index = main_menu.get_exit_index();
            }

            button.becomes_unlocked();
            button.becomes_unpressed();
            frame = DEFAULT_START_FRAME;
            loading_exit = false;
            loading_begin = true;
          }
        }

        else {

        bool start_next;

        if (index == 0) {
          start_next = invaders_game.start_next();
        }
        else if (index == 1) {
          start_next = flappy_game.start_next();
        }
        else {
          start_next = main_menu.start_next();
        }

        if (start_next) {
          loading_begin = true;
          frame = DEFAULT_START_FRAME;
          matrix.fillScreen(BLACK.to_333());
          return;
        }

        bool start_exit;

        if (index == 0) {
          start_exit = invaders_game.start_exit();
        }
        else if (index == 1) {
          start_exit = flappy_game.start_exit();
        }
        else {
          start_exit = main_menu.start_exit();
        }

        if (start_exit) {
          loading_exit = true;
          frame = DEFAULT_START_FRAME;
          matrix.fillScreen(BLACK.to_333());
          return;
        }
  
        acting();
        ticking(frame);
        moving(potentiometer_value);
        locking();

        button.becomes_unpressed();
      
      }
    }
  }

  private:
    int index;
    // unsigned long time;
    // unsigned long last_time;
    // unsigned long frame;
    int time;
    int last_time;
    int frame;
    bool loading_begin;
    bool loading_next;
    bool loading_exit;

    Button button;
    Stick stick;

    void ticking(int frame_in) {
      if (index == 0) {
        invaders_game.tick(frame_in);
      }
      else if (index == 1) {
        flappy_game.tick(frame_in);
      }
      else {
        main_menu.tick(frame_in);
      }
    }

    void acting() {
      if (button.is_pressed()) {
        if (button.is_active()) {
          button.becomes_inactive();
          if (button.is_unlocked()) {
            if (index == 0) {
              invaders_game.act();
            }
            else if (index == 1) {
              flappy_game.act();
            }
            else {
              main_menu.act();
            }
          }
        }
      }
      else {
        button.becomes_active();
      }
    }

    void moving(int potentiometer_value_in) {
      int new_space_local = stick.moves_to(potentiometer_value_in);

      if (new_space_local != STICK_DID_NOT_MOVE) {
        if (index == 0) {
          invaders_game.erase();
          invaders_game.set_stick_position(new_space_local);
          invaders_game.draw();
        }
        else if (index == 1) {
          flappy_game.erase();
          flappy_game.set_stick_position(new_space_local);
          flappy_game.draw();
        }
        else {
          main_menu.erase();
          main_menu.set_stick_position(new_space_local);
          main_menu.draw();
        }
      }
    }

    void initially_moving(int potentiometer_value_in) {
      int new_space_local = stick.initially_moves_to(potentiometer_value_in);
        if (index == 0) {
          invaders_game.set_stick_position(new_space_local);
          invaders_game.draw();
        }
        else if (index == 1) {
          flappy_game.set_stick_position(new_space_local);
          flappy_game.draw();
        }
        else {
          main_menu.set_stick_position(new_space_local);
          main_menu.draw();
        }
    }

    void locking() {
      bool unlock;

      if (index == 0) {
        unlock = invaders_game.unlock();
      }
      else if (index == 1) {
        unlock = flappy_game.unlock();
      }
      else {
        unlock = main_menu.unlock();
      }

      if (unlock) {
        button.becomes_unlocked();
      }
      else {
        button.becomes_locked();
      }
    }

};

Engine engine;