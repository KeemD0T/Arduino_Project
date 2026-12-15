#pragma once

class Shooter{
   public:
    //CONSTRUCTOR
      Shooter() :
        color(WHITE),
        hasBeenHit(false),
        hasEliminatedAll(false) {}
    
    //GET/SET
      Color getColor() const {
        return color;
      }

      void setColor(Color colorIn) {
        color = colorIn;
      }

      bool gotHit() const {
        return hasBeenHit;
      }

      void becomesHit() {
        hasBeenHit = true;
      }

      bool hasWon() const {
        return hasEliminatedAll;
      }

      void wins() {
        hasEliminatedAll = true;
      }

    //INITIALIZE
      void initialize() {
        color = WHITE;
        hasBeenHit = false;
        hasEliminatedAll = false;
      }

      void next() {
        hasBeenHit = false;
        hasEliminatedAll = false;
      }

    //ERASE/DRAW
      void erase(uint8_t xIn) {
        drawWithRGB(BLACK, xIn);
      }

      void draw(uint8_t xIn) {
        drawWithRGB(color, xIn);
      }

  private:
    Color color;
    bool hasBeenHit;
    bool hasEliminatedAll;

    //DRAWS PLAYER WITH COLORIN AT XIN
      void drawWithRGB(Color colorIn, uint8_t xIn) {
        matrix.drawPixel(xIn, PLAYER_HEIGHT - 1, colorIn.to_333());
        matrix.drawPixel(xIn, PLAYER_HEIGHT, colorIn.to_333());
        matrix.drawPixel(xIn + 1, PLAYER_HEIGHT, colorIn.to_333());
        matrix.drawPixel(xIn - 1, PLAYER_HEIGHT, colorIn.to_333());
      }
};