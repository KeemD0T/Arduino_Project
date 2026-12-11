#pragma once
#include "config.h"
#include "gamebase.h"
#include "flappyplayer.h"
#include "flappyicon.h"
#include "pipe.h"

class FlappyGame : public GameBase {
  public:
  FlappyGame() :
    GameBase(1, 1, MAIN_MENU_INDEX, 0),
    player(), 
    pipe() {}
  
    void act() override {
      player.flap();
    }

    void tick(int frame_in) override {

      if (frame_in % FALL_MOVE == FALL_MOVE - 1 ) {
        player.fall();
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


        for (int row = player.get_y(); row < player.get_y() + BIRD_HEIGHT; row++) {
          for (int col = BIRD_X; col < BIRD_X + BIRD_WIDTH; col++) {
            if (player_is_in_range(col, row)) {
              lose_life();
              return;
            }
          }
        }

        player.erase();
        player.move();

        if (player.get_y() > 16 - BIRD_HEIGHT) {
          lose_life();
        } 
        else {
          player.draw();
        }
      
    }

    void end_begin() override {
      initialize();
      player.initialize();
      player.draw();
      pipe.initialize(random(PIPE_DISTANCE, SCREEN_HEIGHT - (PIPE_DISTANCE + MIN_GAP)));
      pipe.set_gap(random(MIN_GAP, MAX_GAP + 1));
      pipe.draw();
    }

  private:
    FlappyPlayer player;
    Pipe pipe;

    bool player_is_in_range_y(int y_in) {
      return (y_in <= pipe.get_y()) || (y_in >= pipe.get_y() + pipe.get_gap() + 1);
    }

    bool player_is_in_range_x(int x_in) {
      return (x_in >= pipe.get_x()) && (x_in <= pipe.get_x() + 3);
    }

    bool player_is_in_range(int x_in, int y_in) {
      return player_is_in_range_x(x_in) && player_is_in_range_y(y_in);
    }

};