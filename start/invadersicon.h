#pragma once
#include "icon.h"

class InvadersIcon : public Icon {
  public:
    InvadersIcon() :
      Icon() {}

    void active() override {
      draw_with_rgb(PURPLE, RED, AQUA);
    }
  
    void inactive() override {
      draw_with_rgb(DARK_PURPLE, DARK_RED, BLUE);
    }

  private:
    void draw_with_rgb(Color backgroup_in, Color body_in, Color eyes_in) {
      for (int row = 0; row < 16; row++) {
        for (int col = 0; col < 17; col ++) {
          matrix.drawPixel(row, col, backgroup_in.to_333());
        }
      }

      for (int col = 5; col < 11; col++) {
        matrix.drawPixel(2, col, body_in.to_333());
      }

      for (int row = 3; row < 10; row++) {
        for (int col = 4; col < 12; col++) {
          matrix.drawPixel(row, col, body_in.to_333());
        }
      }

      for (int row = 10; row < 13; row++) {
        for (int col = 4; col < 7; col++) {
          matrix.drawPixel(row, col, body_in.to_333());
        }
        for (int col = 10; col < 13; col++) {
          matrix.drawPixel(row, col, body_in.to_333());
        }
      }

      for (int col = 5; col < 7; col++) {
        matrix.drawPixel(4, col, eyes_in.to_333());
      }
      for (int col = 9; col < 11; col++) {
        matrix.drawPixel(4, col, eyes_in.to_333());
      }
    }

};