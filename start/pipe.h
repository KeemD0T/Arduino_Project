#pragma once
#include "color.h"

class Pipe {
  public:
    Pipe() :
      x(0),
      y(0),
      gap(0),
      color(WHITE) {}

    void erase() {
      draw_with_rgb(BLACK);
    }

    void draw() {
      draw_with_rgb(color);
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
      randomize_color();
    }   

    void set_gap(int gap_in) {
       gap = in_range(gap_in);
    }

    void randomize_color() {
      int i = random(0, NUM_PIPE_COLORS);

      if (i == 0) {
        color = GREEN;
      }
      else if (i == 1) {
        color = ORANGE;
      }
      else if (i == 2) {
        color = WHITE;
      }
      else if (i == 3) {
        color = PURPLE;
      }
      else if (i == 4) {
        color = AQUA;
      }
      else if (i == 5) {
        color = RED;
      }
      else {
        color = ROSE;
      }

    }

  private:
    int y;
    int x;
    int gap;
    Color color;

    void draw_with_rgb(Color color_in) {
      for (int col = x; col > x - PIPE_WIDTH; col--) {
        matrix.drawPixel(col, y, color_in.to_333());
      }
      
      for (int row = 0; row < y; row++) {
        for (int col = x - 1; col > x - PIPE_WIDTH + 1; col--) {
          matrix.drawPixel(col, row, color_in.to_333());
        }
      }

      for (int col = x; col > x - PIPE_WIDTH; col--) {
        matrix.drawPixel(col, y + gap + 1, color_in.to_333());
      }

      for (int row = y + gap + 1; row < SCREEN_HEIGHT; row++) {
        for (int col = x - 1; col > x - PIPE_WIDTH + 1; col--) {
          matrix.drawPixel(col, row, color_in.to_333());
        }
      }

    }

    int in_range(int gap_in) {
      if (y + gap_in > SCREEN_HEIGHT - PIPE_DISTANCE - 1) {
        return SCREEN_HEIGHT - PIPE_DISTANCE - y - 1;
      }
      else {
        return gap_in;
      }
    }

};