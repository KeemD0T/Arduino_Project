#pragma once
#include <gamma.h>
#include <RGBmatrixPanel.h>
#include <Adafruit_GFX.h>




class Screen : public Adafruit_GFX {
  public:
    Screen(RGBmatrixPanel &widePanel) : Adafruit_GFX(32, 32), panel(widePanel) {
      // panel.fillScreen(panel.Color333(3,0,0));
      // delay(1000); // FIXME
    }

    void begin() {
      panel.begin();
    }

    uint16_t Color333(uint8_t red, uint8_t green, uint8_t blue) {
      return panel.Color333(red, green, blue);
    }

    void drawPixel(int16_t x, int16_t y, uint16_t color) override {
      if (!((x > 31 || x < 0) || (y > 31 || y < 0))) {
        if (y > 15) {
          y = y - 16;
          if (y >= 8) {
            y = y + 8;
          }
          panel.drawPixel(x + 32, y - 16, color);
        } else {
          if (y >= 8) {
            y = y + 8;
          }
          panel.drawPixel(x, y, color);
        }
      }
    }

    void fillScreen(uint16_t color) override {
      panel.fillScreen(color);
    }

  private:
    RGBmatrixPanel &panel;
};

