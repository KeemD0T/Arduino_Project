#pragma once
#include "icon.h"

class InvadersIcon : public Icon {
  public:
    //CONSTRUCTOR
      InvadersIcon() :
        Icon() {}

    //ACTIVE/INACTIVE
      void active() override {
        drawWithRGB(DARK_PURPLE, RED, AQUA);
      }
    
      void inactive() override {
        drawWithRGB(BLACK, DARK_RED, BLUE);
      }

  private:
    //DRAWS ICON WITH DIFFERENT COLORS
      void drawWithRGB(Color backgroundColorIn, Color bodyColorIn, Color eyesColorIn) {
        
        for (uint8_t row = 0; row < 16; row++) {
          for (uint8_t col = 0; col < 16; col ++) {
            matrix.drawPixel(col, row, backgroundColorIn.to_333());
          }
        }

        for (uint8_t col = 5; col < 11; col++) {
          matrix.drawPixel(col, 2, bodyColorIn.to_333());
        }

        for (uint8_t row = 3; row < 10; row++) {
          for (uint8_t col = 4; col < 12; col++) {
            matrix.drawPixel(col, row, bodyColorIn.to_333());
          }
        }

        for (uint8_t row = 10; row < 13; row++) {
          for (uint8_t col = 4; col < 7; col++) {
            matrix.drawPixel(col, row, bodyColorIn.to_333());
          }
          for (uint8_t col = 9; col < 12; col++) {
            matrix.drawPixel(col, row, bodyColorIn.to_333());
          }
        }

        for (uint8_t row = 4; row < 6; row++) {
          for (uint8_t col = 5; col < 7; col++) {
            matrix.drawPixel(col, row, eyesColorIn.to_333());
          }
          for (uint8_t col = 9; col < 11; col++) {
            matrix.drawPixel(col, row, eyesColorIn.to_333());
          }
        }
      }

};

InvadersIcon invadersIcon;