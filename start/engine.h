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
        frame(0),
          start_frame(0),
        loading_begin(false),
        loading_exit(false),
        started_this_frame(true) {}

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

      if (loading_begin) {
        bool begin_transition_ended;

        if (index == 0) {
          begin_transition_ended = invaders_game.begin_transition_ended(frame - start_frame);
        }
        else if (index == 1) {
          begin_transition_ended = flappy_game.begin_transition_ended(frame - start_frame);
        }
        else {
          begin_transition_ended = main_menu.begin_transition_ended(frame - start_frame);
        }

        if (begin_transition_ended) {
          matrix.fillScreen(BLACK.to_333());

          if (index == 0) {
            invaders_game.end_begin();
            invaders_game.draw();
          }
          else if (index == 1) {
            flappy_game.end_begin();
            flappy_game.draw();
          }
          else {
            main_menu.end_begin();
            main_menu.draw();
          }

          button.becomes_unlocked();
          frame = 0;
          start_frame = DEFAULT_START_FRAME;
          loading_begin = false;

        }
      }

      else if (loading_exit) {
        bool exit_transition_ended;

        if (index == 0) {
          exit_transition_ended = invaders_game.exit_transition_ended(frame - start_frame);
        }
        else if (index == 1) {
          exit_transition_ended = flappy_game.exit_transition_ended(frame - start_frame);
        }
        else {
          exit_transition_ended = main_menu.exit_transition_ended(frame - start_frame);
        }


        if (exit_transition_ended) {
          matrix.fillScreen(BLACK.to_333());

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

          if (index == 0) {
            stick.set_dividers(invaders_game.get_dividers());
          }
          else if (index == 1) {
            stick.set_dividers(flappy_game.get_dividers());
          } 
          else {
            stick.set_dividers(main_menu.get_dividers());
          }

          button.becomes_unlocked();
          frame = 0;
          start_frame = DEFAULT_START_FRAME;
          loading_exit = false;
        }
      }
      else {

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

        // resets button
          button.becomes_unpressed();

      // move
      int old_space_local;

      if (index == 0) {
        old_space_local = invaders_game.get_stick_position();
      }
      else if (index == 1) {
        old_space_local = flappy_game.get_stick_position();
      }
      else {
        old_space_local = main_menu.get_stick_position();
      }

      int new_space_local = stick.moves_to(potentiometer_value);

        if (new_space_local != old_space_local) {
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

       if (index == 0) {
          invaders_game.tick(frame);
        }
        else if (index == 1) {
          flappy_game.tick(frame);
        }
        else {
          main_menu.tick(frame);
        }

      bool lock;
      bool unlock;

      if (index == 0) {
        lock = invaders_game.lock();
        unlock = invaders_game.unlock();
      }
      else if (index == 1) {
        lock = flappy_game.lock();
        unlock = flappy_game.unlock();
      }
      else {
        lock = main_menu.lock();
        unlock = main_menu.unlock();
      }

      if (button.is_unlocked()) {
        if (lock) {
          button.becomes_locked();
        }
      }
      else {
        if (unlock) {
          button.becomes_unlocked();
        }
      }

      bool start_begin;

      if (index == 0) {
        start_begin = invaders_game.start_begin();
      }
      else if (index == 1) {
        start_begin = flappy_game.start_begin();
      }
      else {
        start_begin = main_menu.start_begin();
      }

      if (start_begin || started_this_frame) {
        loading_begin = true;
        started_this_frame = false;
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
        started_this_frame = true;
        matrix.fillScreen(BLACK.to_333());
        return;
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
    bool loading_begin;
    bool loading_exit;
    bool started_this_frame;

    Button button;
    Stick stick;

};

Engine engine;