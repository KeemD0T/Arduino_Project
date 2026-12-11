#pragma once
#include "icon.h"

class FlappyIcon : public Icon {
  public:
    FlappyIcon() :
      Icon() {}

  void active() override {
    draw_with_rgb(BLUE, YELLOW, ORANGE, WHITE, GREEN);
  }
  
  void inactive() override {
    draw_with_rgb(BLACK, ORANGE, RED, GRAY, DARK_GREEN);
  }

  private:
    void draw_with_rgb(Color background_in, Color body_in, Color beak_in, Color eye_in, Color pupil_in) {
      for (int row = 0; row < 16; row++) {
        for (int col = 16; col < 32; col ++) {
          matrix.drawPixel(col, row, background_in.to_333());
        }
      }

      for (int row = 4; row < 12; row++) {
        for (int col = 2 + 16; col < 13 + 16; col++) {
          matrix.drawPixel(col, row, body_in.to_333());
        }
      }

      matrix.drawPixel(18, 4, background_in.to_333());
      matrix.drawPixel(28, 4, background_in.to_333());
      matrix.drawPixel(18, 11, background_in.to_333());
      matrix.drawPixel(28, 11, background_in.to_333());

      for (int row = 7; row < 10; row++) {
        for (int col = 9 + 16; col < 14 + 16; col++) {
          matrix.drawPixel(col, row, beak_in.to_333());
        }
      }

      for (int row = 5; row < 9; row++) {
        for (int col = 5 + 16; col < 9 + 16; col++) {
          matrix.drawPixel(col, row, eye_in.to_333());
        }
      }

      for (int row = 6; row < 9; row++) {
        for (int col = 6 + 16; col < 9 + 16; col++) {
          matrix.drawPixel(col, row, pupil_in.to_333());
        }
      }

    }
  
};