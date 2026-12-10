#pragma once
#include "icon.h"

class InvadersIcon : public Icon {
  public:
    InvadersIcon() :
      Icon() {}
  
    void inactive() override {
      for (int row = 0; row < 16; row++) {
        for (int col = 0; col < 17; col ++) {
          matrix.drawPixel(row, col, PURPLE.to_333());
        }
      }

      for (int col = 5; col < 11; col++) {
        matrix.drawPixel(2, col, RED.to_333());
      }

      for (int row = 3; row < 10; row++) {
        for (int col = 4; col < 12; col++) {
          matrix.drawPixel(row, col, RED.to_333());
        }
      }

      for (int row = 10; row < 13; row++) {
        for (int col = 4; col < 7; col++) {
          matrix.drawPixel(row, col, RED.to_333());
        }
        for (int col = 10; col < 13; col++) {
          matrix.drawPixel(row, col, RED.to_333());
        }
      }

      for (int col = 5; col < 7; col++) {
        matrix.drawPixel(4, col, AQUA.to_333());
      }
      for (int col = 9; col < 11; col++) {
        matrix.drawPixel(4, col, AQUA.to_333());
      }

    }

    void active() override {
     for (int row = 0; row < 16; row++) {
        for (int col = 0; col < 17; col ++) {
          matrix.drawPixel(row, col, DARK_PURPLE.to_333());
        }
      }

      for (int col = 5; col < 11; col++) {
        matrix.drawPixel(2, col, DARK_RED.to_333());
      }

      for (int row = 3; row < 10; row++) {
        for (int col = 4; col < 12; col++) {
          matrix.drawPixel(row, col, DARK_RED.to_333());
        }
      }

      for (int row = 10; row < 13; row++) {
        for (int col = 4; col < 7; col++) {
          matrix.drawPixel(row, col, DARK_RED.to_333());
        }
        for (int col = 10; col < 13; col++) {
          matrix.drawPixel(row, col, DARK_RED.to_333());
        }
      }

      for (int col = 5; col < 7; col++) {
        matrix.drawPixel(4, col, BLUE.to_333());
      }
      for (int col = 9; col < 11; col++) {
        matrix.drawPixel(4, col, BLUE.to_333());
      }
    }

};