#pragma once

class InvadersPlayer{
   public:
    //CONSTRUCTOR
      InvadersPlayer() :
        color(DEFAULT_INVADER_PLAYER_COLOR),
        isHit(false),
        eliminatedAll(false) {}
    
    //GET/SET
      Color getColor() const {
        return color;
      }

      void setColor(Color colorIn) {
        color = colorIn;
      }

      bool gotHit() const {
        return hit;
      }

      void becomesHit() {
        hit = true;
      }

      bool hasWon() const {
        return eliminatedAll;
      }

      void wins() {
        eliminatedAll = true;
      }

      void initialize() {
        color = DEFAULT_INVADER_PLAYER_COLOR;
        hit = false;
        eliminated_all = false;
      }

      void next() {
        hit = false;
        eliminated_all = false;
      }

    //ERASE/DRAW
      void erase(int x_in) {
        drawWithRGB(BLACK, x_in);
      }

      void draw(int xIn) {
        drawWithRGB(color, xIn);
      }

  private:
    Color color;
    bool hit;
    bool eliminated_all;

    //DRAWS PLAYER WITH COLORIN AT XIN
      void drawWithRGB(Color colorIn, int xIn) {
        matrix.drawPixel(xIn, PLAYER_HEIGHT - 1, colorIn.to_333());
        matrix.drawPixel(xIn, PLAYER_HEIGHT, colorIn.to_333());
        matrix.drawPixel(xIn + 1, PLAYER_HEIGHT, colorIn.to_333());
        matrix.drawPixel(xIn - 1, PLAYER_HEIGHT, colorIn.to_333());
      }
};