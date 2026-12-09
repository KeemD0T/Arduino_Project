#pragma once
#include "config.h"
#include "color.h"

class Bird {
  public:
    Bird() {
      x = BIRD_X;
      reset();
    }

    // puts the Bird back in the middle of the screen, not moving
    // Modifies: y, velocity
    void reset() {
      y = (HEIGHT / 2 - BIRD_SIZE / 2) * Y_SCALE;
      velocity = 0;
    }

    // getters (pixel coordinates of the Bird's top-left corner)
    int get_x() const {
      return x;
    }
    int get_y() const {
      return y / Y_SCALE;
    }

    // the Bird jumps upward
    // Modifies: velocity
    void flap() {
      velocity = FLAP_VELOCITY;
    }

    // one frame of gravity: speeds up the fall, then moves the Bird
    // the top of the screen stops the Bird instead of killing it
    // Modifies: velocity, y
    void fall() {
      velocity += GRAVITY;
      if (velocity > MAX_FALL_SPEED) {
        velocity = MAX_FALL_SPEED;
      }
      y += velocity;
      if (y < 0) {
        y = 0;
        velocity = 0;
      }
    }

    // checks if the Bird has fallen past the bottom of the screen
    bool hit_ground() const {
      return get_y() + BIRD_SIZE - 1 > MAX_Y;
    }

    // draws the Bird
    // calls: draw_with_rgb
    void draw() {
      draw_with_rgb(YELLOW, ORANGE);
    }

    // draws black where the Bird used to be
    // calls: draw_with_rgb
    void erase() {
      draw_with_rgb(BLACK, BLACK);
    }

  private:
    int x;
    int y;          // in hundredths of a pixel (see Y_SCALE in config.h)
    int velocity;   // hundredths of a pixel per frame, positive = down

    // draws the Bird: a 2x2 yellow body with an orange beak
    // on the bottom-right (front) pixel
    void draw_with_rgb(Color body_color, Color beak_color) {
      int pixel_y = get_y();
      matrix.drawPixel(x, pixel_y, body_color.to_333());
      matrix.drawPixel(x + 1, pixel_y, body_color.to_333());
      matrix.drawPixel(x, pixel_y + 1, body_color.to_333());
      matrix.drawPixel(x + 1, pixel_y + 1, beak_color.to_333());
    }
};
