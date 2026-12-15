#pragma once
#include "color.h"
#include "config.h"

class Bird {
  public:
    //CONSTRUCTOR
      Bird() :
        y(BIRD_START_HEIGHT),
        velocity(0),
        animationType(0),
        hasFlapped(false) {}

    //GET/SET
      int getY() const {
        return y;
      }

      void move() {
        y -= velocity;
      }

      void fall() {
        velocity -= FALL_RATE;
      }

      bool didFlap() const {
        return hasFlapped;
      }

      void flap() {
        velocity = FLAP_RATE;
        hasFlapped = true;
      }

      bool isAtRest() {
        return velocity == 0;
      }

    //INITIALIZE
      void initialize() {
        y = BIRD_START_HEIGHT;
        velocity = 0;
        animationType = 0;
        hasFlapped = false;
      }

      void resetFlap() {
        hasFlapped = false;
      }

    //ERASE/DRAW
      void erase() {
        drawWithRGB(BLACK);
        updateAnimationType();
      }

      void draw() {
        drawWithRGB(YELLOW);
      }
    
  private:
    int y;
    int velocity;
    uint8_t animationType;
    bool hasFlapped;

    //DRAWS PLAYER WITH COLORIN
      void drawWithRGB(Color colorIn) {
        if (animationType == 0) {
          matrix.drawPixel(BIRD_X, y, colorIn.to_333());
          matrix.drawPixel(BIRD_X + 1, y, colorIn.to_333());
        }
        else if (animationType == 1) {
          matrix.drawPixel(BIRD_X, y + 1, colorIn.to_333());
          matrix.drawPixel(BIRD_X + 1, y, colorIn.to_333());
        }
        else {
          matrix.drawPixel(BIRD_X, y, colorIn.to_333());
          matrix.drawPixel(BIRD_X + 1, y + 1, colorIn.to_333());
        }
      }

    //UPDATING ANIMATION
      void updateAnimationType() {
        if (velocity == 0) {
          animationType = 0;
        }
        else if (velocity > 0) {
          animationType = 1;
        }
        else {
          animationType = 2;
        }
      }

};