#pragma once
#include "config.h"

class Invader {
  public:
    // Constructors
    Invader() {
      x = 0;
      y = 0;
      strength = HAS_NO_STRENGTH;
    }
    // sets values for private date members x and y
    Invader(int xIn, int yIn) {
      x = xIn;
      y = yIn;
      strength = HAS_NO_STRENGTH;
    }
    // sets values for private data members
    Invader(int xIn, int yIn, int strengthIn) {
      x = xIn;
      y = yIn;
      strength = strengthIn;
    }
    // sets values for private data members
    void initialize(int xIn, int yIn, int strengthIn) {
      x = xIn;
      y = yIn;
      strength = strengthIn;
    }

    // getters
    int getX() const {
      return x;
    }
    int getY() const {
      return y;
    }
    int getStrength() const {
      return strength;
    }

    void removeStrength() {
      strength = 0;
    }

    // Moves the Invader down the screen by one row
    // Modifies: y
    void move() {
      y++;
    }

    // draws the Invader if its strength is greater than 0
    // calls: draw_with_rgb
    void draw() {
      if (strength == 1) {
        drawWithRGB(RED, BLUE);
      }
      else if (strength == 2) {
        drawWithRGB(ORANGE, BLUE);
      }
      else if (strength == 3) {
        drawWithRGB(YELLOW, BLUE);
      }
      else if (strength == 4) {
        drawWithRGB(GREEN, BLUE);
      }
      else if (strength == 5) {
        drawWithRGB(BLUE, BLUE);
      }
      else if (strength == 6) {
        drawWithRGB(PURPLE, BLUE);
      }
      else if (strength == 7) {
        drawWithRGB(WHITE, BLUE);
      }
    }

    // draws black where the Invader used to be
    // calls: draw_with_rgb
    void erase() {
      drawWithRGB(BLACK, BLACK);
    }

    // Invader is hit by a Cannonball.
    // Modifies: strength
    // calls: draw, erase
    void hit() {
      strength--;
      if (strength <= 0) {
        erase();
      }
      else {
        draw();
      }
    }

  private:
    int x;
    int y;
    int strength;

    // draws the Invader
    void drawWithRGB(Color bodyColor, Color eyeColor) {
      matrix.drawPixel(x + 1, y, bodyColor.to_333());
      matrix.drawPixel(x + 2, y, bodyColor.to_333());

      matrix.drawPixel(x, y + 1, bodyColor.to_333());
      matrix.drawPixel(x + 1, y + 1, eyeColor.to_333());
      matrix.drawPixel(x + 2, y + 1, eyeColor.to_333());
      matrix.drawPixel(x + 3, y + 1, bodyColor.to_333());

      matrix.drawPixel(x, y + 2, bodyColor.to_333());
      matrix.drawPixel(x + 1, y + 2, bodyColor.to_333());
      matrix.drawPixel(x + 2, y + 2, bodyColor.to_333());
      matrix.drawPixel(x + 3, y + 2, bodyColor.to_333());

      matrix.drawPixel(x, y + 3, bodyColor.to_333());
      matrix.drawPixel(x + 3, y + 3, bodyColor.to_333());
    }
};

