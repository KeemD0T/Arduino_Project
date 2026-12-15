#pragma once
#include "icon.h"
#include "mode.h"

class GameBase : public Mode {
  public:
    //CONSTRUCTOR
      GameBase(uint8_t liveIn) :
        Mode(INDEX_MENU),
        score(SCORE_DEFAULT), 
        lives(liveIn),
        maxLives(liveIn),
        level(LEVEL_DEFAULT) {}

    //GET/SET
      unsigned long getScore() const {
        return score;
      }

      void addScore(unsigned long scoreIn) {
        score += scoreIn;
      }

      void loseScore(unsigned long scoreIn) {
        if (score >= scoreIn) {
          score -= scoreIn;
        }
        else {
          score = SCORE_DEFAULT;
        }
      }
    
      void loseLife() {
        lives--;
      }

      void levelUp() {
        level++;
      }

      void initialize() {
        lives = maxLives;
        level = LEVEL_DEFAULT;
        score = SCORE_DEFAULT;
      }

    //VIRTUAL
      bool startExit() override {
        return lives == 0;
      }

      bool hasTransitionEndedExit(unsigned long frameIn) override {
        if (frameIn == FRAME_DEFAULT + 1) {
          matrix.fillScreen(BLACK.to_333());

          matrix.setCursor(0,0);
          matrix.setTextColor(ORANGE.to_333());
          matrix.setTextSize(STANDARD_SIZE);
          matrix.print("GAME OVER");
        }
        else if (frameIn <= FRAME_DEFAULT + framesAnimation) {
          //WAITING
        }
        else if (frameIn == FRAME_DEFAULT + framesAnimation + 1) {
          matrix.fillScreen(BLACK.to_333());
  
          matrix.setCursor(0,0);
          matrix.setTextColor(BLUE.to_333());
          matrix.print("S");

          matrix.setCursor(0,0);
          matrix.setTextColor(YELLOW.to_333());
          matrix.print(" C");

          matrix.setCursor(0,0);
          matrix.setTextColor(BLUE.to_333());
          matrix.print("  O");

          matrix.setCursor(0,0);
          matrix.setTextColor(YELLOW.to_333());
          matrix.print("   R");

          matrix.setCursor(0,0);
          matrix.setTextColor(BLUE.to_333());
          matrix.print("    E");

          matrix.setTextColor(WHITE.to_333());
          matrix.print(score);

        }
        else if (frameIn <= FRAME_DEFAULT + 2 * framesAnimation) {
          //WAITING
        }
        else {
          return true;
        }

        return false;

      }

  protected:
    unsigned long score;
    uint8_t lives;
    uint8_t max_lives;
    uint8_t level;
    
};


