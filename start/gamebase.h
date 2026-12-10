#pragma once
#include "icon.h"
#include "mode.h"
#include "color.h"
#include "config.h"
#include "helpers.h"

class GameBase : public Mode {
  public:
    GameBase(int live_in, int index_in, int exit_index_in, int dividers_in, Icon icon_in) :
      Mode(index_in, exit_index_in, dividers_in),
      score(0), 
      lives(live_in),
      max_lives(live_in),
      level(0),
      icon(icon_in) {}
   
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

    Icon get_icon() const {
      return icon;
    }

    bool next(int frame_in) override {
  
      if (frame_in == 0) {  
        matrix.fillScreen(BLACK);
        reset_cursor();

        message("Level", BLUE);
        message(level, WHITE);
      }
      else if (frame_in < ANIMATION_FRAMES) {
        // waiting
      }
      else if (frame_in == ANIMATION_FRAMES) {
        matrix.fillScreen(BLACK);
        reset_cursor();

        message("Lives", GREEN);
        message(lives, WHITE);
      }
      else if (frame_in < 2 * ANIMATION_FRAMES) {
        // waiting
      }
      else {
        return true;
      }

      return false;

    }

    bool finish() override {
      return lives == 0;
    }

    bool end(int frame_in) override {
      if (frame_in == 0) {
        matrix.fillScreen(BLACK);
        reset_cursor(); 
        message("Game", RED);
        message("Over", RED);
      }
      else if (frame_in < ANIMATION_FRAMES) {
        // waiting
      }
      else if (frame_in <= 2 * ANIMATION_FRAMES) {
        matrix.fillScreen(BLACK);

        reset_cursor();
        message("S", RAINBOW[(frame_in - ANIMATION_FRAMES + 0) % NUM_COLORS_RAINBOW]);

        reset_cursor();
        message(" C", RAINBOW[(frame_in - ANIMATION_FRAMES + 1) % NUM_COLORS_RAINBOW]);

        reset_cursor();
        message("  O", RAINBOW[(frame_in - ANIMATION_FRAMES + 2) % NUM_COLORS_RAINBOW]);

        reset_cursor();
        message("   R", RAINBOW[(frame_in - ANIMATION_FRAMES + 3) % NUM_COLORS_RAINBOW]);

        reset_cursor();
        message("    E", RAINBOW[(frame_in - ANIMATION_FRAMES + 4) % NUM_COLORS_RAINBOW]);

        reset_cursor();
        message("     !", RAINBOW[(frame_in - ANIMATION_FRAMES + 5) % NUM_COLORS_RAINBOW]);

        message((frame_in - ANIMATION_FRAMES) * score / ANIMATION_FRAMES, WHITE);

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
    Icon icon;
    int score;
    int lives;
    int max_lives;
    int level;
    
};


