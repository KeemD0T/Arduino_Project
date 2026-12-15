#pragma once
#include "config.h"
#include "color.h"

class CannonBall {
  public:
    //CONSTRUCTOR
      CannonBall() :
        x(0),
        y(0),
        hasBeenFired(false),
        hasHitInvader(false) {}
    
    //GET/SET
      uint8_t getX() const {
        return x;
      }

      uint8_t getY() const {
        return y;
      }

      void move() {  
        y--;
      }

      bool hasBeenStopped() const {
        return y == 0 || hasHitInvader;
      }

      void hits() {
        hasHitInvader = true;
      }

      bool isInAir() const {
        return hasBeenFired;
      }
      
      void fire(uint8_t xIn) {
        x = xIn;
        y = PLAYER_HEIGHT - 3;
        hasBeenFired = true;
      }

    //INITIALIZE
      void initialize() {
        x = 0;
        y = 0;
        hasBeenFired = false;
        hasHitInvader = false;
      }

    //ERASE/DRAW
      void erase() {
        matrix.drawPixel(x, y, BLACK.to_333());
        matrix.drawPixel(x, y + 1, BLACK.to_333());
      }

      void draw() {
        matrix.drawPixel(x, y, YELLOW.to_333());
        matrix.drawPixel(x, y + 1, YELLOW.to_333());
      }

  private:
    uint8_t x;
    uint8_t y;
    bool hasBeenFired;
    bool hasHitInvader;
};
