#pragma once
#include "color.h"

class Pipe {
  public:
    //CONSTRUCTOR
      Pipe() :
        x(START_PIPE_X),
        y(PIPE_DISTANCE),
        gap(MIN_GAP),
        color() {}

    //GET/SET
      uint8_t getX() const {
        return x;
      }

      bool isOffScreen() const {
        return x == 0;
      }

      void move() {
        x--;
      }

      uint8_t getY() const {
        return y;
      }

      uint8_t getGap() const {
        return gap;
      }

      void setGap(uint8_t gapIn) {
        gap = inRange(gapIn);
      }

    //INITIALIZE
      void initialize(uint8_t yIn) {
        x = START_PIPE_X;
        y = yIn;
        randomizeColor();
      }   

    //ERASE/DRAW
      void erase() {
        drawWithRGB(BLACK);
      }

      void draw() {
        drawWithRGB(color);
      }

  private:
    uint8_t y;
    int x;
    uint8_t gap;
    Color color;

    //UPDATES COLOR OF PIPE
      void randomizeColor() {
        uint8_t i = random(0, NUM_PIPE_COLORS);

        if (i == 0) {
          color = GREEN;
        }
        else if (i == 1) {
          color = ORANGE;
        }
        else if (i == 2) {
          color = WHITE;
        }
        else if (i == 3) {
          color = PURPLE;
        }
        else if (i == 4) {
          color = AQUA;
        }
        else if (i == 5) {
          color = RED;
        }
        else {
          color = ROSE;
        }

      }

    //DRAWS PIPE
      void drawWithRGB(Color colorIn) {
        for (int col = x; col > x - PIPE_WIDTH; col--) {
          matrix.drawPixel(col, y, color_in.to_333());
        }
        
        for (uint8_t row = 0; row < y; row++) {
          for (int col = x - 1; col > x - PIPE_WIDTH + 1; col--) {
            matrix.drawPixel(col, row, color_in.to_333());
          }
        }

        for (int col = x; col > x - PIPE_WIDTH; col--) {
          matrix.drawPixel(col, y + gap + 1, color_in.to_333());
        }

        for (uint8_t row = y + gap + 1; row < SCREEN_HEIGHT; row++) {
          for (int col = x - 1; col > x - PIPE_WIDTH + 1; col--) {
            matrix.drawPixel(col, row, color_in.to_333());
          }
        }

      }

    //ENSURES GAP IS SMALL ENOUGH
      uint8_t inRange(uint8_t gapIn) {
        if (y + gap_in > SCREEN_HEIGHT - PIPE_DISTANCE - 1) {
          return SCREEN_HEIGHT - PIPE_DISTANCE - y - 1;
        }
        else {
          return gapIn;
        }
      }

};