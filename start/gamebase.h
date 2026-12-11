#pragma once
#include "icon.h"
#include "mode.h"
#include "helpers.h"

class GameBase : public Mode {
  public:
    GameBase(int live_in, int index_in, int exit_index_in, int dividers_in) :
      Mode(index_in, exit_index_in, dividers_in),
      score(0), 
      lives(live_in),
      max_lives(live_in),
      level(1) {}
   
    int get_score() const {
      return score;
    }

    void add_score(int score_in) {
      score += score_in;
    }

    void lose_score(int score_in) {
      if (score >= score_in) {
        score -= score_in;
      }
      else {
        score = 0;
      }
    }
    
    void lose_life() {
      lives--;
    }

    void level_up() {
      level++;
    }

    void erase_score() {
      score = 0;
    }

    void initialize() {
      lives = max_lives;
      level = 1;
      erase_score();
    }

    bool start_exit() override {
      return lives == 0;
    }

    bool exit_transition_ended(int frame_in) override {
      if (frame_in == 0) {
        matrix.fillScreen(BLACK.to_333());
        reset_cursor(); 
        matrix.setTextColor(ORANGE.to_333());
        matrix.setTextSize(STANDARD_SIZE);
        matrix.print("GAME ");
        matrix.print("OVER");
      }
      else if (frame_in < ANIMATION_FRAMES) {
        // waiting
      }
      else if (frame_in <= 2 * ANIMATION_FRAMES) {
        matrix.fillScreen(BLACK.to_333());
        matrix.setTextSize(STANDARD_SIZE);

        reset_cursor();
        matrix.setTextColor(RAINBOW[((frame_in - ANIMATION_FRAMES) / RAINBOW_SPEED + 0) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("S");

        reset_cursor();
        matrix.setTextColor(RAINBOW[((frame_in - ANIMATION_FRAMES) / RAINBOW_SPEED + 1) % NUM_COLORS_RAINBOW].to_333());
        matrix.print(" C");

        reset_cursor();
        matrix.setTextColor(RAINBOW[((frame_in - ANIMATION_FRAMES) / RAINBOW_SPEED + 2) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("  O");

        reset_cursor();
        matrix.setTextColor(RAINBOW[((frame_in - ANIMATION_FRAMES) / RAINBOW_SPEED + 3) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("   R");

        reset_cursor();
        matrix.setTextColor(RAINBOW[((frame_in - ANIMATION_FRAMES) / RAINBOW_SPEED + 4) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("    E");

        matrix.setTextColor(WHITE.to_333());
        matrix.print( (frame_in - ANIMATION_FRAMES) * (score) / ANIMATION_FRAMES);

      }
      else if ( frame_in < 3 * ANIMATION_FRAMES ) {
        //waiting
      }
      else {
        return true;
      }

      return false;

    }

  protected:
    int score;
    int lives;
    int max_lives;
    int level;
    
};


