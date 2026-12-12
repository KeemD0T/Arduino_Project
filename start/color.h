#pragma once
#include "config.h"

class Color {
  public:
    int red;
    int green;
    int blue;
    Color() {
      red = 0;
      green = 0;
      blue = 0;
    }
    Color(int r, int g, int b) {
      red = r;
      green = g;
      blue = b;
    }
    uint16_t to_333() const {
      return matrix.Color333(red, green, blue);
    }

};

// color constants
  const Color BLACK(0, 0, 0);
  const Color RED(4, 0, 0);
  const Color ROSE(3, 2, 2);
  const Color DARK_RED(2, 0, 0);
  const Color ORANGE(6, 1, 0);
  const Color YELLOW(4, 3, 0);
  const Color GREEN(0, 4, 0);
  const Color DARK_GREEN(0, 2, 0);
  const Color BLUE(0, 0, 4);
  const Color DARK_BLUE(0, 0, 1);
  const Color PURPLE(1, 0, 2);
  const Color LIGHT_PURPLE(2, 0, 4);
  const Color DARK_PURPLE(1, 0, 1);
  const Color WHITE(4, 4, 4);
  const Color LIME(2, 4, 0);
  const Color AQUA(0, 4, 4);
  const Color GRAY(2, 2, 2);
  const Color RAINBOW[NUM_COLORS_RAINBOW] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};
  const Color DEFAULT_INVADER_PLAYER_COLOR = WHITE;

