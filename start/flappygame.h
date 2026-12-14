#pragma once
#include "config.h"
#include "gamebase.h"
#include "flappyplayer.h"
#include "flappyicon.h"
#include "pipe.h"

class FlappyGame : public GameBase {
  public:
  FlappyGame() :
    GameBase(LIVES_FLAPPY),
    player(), 
    pipe() {}
  
    void act() override {
      player.flap();
    }

    void tick(unsigned long frame_in) override {

      if (frame_in % FALL_MOVE == 0 ) {
        if (!player.didFlap()) {
          player.fall();
        }
      }

      if (frame_in % PIPE_MOVE == 0) {
        pipe.erase();

        if (pipe.isOffScreen()) {
          add_score(100);
          pipe.initialize(random(PIPE_DISTANCE, SCREEN_HEIGHT - (PIPE_DISTANCE + MIN_GAP)));
          pipe.setGap(random(MIN_GAP, MAX_GAP + 1));
        }
        else {
          pipe.move();
        }

        pipe.draw();
      }

      player.erase();
      player.move();
      player.draw();

      uint8_t heightCollisionBird;

      if (player.isAtRest()) {
        heightCollisionBird = BIRD_HEIGHT;
      }
      else {
        heightCollisionBird = BIRD_HEIGHT_MOT;
      }

      player.resetFlap();

      for (uint8_t row = player.getY(); row < player.getY() + heightCollisionBird; row++) {
        for (uint8_t col = BIRD_X; col < BIRD_X + BIRD_WIDTH; col++) {
          if (isInRange(col, row)) {
            loseLife();
            return;
          }
        }
      }

      if (player.getY() > SCREEN_HEIGHT - BIRD_HEIGHT) {
        loseLife();
      } 
    
    }

    bool hasTransitionEndedBegin(int frame_in) override {
      if (frame_in == FRAME_DEFAULT + 1) {
        player.draw();
        return false;
      }
      else if (frame_in <= animationFrames / 2) {
        return false;
      }
      else {
        return true;
      }
    }

    void endBegin() override {
      player.draw();
      pipe.initialize(random(PIPE_DISTANCE, SCREEN_HEIGHT - (PIPE_DISTANCE + MIN_GAP)));
      pipe.setGap(random(MIN_GAP, MAX_GAP + 1));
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