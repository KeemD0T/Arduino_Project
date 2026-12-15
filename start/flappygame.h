#pragma once
#include "config.h"
#include "gamebase.h"
#include "flappyplayer.h"
#include "flappyicon.h"
#include "pipe.h"

class FlappyGame : public GameBase {
  public:
  FlappyGame() :
    GameBase(1, 1, MAIN_MENU_INDEX, 0, FRAME_RATE_FLAPPY),
    player(), 
    pipe() {}
  
    void act() override {
      player.flap();

      //buzzer noise
      buzzer.ascending_pew(3500, 18);
    }

    void tick(int frame_in) override {

      if (frame_in % FALL_MOVE == FALL_MOVE - 1 ) {
        if (!player.did_flap()) {
          player.fall();
        }
      }

      if (frame_in % PIPE_MOVE == PIPE_MOVE - 1) {
        pipe.erase();

        if (pipe.is_off_screen()) {
          add_score(100);
          pipe.initialize(random(PIPE_DISTANCE, SCREEN_HEIGHT - (PIPE_DISTANCE + MIN_GAP)));
          pipe.set_gap(random(MIN_GAP, MAX_GAP + 1));
        }
        else {
          pipe.move();
        }

        pipe.draw();
      }

      player.erase();
      player.move();
      player.draw();

      int bird_height_collision;

      if (player.is_at_rest()) {
        bird_height_collision = BIRD_HEIGHT;
      }
      else {
        bird_height_collision = BIRD_HEIGHT_MOT;
      }

      player.reset_flap();

      for (int row = player.get_y(); row < player.get_y() + bird_height_collision; row++) {
        for (int col = BIRD_X; col < BIRD_X + BIRD_WIDTH; col++) {
          if (is_in_range(col, row)) {
            lose_life();
            return;
          }
        }
      }

      if (player.get_y() > SCREEN_HEIGHT - BIRD_HEIGHT) {
        lose_life();
      } 
    
    }

    bool begin_transition_ended(int frame_in) override {
      if (frame_in == 0) {
        player.draw();
        return false;
      }
      else if (frame_in < ANIMATION_FRAMES / 2) {
        return false;
      }
      else {
        return true;
      }
    }

    void end_begin() override {
      player.draw();
      pipe.initialize(random(PIPE_DISTANCE, SCREEN_HEIGHT - (PIPE_DISTANCE + MIN_GAP)));
      pipe.set_gap(random(MIN_GAP, MAX_GAP + 1));
      pipe.draw();
    }

    void end_exit() override {
      initialize();
      player.initialize();
    }

  private:
    FlappyPlayer player;
    Pipe pipe;

    bool is_in_range(int x_in, int y_in) {
      return ((y_in <= pipe.get_y()) || (y_in > pipe.get_y() + pipe.get_gap())) && ((x_in <= pipe.get_x()) && (x_in > pipe.get_x() - PIPE_WIDTH));
    }

};