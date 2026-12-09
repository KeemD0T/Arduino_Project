#pragma once
#include "cannonball.h"
#include "invader.h"
#include "player.h"
#include "config.h"
#include "helpers.h"

class Game {
  public:
    Game() {
      level = 1;
      time = 0;
      last_pot_val = -1;

      player = Player();
      player.set_x(1);
      ball = Cannonball();

      stop_time = 0;
      frame = 1;

      was_button_pressed = false;
      was_button_pressed_last = false;
      move_score = 0;
      ball_active = false;
    }
    
    // sets up a new game of Space Invaders
    // Modifies: global variable matrix
    void setupGame() {
      
      reset_level();

      while(!player_lost()) {
        loop();
      }

      game_over();

    }
    


    // advances the game simulation one step and renders the graphics
    // see spec for details of game
    // Modifies: global variable matrix
    void update(int potentiometer_value, bool button_pressed) {

      // get current time
      time = millis();

      // updating was_button_pressed
      if (button_pressed) {
        was_button_pressed = true;
      }
      // } else {
      //   was_button_pressed_last = false;
      // }

      // updating the frame
      if (time >= stop_time + FRAME_DELAY) {
        stop_time = time;
        frame++;



        // checking if level cleared
        if (level_cleared()) {
          level++;
          reset_level();
        }

        // checking if player died / game over
        if (player_got_hit()) {
          player.die();
          if (player_lost()) {
            return;
          } 
          else {
            reset_level();
          }
        }
          

        // firing if button was pressed
        if (was_button_pressed) {
          if (!ball_active && !was_button_pressed_last) {
            ball.fire(player.get_x(), player.get_y() - 2);
            ball_active = true;
          }
          was_button_pressed = false;
          was_button_pressed_last = true;
        }
        else {
          was_button_pressed_last = false;
        }

        // first check if hit invader
        if (invader_got_hit() != DID_NOT_HIT_INVADER) {
          int target = invader_got_hit();
          enemies[target].hit();
          ball_active = false;
          ball.reset();
          enemies[target].draw();
        }

        if (ball.get_y() == 0) {
          ball_active = false;
          ball.reset();
        }

         // updating the ball
        if (ball.has_been_fired() && ball_active) {
          ball.erase();
          ball.move();
          ball.draw();
        }

        // second check if hit invader
        if (invader_got_hit() != DID_NOT_HIT_INVADER) {
          int target = invader_got_hit();
          enemies[target].hit();
          ball_active = false;
          ball.reset();
          enemies[target].draw();
        }

        if (ball.get_y() == 0) {
          ball_active = false;
          ball.reset();
        }

        // update player position and jitter control
        
        if (abs(potentiometer_value - last_pot_val) > JITTER_DEADZONE) {
          int new_loc = potentiometer_value / WIDTH;
          player.erase();
          if (new_loc >= 0 && new_loc <= MAX_X) {
            player.set_x(new_loc);
          } else if (new_loc < 0) {
            player.set_x(0);
          } else if (new_loc > MAX_X) {
            player.set_x(MAX_X);
          }
          player.draw();
          last_pot_val = potentiometer_value;
        }


        // invaders move
        if (frame % INVADER_MOVE == 0) {
          invaders_move();
        }

      }

      return;

    }

  private:
    int level;
    unsigned long time;
    unsigned long stop_time;
    int frame;
    Player player;
    Cannonball ball;
    Invader enemies[NUM_ENEMIES];
    bool was_button_pressed;
    int move_score;
    bool ball_active;
    int last_pot_val;
    bool was_button_pressed_last;

    // check if Player defeated all Invaders in current level
    bool level_cleared() {
      for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].get_strength() != 0 ) {
            return false;
        }
      }
      return true;
    }

    // checking if player lost the game
    bool player_lost() {
      return player.get_lives() == 0;
    }

    // checking if player was hit
    bool player_got_hit() {
      for (int i = 0; i < NUM_ENEMIES; i++) {
        if (invader_hit_player(i)) {
          return true;
        }
      }
      return false;
    }

    // checking if invader hit player
    bool invader_hit_player(int index) {
      if (enemies[index].get_strength() == 0) {
        return false;
      }
      else {
        if (enemies[index].get_y() == 12) {
          return true;
        }
        else if ((enemies[index].get_y() == 11) 
                && ((player.get_x() == enemies[index].get_x()) 
                || (player.get_x() == enemies[index].get_x() + 3))) {
          return true;
        }
        else {
          return false;
        }
      }
    }

    // finding which invader was hit
    int invader_got_hit() {
      for (int i = 0; i < NUM_ENEMIES; i++) {
        if (ball_hit_invader(i)) {
          return i;
        }
      }
      return DID_NOT_HIT_INVADER;
    }

    // checking if ball hit invader
    bool ball_hit_invader(int index) {
      if (enemies[index].get_strength() == 0) {
        return false;
      }
      else {
        int invader_x = enemies[index].get_x();
        int invader_y = enemies[index].get_y();

        int ball_x = ball.get_x();
        int ball_y = ball.get_y();

        if ((invader_x == ball_x) && (invader_y + 3 == ball_y)) {
          return true;
        }

        if ((invader_x + 1 == ball_x) && (invader_y + 2 == ball_y)) {
          return true;
        }

        if ((invader_x + 2 == ball_x) && (invader_y + 2 == ball_y)) {
          return true;
        }

        if ((invader_x + 3 == ball_x) && (invader_y + 3 == ball_y)) {
          return true;
        }

        return false;
      }
    }

    // checking if the first row is gone
    bool row1_is_gone() {
      for (int i = NUM_ENEMIES / 2; i < NUM_ENEMIES; i++) {
        if (enemies[i].get_strength() != 0) {
          return false;
        }
      }
      return true;
    }

    // invaders move
    void invaders_move() {
      if (!row1_is_gone()) {
        for (int i = NUM_ENEMIES / 2; i < NUM_ENEMIES; i++) {
          enemies[i].erase();
          enemies[i].move();
          enemies[i].draw();
        }
      }
      else {
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i].erase();
          enemies[i].move();
          enemies[i].draw();
        }
      }
    }

    // set up a level
    void reset_level() {
      print_level(level);
      print_lives(player.get_lives());
      ball.reset();
      // setting up the invaders
      if (level == 1) {
        // row 1
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i].initialize(4 * i,0,1);
        }

        // row 2
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,0);
        }
      }
      else if (level == 2) {
        // row 1
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i].initialize(4 * i,0,1 + i % 2);
        }

        // row 2
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,2 - i % 2);
        }
      }
      else if (level == 3) {
        // row 1
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i].initialize(4 * i,0,1 + i % 5);
        }

        // row 2
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,1 + (i + 3) % 5);
        }
      }
      else if (level == 4) {
        // row 1
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i].initialize(4 * i,0,5 - i % 2);
        }

        // row 2
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,2 + i % 2);
        }
      }
      else {
        // row 1
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i].initialize(4 * i,0,random(1,8));
        }

        // row 2
        for (int i = 0; i < NUM_ENEMIES / 2; i++) {
          enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,random(1,8));
        }
      }

      // print the invaders
      for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].draw();
      }

      // setting up the player
      player.set_x(14);

      // print the player
      player.draw();

    }
};


// a global variable that represents the game Space Invaders
Game game;
