#pragma once
#include "icon.h"

class FlappyIcon : public Icon {
  public:
    FlappyIcon() :
      Icon() {}

  void active() override {
    draw_with_rgb(BLUE, YELLOW, GREEN);
  }
  
  void inactive() override {
    draw_with_rgb(DARK_BLUE, ORANGE, BLACK);
  }

  private:
    void draw_with_rgb(Color backgroup_in, Color body_in, Color eyes_in) {
      for (int row = 0; row < 16; row++) {
        for (int col = 16; col < 32; col ++) {
          matrix.drawPixel(col, row, backgroup_in.to_333());
        }
      }
    }
  
};