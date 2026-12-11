// #include <gamma.h>
// #include <RGBmatrixPanel.h>
// #include <Adafruit_GFX.h>
#pragma once
#include "config.h"
#include "color.h"

class CannonBall {
  public:
    CannonBall() {
      x = 0;
      y = 0;
      fired = false;
    }
    
    // resets private data members to initial values
    void reset() {
      erase();
      fired = false;
      hit = false;
      x = 0;
      y = 0;
    }
    
    // getters
    int get_x() const {
      return x;
    }
    int get_y() const {
      return y;
    }

    bool has_been_stopped() const {
      return y == -1 || hit;
    }

    bool has_been_fired() const {
      return fired;
    }

    void hits() {
      hit = true;
    }
    
    // sets private data members
    void fire(int x_in) {
      x = x_in;
      y = PLAYER_HEIGHT - 3;
      fired = true;
    }
    
    // moves the Cannonball and detects if it goes off the screen
    // Modifies: y, fired
    void move() {  
      y--;
    }
    
    // // resets private data members to initial values
    // void reset() {
    //   x = 0;
    //   y = 0;
    //   fired = false;
    //   hit = false;
    // }
    
    // draws the Cannonball, if it is fired
    void draw() {
      matrix.drawPixel(x, y, YELLOW.to_333());
      matrix.drawPixel(x, y + 1, YELLOW.to_333());
    }
    
    // draws black where the Cannonball used to be
    void erase() {
      matrix.drawPixel(x, y, BLACK.to_333());
      matrix.drawPixel(x, y + 1, BLACK.to_333());
    }

  private:
    int x;
    int y;
    bool fired;
    bool hit;
};
