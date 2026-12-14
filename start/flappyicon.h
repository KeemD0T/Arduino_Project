#pragma once
#include "icon.h"

class FlappyIcon : public Icon {
  public:
    //CONSTRUCTOR
      FlappyIcon() :
        Icon() {}

    //ACTIVE/INACTIVE
      void active() override {
        drawWithRGB(BLUE, YELLOW, ORANGE, WHITE, GREEN);
      }
      
      void inactive() override {
        drawWithRGB(BLACK, ORANGE, RED, GRAY, DARK_GREEN);
      }

  private:
    //DRAWS ICON WITH DIFFERENT COLORS
      void drawWithRGB(Color backgroundIn, Color bodyIn, Color beakIn, Color eyeIn, Color pupilIn) {
        for (uint8_t row = 0; row < SCREEN_HEIGHT / 2; row++) {
          for (uint8_t col = SCREEN_WIDTH / 2; col < SCREEN_WIDTH; col ++) {
            matrix.drawPixel(col, row, backgroundIn.to_333());
          }
        }

        for (uint8_t row = 4; row < 12; row++) {
          for (uint8_t col = 2 + SCREEN_WIDTH / 2; col < 13 + SCREEN_WIDTH / 2; col++) {
            matrix.drawPixel(col, row, bodyIn.to_333());
          }
        }

        matrix.drawPixel(18, 4, backgroundIn.to_333());
        matrix.drawPixel(28, 4, backgroundIn.to_333());
        matrix.drawPixel(18, 11, backgroundIn.to_333());
        matrix.drawPixel(28, 11, backgroundIn.to_333());

        for (uint8_t row = 7; row < 10; row++) {
          for (uint8_t col = 9 + SCREEN_WIDTH / 2; col < 14 + SCREEN_WIDTH / 2; col++) {
            matrix.drawPixel(col, row, beakIn.to_333());
          }
        }

        for (uint8_t row = 5; row < 9; row++) {
          for (uint8_t col = 5 + SCREEN_WIDTH / 2; col < 9 + SCREEN_WIDTH / 2; col++) {
            matrix.drawPixel(col, row, eyeIn.to_333());
          }
        }

        for (uint8_t row = 6; row < 9; row++) {
          for (uint8_t col = 6 + SCREEN_WIDTH / 2; col < 9 + SCREEN_WIDTH / 2; col++) {
            matrix.drawPixel(col, row, pupilIn.to_333());
          }
        }

        for (uint8_t row = 7; row < 9; row++) {
          for (uint8_t col = 7 + SCREEN_WIDTH / 2; col < 9 + SCREEN_WIDTH / 2; col++) {
            matrix.drawPixel(col, row, BLACK.to_333());
          }
        }

      }
  
};