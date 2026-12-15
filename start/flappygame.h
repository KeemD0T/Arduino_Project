#pragma once
#include "config.h"
#include "gamebase.h"
#include "bird.h"
#include "pipe.h"

class FlappyGame : public GameBase {
  public:
  //CONSTRUCTOR
    FlappyGame() :
      GameBase(LIVES_FLAPPY),
      player(), 
      pipe() {}

  //BEGIN
    bool hasTransitionEndedBegin(unsigned long frameIn) override {
      if (frameIn == FRAME_DEFAULT + 1) {
        player.draw();
      }
      
      return false;
    }

    void endBegin() override {
      player.flap();

      pipe.initialize(random(PIPE_DISTANCE, SCREEN_HEIGHT - (PIPE_DISTANCE + MIN_GAP)));
      pipe.setGap(random(MIN_GAP, MAX_GAP + 1));
      pipe.draw();
    }

  //END
    void endExit() override {
      initialize();
      player.initialize();
    }

  //UPDATES MODE
    void act() override {
      player.flap();

      //buzzer noise
      buzzer.ascending_pew(3500, 18);
    }

    void tick(unsigned long frameIn) override {
      updatePlayer(frameIn);
      updatePipe(frameIn);
      updateCollision();
    }

  private:
    Bird player;
    Pipe pipe;

    void updatePlayer(unsigned long frameIn) {
      if (frameIn % FALL_MOVE == 0 && !player.didFlap()) {
        player.fall();
      }

      player.erase();
      player.move();
      player.draw();

      player.resetFlap();
    }

    void updatePipe(unsigned long frameIn) {
      if (frameIn % PIPE_MOVE == 0) {
        pipe.erase();

        if (pipe.isOffScreen()) {
          addScore(100);
          pipe.initialize(random(PIPE_DISTANCE, SCREEN_HEIGHT - (PIPE_DISTANCE + MIN_GAP)));
          pipe.setGap(random(MIN_GAP, MAX_GAP + 1));
        }
        else {
          pipe.move();
        }

        pipe.draw();
      }
    }

    void updateCollision() {
       uint8_t heightCollisionBird;

      if (player.isAtRest()) {
        heightCollisionBird = BIRD_HEIGHT;
      }
      else {
        heightCollisionBird = BIRD_HEIGHT_MOT;
      }

      for (int row = player.getY(); row < player.getY() + heightCollisionBird; row++) {
        for (uint8_t col = BIRD_X; col < BIRD_X + BIRD_WIDTH; col++) {
          if (didCollideWithPipe(col, row)) {
            loseLife();
            return;
          }
        }
      }

      if (player.getY() > SCREEN_HEIGHT - BIRD_HEIGHT) {
        loseLife();
        return;
      } 
    }

    bool didCollideWithPipe(uint8_t xIn, int yIn) {
      return ((yIn <= pipe.getY()) || (yIn > pipe.getY() + pipe.getGap())) && ((xIn <= pipe.getX()) && (xIn > pipe.getX() - PIPE_WIDTH));
    }

};

FlappyGame flappyGame;