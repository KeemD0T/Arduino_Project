#pragma once
#include "config.h"
#include "color.h"


// prints

// void message(string string_in, Color color_in, int delay_in, int size_in) {
//   matrix.setTextColor(color_in.to_333());
//   matrix.setTextSize(size_in);
//   matrix.print(string_in);
//   delay(delay_in);
// }

// void message(string string_in, Color color_in, int delay_in) {
//   matrix.setTextColor(color_in.to_333());
//   matrix.setTextSize(STANDARD_SIZE);
//   matrix.print(string_in);
//   delay(delay_in);
// }

// void message(string string_in, Color color_in) {
//   matrix.setTextColor(color_in.to_333());
//   matrix.setTextSize(STANDARD_SIZE);
//   matrix.print(string_in);
// }

void reset_cursor() {
  matrix.setCursor(0,0);
}

// // displays Level
// void print_level(int level_in) {
//   matrix.fillScreen(BLACK);
//   reset_cursor();

//   message("Level", BLUE);
//   message(level_in, WHITE, STANDARD_DELAY);
  
//   matrix.fillScreen(BLACK);
// }

// // displays number of lives
// void print_lives(int lives_in) {
//   matrix.fillScreen(BLACK);
//   reset_cursor();

//   message("Lives", GREEN);
//   message(lives_in, WHITE, STANDARD_DELAY);

//   matrix.fillScreen(BLACK);
// }

// // displays "game over"
// void game_over() {
//   fill_screen(BLACK);
//   reset_cursor();

//   message("Game", RED);
//   message("Over", RED, STANDARD_DELAY);

//   fill_screen(BLACK);
// }

// displays score
// void print_game_score_frame(int frame_in, int score_loaded_in) {
//   fill_screen(BLACK);

//   reset_cursor();
//   message("S", RAINBOW[(frame_in + 0) % NUM_COLORS_RAINBOW]);

//   reset_cursor();
//   message(" C", RAINBOW[(frame_in + 1) % NUM_COLORS_RAINBOW]);

//   reset_cursor();
//   message("  O", RAINBOW[(frame_in + 2) % NUM_COLORS_RAINBOW]);

//   reset_cursor();
//   message("   R", RAINBOW[(frame_in + 3) % NUM_COLORS_RAINBOW]);

//   reset_cursor();
//   message("    E", RAINBOW[(frame_in + 4) % NUM_COLORS_RAINBOW]);

//   reset_cursor();
//   message("     !", RAINBOW[(frame_in + 5) % NUM_COLORS_RAINBOW]);

//   message(score_loaded_in, WHITE);
// }

// void print_game_score_animation(int score_in) {
//   int (frame = 0; frame < STANDARD_FRAME_NUM; frame++) {
//     print_game_score_frame(frame, (score_in * frame) / (STANDARD_FRAME_NUM - 1));
//     delay(STANDARD_FRAMETIME);
//   }
//   delay(STANDARD_DELAY);
//   fill_screen(BLACK);
// }


Mode* modes[NUM_MODES] = {nullptr};
  modes[0] = &invaders_game;
  modes[1] = &flappy_game;
  modes[2] = &dinosaur_game;
  modes[3] = &main_menu;
  
