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