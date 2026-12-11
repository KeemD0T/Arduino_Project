#pragma once
#include "color.h"
#include "config.h"

class Pipe {
  public:
    Pipe() {
      x = 0;
      y = 0;
      gap = 0;
    }

    void erase() {
      draw_with_rgb(BLACK);
    }

    void draw() {
      draw_with_rgb(GREEN);
    }

    void move() {
      x--;
    }

    int get_x() const {
      return x;
    }

    int get_y() const {
      return y;
    }

    int get_gap() const {
      return gap;
    }

    bool is_off_screen() const {
      return x == -1;
    }

    void initialize(int y_in) {
      x = START_PIPE_X;
      y = y_in;
    }   

    void set_gap(int gap_in) {
       gap = in_range(gap_in);
    }

  private:
    int y;
    int x;
    int gap;

    void draw_with_rgb(Color color_in) {
      for (int col = x - 3; col <= x; col++) {
        matrix.drawPixel(col, y, color_in.to_333());
      }
      
      for (int row = 0; row < y; row++) {
        for (int col = x - 2; col <= x - 1; col++) {
          matrix.drawPixel(col, row, color_in.to_333());
        }
      }

      for (int col = x - 3; col <= x; col++) {
        matrix.drawPixel(col, y + gap + 1, color_in.to_333());
      }

      for (int row = y + gap + 1 + 1; row < 16; row++) {
        for (int col = x - 2; col <= x - 1; col++) {
          matrix.drawPixel(col, row, color_in.to_333());
        }
      }

    }

    int in_range(int gap_in) {
      if (y + gap_in > SCREEN_HEIGHT - PIPE_DISTANCE - 1) {
        return SCREEN_HEIGHT - PIPE_DISTANCE - y - 1;
      }
      else if (gap_in < MIN_GAP) {
        return MIN_GAP;
      }
      else {
        return gap_in;
      }
    }

};