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
      draw_with_rgb(DARK_PURPLE, DARK_RED, BLUE);\
      Serial.println(F("3"));// FIXME - TESTING
    }

  private:
    void draw_with_rgb(Color backgroup_in, Color body_in, Color eyes_in) {
      Serial.println(F("2"));// FIXME - TESTING
      
      for (int row = 0; row < 16; row++) {
        //Serial.println(F("1"));// FIXME - TESTING
        for (int col = 0; col < 16; col ++) {
          matrix.drawPixel(col, row, backgroup_in.to_333());
          //Serial.println(F("0"));// FIXME - TESTING

        }
      }

      for (int col = 5; col < 11; col++) {
        matrix.drawPixel(col, 2, body_in.to_333());
      }

      for (int row = 3; row < 10; row++) {
        for (int col = 4; col < 12; col++) {
          matrix.drawPixel(col, row, body_in.to_333());
        }
      }

      for (int row = 10; row < 13; row++) {
        for (int col = 4; col < 7; col++) {
          matrix.drawPixel(col, row, body_in.to_333());
        }
        for (int col = 9; col < 12; col++) {
          matrix.drawPixel(col, row, body_in.to_333());
        }
      }

      for (int row = 4; row < 6; row++) {
        for (int col = 5; col < 7; col++) {
          matrix.drawPixel(col, row, eyes_in.to_333());
        }
        for (int col = 9; col < 11; col++) {
          matrix.drawPixel(col, row, eyes_in.to_333());
        }
      }
    }

};