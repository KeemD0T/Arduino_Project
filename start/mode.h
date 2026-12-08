#pragma once

class Mode {
  public:
    Mode() 
      : index(0), 
        exit_index(MAIN_MENU_INDEX), 
        move_spaces(0),
        sitck_position(0) {}

    Mode(int index_in, int move_spaces_in)
      : index(index_in), 
        exit_index(MAIN_MENU_INDEX),
        move_spaces(move_spaces_in),
        sitck_position(0) {}

    int get_index() const {
      return index;
    }

    int get_exit_index() const {
      return exit_index;
    }

    int get_move_spaces() const {
      return move_spaces;
    }

    void set_stick_position(int stick_position_in) {
      stick_position = stick_position_in;
    }

    void get_stick_position() const {
      return stick_position;
    }

    virtual bool lock() = 0;

    virtual bool unlock() = 0;

    virtual void acts() = 0;

    virtual void prints() = 0;

    virtual void erase_moves() = 0;

    virtual void print_moves() = 0;

    virtual void attacks() = 0;

    virtual bool transitions() const = 0;

    virtual bool next(int frame_in) {
      return true;
    }

    virtual bool finishes() const = 0;

    virtual bool end(int frame_in) {
      return true;
    }

    virtual void setsup() = 0;

    virtual void resets() = 0;


  protected:
  // 0 -> invaders, 1 -> flappy, 2 -> dinosaur, 3 -> menu
    int index;
    int exit_index;
    int move_spaces;
    int stick_position;
  
};