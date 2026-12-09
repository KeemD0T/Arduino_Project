#pragma once
#include "color.h"
#include "config.h"

class Frame {
  public:
    Frame() {
      fill(BLACK);
    }

    Frame(Color color_in) {
      fill(color_in);
    }

    void paint(Color color_in, int row_in, int col_in)  {
      frame[row_in][col_in] = color_in;
    }

    void fill(Color color_in) {
      for (int row = 0; row < ROWS_ICON; row++) {
        for (int col = 0; col < COLS_ICON; col++) {
          paint(color_in, row, col);
        }
      }
    }

    void draw(int slot_in) {
      for (int row = 0; row < ROWS_ICON; row++) {
        for (int col = 0; col < COLS_ICON; col++) {
          matrix.drawPixel(row, col + slot_in * (COLS_ICON + 1), frame[row][col].to_333());
        }
      } 
    }

  private:
    Color frame[ROWS_ICON][COLS_ICON];
};