#pragma once
#include "color.h"
#include "config.h"

class FlappyPlayer {
  public:
    FlappyPlayer() {
      y = BIRD_START_HEIGHT;
      velocity = 0;
      anim = 0;
      flapped = false;
    }

    void flap() {
      velocity = FLAP_RATE;
      flapped = true;
    }

    void fall() {
      velocity -= FALL_RATE;
    }

    void move() {
      y -= velocity;
    }

    int get_y() const {
      return y;
    }

    bool did_flap() const {
      return flapped;
    }

    void reset_flap() {
      flapped = false;
    }

    bool is_at_rest() {
      return anim == 0;
    }

    void initialize() {
      y = BIRD_START_HEIGHT;
      velocity = 0;
      anim = 0;
      flapped = false;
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
    int anim;
    bool flapped;

    void draw_with_rgb(Color color_in) {
      if (anim == 0) {
        matrix.drawPixel(BIRD_X, y, color_in.to_333());
        matrix.drawPixel(BIRD_X + 1, y, color_in.to_333());
      }
      else if (anim == 1) {
        matrix.drawPixel(BIRD_X, y + 1, color_in.to_333());
        matrix.drawPixel(BIRD_X + 1, y, color_in.to_333());
      }
      else {
        matrix.drawPixel(BIRD_X, y, color_in.to_333());
        matrix.drawPixel(BIRD_X + 1, y + 1, color_in.to_333());
      }
    }

    void change_anim() {
      if (velocity == 0) {
        anim = 0;
      }
      else if (velocity > 0) {
        anim = 1;
      }
      else {
        anim = 2;
      }
    }

};