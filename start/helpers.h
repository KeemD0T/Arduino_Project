#pragma once
#include "config.h"
#include "color.h"

// displays Level
void print_level(int level) {
  matrix.setCursor(0,0);
  matrix.fillScreen(BLACK.to_333());
  matrix.setTextColor(WHITE.to_333());
  matrix.setTextSize(1);
  matrix.print("Level");
  matrix.print(level);
  delay(3000);
  matrix.fillScreen(BLACK.to_333());
}

// displays number of lives
void print_lives(int lives) {
  matrix.setCursor(0,0);
  matrix.fillScreen(BLACK.to_333());
  matrix.setTextColor(WHITE.to_333());
  matrix.setTextSize(1);
  matrix.print("Lives");
  matrix.print(lives);
  delay(3000);
  matrix.fillScreen(BLACK.to_333());
}

// displays "game over"
void game_over() {
  matrix.setCursor(0,0);
  matrix.fillScreen(BLACK.to_333());
  matrix.setTextColor(WHITE.to_333());
  matrix.setTextSize(1);
  matrix.print("Game Over");
}

// displays the final score ("Score" on the top row, the number below it)
// stays on the screen until something else is drawn
void print_score(int score) {
  matrix.setCursor(0,0);
  matrix.fillScreen(BLACK.to_333());
  matrix.setTextColor(WHITE.to_333());
  matrix.setTextSize(1);
  matrix.print("Score");
  matrix.setCursor(0,8);
  matrix.print(score);
}
