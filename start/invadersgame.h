#pragma once
#include "config.h"
#include "gamebase.h"
#include "invadersplayer.h"
#include "invader.h"
#include "cannonball.h"
#include "invadersicon.h"

class InvadersGame : public GameBase {
  public:
  InvadersGame() :
    GameBase(3, 0, MAIN_MENU_INDEX, 31), 
    player(),
    key(true) {}

    bool unlock() override {
      key;
    }

    void act() override {
      ball.fire(stick_position);
      key = false;
    }

    void tick(int frame_in) override {
      int target_first = invader_got_hit();

      if (target_first != DID_NOT_HIT_INVADER) {
        add_score(10);
        enemies[target_first].hit();
        ball.hits();
      }

      if (ball.has_been_fired()) {
        ball.erase();
        if (ball.has_been_stopped()){
          key = true;
          ball.initialize();
        }
        else {
          ball.move();
          ball.draw();
        }
      }

      if (target_first != DID_NOT_HIT_INVADER) {
        enemies[target_first].draw();
      }

      // int target_second = invader_got_hit();

      // if (target_second != DID_NOT_HIT_INVADER) {
      //   add_score(10);
      //   enemies[target_second].hit();
      //   ball.hits();
      // }

      // if (target_second != DID_NOT_HIT_INVADER) {
      //   enemies[target_second].draw();
      // }

      // invaders move
      if (frame_in % INVADER_MOVE == INVADER_MOVE - 1) {
        invaders_move();
      }

      if (player_got_hit()) {
         player.becomes_hit();
      }

      if (frame_in % INVADER_MOVE == INVADER_MOVE - 1) {
        invaders_move();
      }

      if (player_got_hit()) {
         player.becomes_hit();
      }

      if (key) {
        Serial.println("UNLOCKED");
      }
      else {
        Serial.println("LOCKED");
      }
     


    }

    void erase() override {
      player.erase(stick_position);
    }

    void draw() override {
      player.draw(stick_position);
    }

    bool begin_transition_ended(int frame_in) override {
      return begin_next_transition_ended(frame_in);
    }

    void end_begin() override {
      end_begin_next(); 
    }

    bool start_next() override {
      if (player.got_hit()) {
        lose_life();
        lose_score(100);
        if (lives == 0) {
          return false;
        }
        else {
          return true;
        }
        
      }

      for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].get_strength() != 0 ) {
          return false;
        }
      }

      player.has_won();
      level_up();
      add_score(100);
      return true;
    }

    bool next_transition_ended(int frame_in) override {
      return begin_next_transition_ended(frame_in);
    }

    void end_next() override {
      end_begin_next(); 
    }

    void end_exit() override {
      player.initialize();
      ball.initialize();

      for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].remove_strength();
      }

      lives = max_lives;
      level = 1;
    }

  private:
    InvadersPlayer player;
    CannonBall ball;
    Invader enemies[NUM_ENEMIES];
    bool key;

    bool begin_next_transition_ended(int frame_in) {

      if (frame_in == 0) {  
        reset_cursor();
        matrix.fillScreen(BLACK.to_333());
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

    void end_begin_next() {
      if (score >= 500) {
        if (score < 1000) {
          player.set_color(PURPLE);
        }
        else if (score < 1500) {
          player.set_color(GREEN);
        }
        else if (score < 2000) {
          player.set_color(AQUA);
        }
        else if (score < 2500) {
          player.set_color(BLUE);
        }
        else if (score < 3000) {
          player.set_color(ORANGE);
        }
        else {
          player.set_color(DARK_RED);
        }
      }
      
      player.next();
      ball.initialize();
      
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

      for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].draw();
      }
    }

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
                && ((stick_position == enemies[index].get_x()) 
                || (stick_position == enemies[index].get_x() + 3))) {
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

        if ((invader_x == ball_x) && (invader_y + 3 == ball_y || invader_y + 2 == ball_y)) {
          return true;
        }

        if ((invader_x + 1 == ball_x) && (invader_y + 2 == ball_y || invader_y + 1 == ball_y)) {
          return true;
        }

        if ((invader_x + 2 == ball_x) && (invader_y + 2 == ball_y ||  invader_y + 1 == ball_y)) {
          return true;
        }

        if ((invader_x + 3 == ball_x) && (invader_y + 3 == ball_y ||  invader_y + 2 == ball_y)) {
          return true;
        }

        return false;
      }
    }

};