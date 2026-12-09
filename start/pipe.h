#pragma once
#include "config.h"
#include "color.h"

class Pipe {
  public:
    Pipe() {
      x = 0;
      gap_y = GAP_MIN;
    }

    Pipe(int x_arg, int gap_y_arg) {
      x = x_arg;
      gap_y = gap_y_arg;
    }

    void initialize(int x_arg) {
      x = x_arg;
      gap_y = random(GAP_MIN, GAP_MAX + 1);
    }


    int get_x() const {
      return x;
    }
    int get_gap_y() const {
      return gap_y;
    }

    // Moves the Pipe left by one column
    // Modifies: x
    void move() {
      x--;
    }

    // checks if the whole Pipe has moved past the left edge of the screen
    bool is_off_screen() const {
      return x + PIPE_WIDTH - 1 < 0;
    }

    // checks if the pixel at (x_arg, y_arg) is part of the Pipe
    // (inside its columns but outside the opening)
    bool is_solid_at(int x_arg, int y_arg) const {
      bool in_columns = (x_arg >= x) && (x_arg < x + PIPE_WIDTH);
      bool in_gap = (y_arg >= gap_y) && (y_arg < gap_y + GAP_SIZE);
      return in_columns && !in_gap;
    }

    // draws the Pipe
    // calls: draw_with_rgb
    void draw() {
      draw_with_rgb(GREEN);
    }

    // draws black where the Pipe used to be
    // calls: draw_with_rgb
    void erase() {
      draw_with_rgb(BLACK);
    }

  private:
    int x;       // column of the Pipe's left edge
    int gap_y;   // top row of the opening

    // draws every row of the Pipe's columns except the opening
    // (pixels off the screen are ignored by the matrix)
    void draw_with_rgb(Color color) {
      for (int row = 0; row < HEIGHT; row++) {
        if (row < gap_y || row >= gap_y + GAP_SIZE) {
          for (int col = 0; col < PIPE_WIDTH; col++) {
            matrix.drawPixel(x + col, row, color.to_333());
          }
        }
      }
    }
};
