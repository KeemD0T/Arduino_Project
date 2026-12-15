#pragma once
#include "config.h"

class Invader {
  public:
    //CONSTRUCTOR
      Invader() :
        x(0),
        y(0),
        strength(HAS_NO_STRENGTH) {}

    //GET/SET
      uint8_t getX() const {
        return x;
      }

      uint8_t getY() const {
        return y;
      }

      void move() {
        y++;
      }

      uint8_t getStrength() const {
        return strength;
      }

      void removeStrength() {
        strength = 0;
      }

      void hit() {
        strength--;
        if (strength == 0) {
          erase();
        }
        else {
          draw();
        }
      }

    //INITIALIZE
      void initialize(uint8_t xIn, uint8_t yIn, uint8_t strengthIn) {
        x = xIn;
        y = yIn;
        strength = strengthIn;
      }

    //ERASE/DRAW
      void erase() {
        drawWithRGB(BLACK, BLACK);
      }
  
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

  private:
    uint8_t x;
    uint8_t y;
    uint8_t strength;

    //DRAWS INVADER WITH BODYCOLORIN AND EYECOLORIN
      void drawWithRGB(Color bodyColorIn, Color eyeColorIn) {
        matrix.drawPixel(x + 1, y, bodyColorIn.to_333());
        matrix.drawPixel(x + 2, y, bodyColorIn.to_333());

        matrix.drawPixel(x, y + 1, bodyColorIn.to_333());
        matrix.drawPixel(x + 1, y + 1, eyeColorIn.to_333());
        matrix.drawPixel(x + 2, y + 1, eyeColorIn.to_333());
        matrix.drawPixel(x + 3, y + 1, bodyColorIn.to_333());

        matrix.drawPixel(x, y + 2, bodyColorIn.to_333());
        matrix.drawPixel(x + 1, y + 2, bodyColorIn.to_333());
        matrix.drawPixel(x + 2, y + 2, bodyColorIn.to_333());
        matrix.drawPixel(x + 3, y + 2, bodyColorIn.to_333());

        matrix.drawPixel(x, y + 3, bodyColorIn.to_333());
        matrix.drawPixel(x + 3, y + 3, bodyColorIn.to_333());
      }
};

