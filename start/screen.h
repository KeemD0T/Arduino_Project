#pragma once
#include <gamma.h>
#include <RGBmatrixPanel.h>
#include <Adafruit_GFX.h>
#include "config.h"

RGBmatrixPanel wideScreen(A, B, C, CLK, LAT, OE, false, 64);

class Screen : public Adafruit_GFX {
  public:
    Screen(RGBmatrixPanel &display) : Adafruit_GFX(32, 32), panel(display) {}

    void drawPixel(uint8_t x, uint8_t y, uint16_t color) override {
      if (!((x > 31 || x < 0) || (y > 31 || y < 0))) {
        if (y > 15) {
          panel.drawPixel(x + 32, y - 16, color);
        } else {
          panel.drawPixel(x, y, color);
        }
      }
    }

  private:
    RGBmatrixPanel panel;
};

