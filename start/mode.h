#pragma once
#include "icon.h"

class Mode {
  public:
    Mode(int index_in, int exit_index_in, int dividers_in)
      : index(index_in), 
        exit_index(exit_index_in),
        dividers(dividers_in),
        stick_position(0) {}

    int get_index() const {
      return index;
    }

    int get_exit_index() const {
      return exit_index;
    }

    void set_exit_index(int exit_index_in) {
      exit_index = exit_index_in;
    }

    int get_dividers() const {
      return dividers;
    }

    void set_stick_position(int stick_position_in) {
      stick_position = stick_position_in;
    }

    int get_stick_position() const {
      return stick_position;
    }

    virtual bool lock() {
      return false;
    }

    virtual bool unlock() {
      return false;
    }

    virtual bool begin_transition_ended(int frame_in) {
      return true;
    }

    virtual void end_begin() {}

    virtual void act() {}

    virtual void tick(int frame_in) {}

    virtual void erase() {}

    virtual void draw() {}

    virtual bool start_next() {
      return false;
    }

    virtual bool next_transition_ended(int frame_in) {
      return true;
    }

    virtual void end_next() {}

    virtual bool start_exit() {
      return true;
    }

    virtual bool exit_transition_ended(int frame_in) {
      return true;
    }

    virtual void end_exit() {}
      

  protected:
  // 0 -> invaders, 1 -> flappy, 2 -> dinosaur, 3 -> menu
    int index;
    int exit_index;
    int dividers;
    int stick_position;
  
};
  