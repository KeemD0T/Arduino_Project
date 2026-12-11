#pragma once
#include "icon.h"

class FlappyIcon : public Icon {
  public:
    FlappyIcon() :
      Icon() {}

  void active() override {
    draw_with_rgb(BLUE, YELLOW, ORANGE, WHITE);
  }
  
  void inactive() override {
    draw_with_rgb(BLACK, ORANGE, RED, GRAY);
  }

  private:
    void draw_with_rgb(Color backgroup_in, Color body_in, Color beak_in, Color eye_in) {
      for (int row = 0; row < 16; row++) {
        for (int col = 16; col < 32; col ++) {
          matrix.drawPixel(col, row, backgroup_in.to_333());
        }
      }

      for (int row = 4; row < 12; row++) {
        for (int col = 2 + 16; col < 13 + 16; col++) {
          matrix.drawPixel(col, row, body_in.to_333());
        }
      }

      for (int row = 7; row < 10; row++) {
        for (int col = 9 + 16; col < 14 + 16; col++) {
          matrix.drawPixel(col, row, beak_in.to_333());
        }
      }

      for (int row = 6; row < 8; row++) {
        for (int col = 6 + 16; col < 8 + 16; col++) {
          matrix.drawPixel(col, row, eye_in.to_333());
        }
      }

    }
  
};