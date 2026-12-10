#pragma once
#include "icon.h"
#include "mode.h"
#include "color.h"
#include "config.h"
#include "helpers.h"

class GameBase : public Mode {
  public:
    GameBase(int live_in, int index_in, int exit_index_in, int dividers_in) :
      Mode(index_in, exit_index_in, dividers_in),
      score(0), 
      lives(live_in),
      max_lives(live_in),
      level(0),
      icon() {}
   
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

    Icon get_icon() override {
      return icon;
    }

    void set_icon(Icon icon_in) override {
      return icon_in;
    }

    bool next(int frame_in) override {
  
      if (frame_in == 0) {  
        matrix.fillScreen(BLACK.to_333());
        reset_cursor();

        matrix.setTextColor(BLUE.to_333());
        matrix.print("Level");
        matrix.setTextColor(WHITE.to_333());
        matrix.print(level);
      }
      else if (frame_in < ANIMATION_FRAMES) {
        // waiting
      }
      else if (frame_in == ANIMATION_FRAMES) {
        matrix.fillScreen(BLACK.to_333());
        reset_cursor();

        matrix.setTextColor(GREEN.to_333());
        matrix.print("Lives");
        matrix.setTextColor(WHITE.to_333());
        matrix.print(lives);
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
        matrix.fillScreen(BLACK.to_333());
        reset_cursor(); 
        matrix.setTextColor(RED.to_333());
        matrix.setTextSize(STANDARD_SIZE);
        matrix.print("GAME");
        matrix.print("OVER");
      }
      else if (frame_in < ANIMATION_FRAMES) {
        // waiting
      }
      else if (frame_in <= 2 * ANIMATION_FRAMES) {
        matrix.fillScreen(BLACK.to_333());
        matrix.setTextSize(STANDARD_SIZE);

        reset_cursor();
        matrix.setTextColor(RAINBOW[(frame_in - ANIMATION_FRAMES + 0) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("S");

        reset_cursor();
        matrix.setTextColor(RAINBOW[(frame_in - ANIMATION_FRAMES + 1) % NUM_COLORS_RAINBOW].to_333());
        matrix.print(" C");

        reset_cursor();
        matrix.setTextColor(RAINBOW[(frame_in - ANIMATION_FRAMES + 2) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("  O");

        reset_cursor();
        matrix.setTextColor(RAINBOW[(frame_in - ANIMATION_FRAMES + 3) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("   R");

        reset_cursor();
        matrix.setTextColor(RAINBOW[(frame_in - ANIMATION_FRAMES + 4) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("    E");

        reset_cursor();
        matrix.setTextColor(RAINBOW[(frame_in - ANIMATION_FRAMES + 5) % NUM_COLORS_RAINBOW].to_333());
        matrix.print("     !");

        matrix.setTextColor(WHITE.to_333());
        matrix.print((frame_in - ANIMATION_FRAMES) * score / ANIMATION_FRAMES);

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


