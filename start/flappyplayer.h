#pragma once
#include "color.h"
#include "config.h"

class FlappyPlayer {
  public:
    FlappyPlayer() {
      y = BIRD_START_HEIGHT;
      velocity = 0;
    }

    void flap() {
      velocity += FLAP_RATE + FALL_RATE;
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

    void initialize() {
      y = BIRD_START_HEIGHT;
      velocity = 0;
    }

    void erase() {
      draw_with_rgb(BLACK);
    }

    void draw() {
      draw_with_rgb(YELLOW);
    }
    
  private:
    int y;
    int velocity;

    void draw_with_rgb(Color color_in) {
      for (int row = y; row > y - BIRD_HEIGHT; row--) {
        for (int col = 1; col < BIRD_WIDTH + 1; col++) {
          matrix.drawPixel(col, row, color_in.to_333());
        }
      }
    }

};