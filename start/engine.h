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

      if (!loading) {

        bool begin_next;

        if (index == 0) {
          begin_next = invaders_game.begin_next();
        }
        else if (index == 1) {
          begin_next = flappy_game.begin_next();
        }
        else if (index == 2) {
          begin_next = dinosaur_game.begin_next();
        }
        else {
          begin_next = main_menu.begin_next();
        }

        if (begin_next) {
          


        }

      }

        // check if next or end
      if (start_next) {
        
        if (start_frame == DEFAULT_START_FRAME) {
          start_frame = frame;
          if (index == 0) {
            invaders_game.setup();
          }
          else if (index == 1) {
            flappy_game.setup();
          }
          else if (index == 2) {
            dinosaur_game.setup();
          }
          else {
            main_menu.setup();
          }
        }

        bool next;

          if (index == 0) {
            next = invaders_game.next(frame - start_frame);
          }
          else if (index == 1) {
            next = flappy_game.next(frame - start_frame);
          }
          else if (index == 2) {
            next = dinosaur_game.next(frame - start_frame);
          }
          else {
            next = main_menu.next(frame - start_frame);
          }


        if (next) {
          if (index == 0) {
            invaders_game.draw();
          }
          else if (index == 1) {
            flappy_game.draw();
          }
          else if (index == 2) {
            dinosaur_game.draw();
          }
          else {
            main_menu.draw();
          }

          frame = 0;
          start_frame = DEFAULT_START_FRAME;
        }

        return;

      }

      bool finish;

      if (index == 0) {
        finish = invaders_game.finish();
      }
      else if (index == 1) {
        finish = flappy_game.finish();
      }
      else if (index == 2) {
        finish = dinosaur_game.finish();
      }
      else {
        finish = main_menu.finish();
      }
      
      if (finish) {
        if (start_frame == DEFAULT_START_FRAME) {
          start_frame = frame;
          if (index == 0) {
            invaders_game.reset();
          }
          else if (index == 1) {
            flappy_game.reset();
          }
          else if (index == 2) {
            dinosaur_game.reset();
          }
          else {
            main_menu.reset();
          }
        }

        bool end;

        if (index == 0) {
          end = invaders_game.end(frame - start_frame);
        }
        else if (index == 1) {
          end = flappy_game.end(frame - start_frame);
        }
        else if (index == 2) {
          end = dinosaur_game.end(frame - start_frame);
        }
        else {
          end = main_menu.end(frame - start_frame);
        }


        if (end) {
          if (index == 0) {
            invaders_game.reset();
            index = invaders_game.get_exit_index();
          }
          else if (index == 1) {
            flappy_game.reset();
            index = flappy_game.get_exit_index();
          }
          else if (index == 2) {
            dinosaur_game.reset();
            index = dinosaur_game.get_exit_index();
          }
          else {
            main_menu.reset();
            index = main_menu.get_exit_index();
          }

          if (index == 0) {
            stick.set_dividers(invaders_game.get_dividers());
          }
          else if (index == 1) {
            stick.set_dividers(flappy_game.get_dividers());
          } 
          else if (index == 2) {
            stick.set_dividers(dinosaur_game.get_dividers());
          }
          else {
            stick.set_dividers(main_menu.get_dividers());
          }

          button.becomes_unlocked();
          frame = 0;
          start_frame = DEFAULT_START_FRAME;
          last_time = 0;

        }

      return;  

      }
      
    
      // continue the mode

      // button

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
              else if (index == 2) {
                dinosaur_game.act();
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
      else if (index == 2) {
        old_space_local = dinosaur_game.get_stick_position();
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
              else if (index == 2) {
                dinosaur_game.erase();
                dinosaur_game.set_stick_position(new_space_local);
                dinosaur_game.draw();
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
        else if (index == 2) {
          dinosaur_game.tick(frame);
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
      else if (index == 2) {
        lock = dinosaur_game.lock();
        unlock = dinosaur_game.unlock();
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

        
      }
    }

  private:
    int index;
    int time;
    int last_time;
    int frame;
    int start_frame;
    bool loading;

    Button button;
    Stick stick;

};

Engine engine;