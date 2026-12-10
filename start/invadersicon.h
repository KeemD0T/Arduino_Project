#pragma once
#include "icon.h"

class InvadersIcon : public Icon {
  public:
    InvadersIcon() :
      Icon() {}
  
    void draw() override {

      int shift = 0;

      Color main = RED;
      Color comp = AQUA;
      Color back = PURPLE;

      if (frame_num % 2 != 0) {
        if (frame_num == 1) {
          shift = -1;
        }
        else {
          shift = 2;
        }
      }

      if (frame_num == IDOL_FRAME) {
        main = DARK_RED;
        comp = BLUE;
        back = DARK_PURPLE;
      }

      for (int row = 0; row < 16; row++) {
        for (int col = 0; col < 11; col ++) {
          matrix.drawPixel(row, col, back.to_333());
        }
      }


      for (int col = 2; col < 8; col++) {
        matrix.drawPixel(2 + shift, col, main.to_333());
      }

      for (int row = 3; row < 10; row++) {
        for (int col = 1; col < 9; col++) {
          matrix.drawPixel(row + shift, col, main.to_333());
        }
      }

      for (int row = 10; row < 13; row++) {
        for (int col = 1; col < 4; col++) {
          matrix.drawPixel(row + shift, col, main.to_333());
        }
        for (int col = 7; col < 10; col++) {
          matrix.drawPixel(row + shift, col, main.to_333());
        }
      }

      for (int col = 2; col < 4; col++) {
        matrix.drawPixel(4 + shift, col, comp.to_333());
      }
      for (int col = 6; col < 8; col++) {
        matrix.drawPixel(4 + shift, col, comp.to_333());
      }

    }

};