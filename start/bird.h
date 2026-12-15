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

    void flap() {
      velocity = FLAP_RATE;
      hasFlapped = true;
    }

    void fall() {
      velocity -= FALL_RATE;
    }

    void move() {
      y -= velocity;
    }

    int getY() const {
      return y;
    }

    bool didFlap() const {
      return hasFlapped;
    }

    void resetFlap() {
      hasFlapped = false;
    }

    bool isAtRest() {
      return animationType == 0;
    }

    void initialize() {
      y = BIRD_START_HEIGHT;
      velocity = 0;
      anim = 0;
      hasFlapped = false;
    }

    void erase() {
      draw_with_rgb(BLACK);
      change_anim();
    }

    void draw() {
      draw_with_rgb(YELLOW);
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
      void changeAnimationType() {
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