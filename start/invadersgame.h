#pragma once
#include "config.h"
#include "gamebase.h"
#include "shooter.h"
#include "invader.h"
#include "cannonball.h"

class InvadersGame : public GameBase {
  public:
  InvadersGame() :
    GameBase(LIVES_INVADERS), 
    player(),
    ball() {}

    //BEGIN
      bool hasTransitionEndedBegin(unsigned long frameIn) override {
        return hasTransitionEndedBeginAndNext(frameIn);
      }

      void endBegin() override {
        endBeginAndNext(); 
      }

    //NEXT
      bool startNext() override {
        if (player.gotHit()) {
          loseLife();
          loseScore(100);
          if (lives == 0) {
            return false;
          }
          else {
            return true;
          }
        }

        for (uint8_t i = 0; i < NUM_ENEMIES; i++) {
          if (enemies[i].getStrength() != HAS_NO_STRENGTH ) {
            return false;
          }
        }

        player.wins();
        levelUp();
        addScore(100);
        return true;
      }

      bool hasTransitionEndedNext(unsigned long frameIn) override {
        return hasTransitionEndedBeginAndNext(frameIn);
      }

      void endNext() override {
        endBeginAndNext(); 
      }

    //EXIT
      void endExit() override {
        initialize();
        player.initialize();
        ball.initialize();
      }

    //UPDATES MODE
      void act() override {
        ball.fire(stickPosition);
      }

      bool unlock() override {
        return !ball.isInAir();
      }

      void tick(unsigned long frameIn) override {
        invaderBallCollision();
        updateInvaders(frameIn);
        playerInvaderCollision();
      }

    //UPDATE DRAWING FOR STICK OBJECT
      void erase() override {
        player.erase(stickPosition);
      }

      void draw() override {
        player.draw(stickPosition);
      }

  private:
    Shooter player;
    CannonBall ball;
    Invader enemies[NUM_ENEMIES];

    void updateBall() {
      if (ball.isInAir()) {
        ball.erase();
        if (ball.hasBeenStopped()){
          ball.initialize();
        }
        else {
          ball.move();
          ball.draw();
        }
      }
    }

    void invaderBallCollision() {
      uint8_t target = didInvaderGetHit();

      if (target != DID_NOT_HIT_INVADER) {
        addScore(10);
        enemies[target].hit();
        ball.hits();
      }

      updateBall();

      if (target != DID_NOT_HIT_INVADER) {
        enemies[target].draw();
      }

    }

    void updateInvaders(unsigned long frameIn) {
      if (frameIn % INVADER_MOVE == 0) {
        moveInvaders();
      }
    }

    void playerInvaderCollision() {
      if (didPlayerGetHit()) {
        player.becomesHit();
      }
    }


    bool hasTransitionEndedBeginAndNext(unsigned long frameIn) {
      if (frameIn == FRAME_DEFAULT + 1) {  
        matrix.setCursor(0,0);
        matrix.fillScreen(BLACK.to_333());
        matrix.setTextColor(BLUE.to_333());
        matrix.setTextSize(STANDARD_SIZE);
        matrix.print("Level");
        matrix.setTextColor(WHITE.to_333());
        matrix.print(level);
      }
      else if (frameIn <= FRAME_DEFAULT + framesAnimation) {
        //WAITING
      }
      else if (frameIn == FRAME_DEFAULT + framesAnimation + 1) {
        matrix.fillScreen(BLACK.to_333());
        matrix.setCursor(0,0);

        matrix.setTextColor(GREEN.to_333());
        matrix.print("Lives");
        matrix.setTextColor(WHITE.to_333());
        matrix.print(lives);
      }
      else if (frameIn <= FRAME_DEFAULT + 2 * framesAnimation) {
        //WAITING
      }
      else {
        return true;
      }

      return false;

    }

    void endBeginAndNext() {
      //INITIALIZE PLAYER
        player.next();

        //CHANGE COLOR OF PLAYER
          if (score >= COLOR_CHANGE_PLAYER) {
            if (score < 2 * COLOR_CHANGE_PLAYER) {
              player.setColor(ROSE);
            }
            else if (score < 3 * COLOR_CHANGE_PLAYER) {
              player.setColor(LIME);
            }
            else if (score < 4 * COLOR_CHANGE_PLAYER) {
              player.setColor(AQUA);
            }
            else if (score < 5 * COLOR_CHANGE_PLAYER) {
              player.setColor(LIGHT_PURPLE);
            }
            else if (score < 6 * COLOR_CHANGE_PLAYER) {
              player.setColor(ORANGE);
            }
            else {
              player.setColor(DARK_RED);
            }
          }
      
      //INITIALIZE BALL
        ball.initialize();
      
      //INITIALIZING INVADERS
        if (level == 1) {
          //ROW 1
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i].initialize(4 * i,0,1);
          }

          //ROW 2
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,0);
          }
        }
        else if (level == 2) {
          //ROW 1
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i].initialize(4 * i,0,1 + i % 2);
          }

          //ROW 2
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,2 - i % 2);
          }
        }
        else if (level == 3) {
          //ROW 1
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i].initialize(4 * i,0,1 + i % 5);
          }

          //ROW 2
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,1 + (i + 3) % 5);
          }
        }
        else if (level == 4) {
          //ROW 1
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i].initialize(4 * i,0,5 - i % 2);
          }

          //ROW 2
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,2 + i % 2);
          }
        }
        else {
          //ROW 1
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i].initialize(4 * i,0,random(1,8));
          }

          //ROW 2
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i + NUM_ENEMIES / 2].initialize(4 * i,4,random(1,8));
          }
        }

        //DRAW INVADERS
          for (uint8_t i = 0; i < NUM_ENEMIES; i++) {
            enemies[i].draw();
          }
    }

    //CHECKING IF THE FIRST ROW HAS BEEN ELIMINATED
      bool isFirstRowGone() {
        for (uint8_t i = NUM_ENEMIES / 2; i < NUM_ENEMIES; i++) {
          if (enemies[i].getStrength() != HAS_NO_STRENGTH) {
            return false;
          }
        }
        return true;
      }

    //INVADERS MOVE
      void moveInvaders() {
        if (isFirstRowGone()) {
          for (uint8_t i = 0; i < NUM_ENEMIES / 2; i++) {
            enemies[i].erase();
            enemies[i].move();
            enemies[i].draw();
          }
        }
        else {
          for (uint8_t i = NUM_ENEMIES / 2; i < NUM_ENEMIES; i++) {
            enemies[i].erase();
            enemies[i].move();
            enemies[i].draw();
          }
        }
      }

    //CHECKING IF ANY INVADER HIT PLAYER
      bool didPlayerGetHit() {
        for (uint8_t i = 0; i < NUM_ENEMIES; i++) {
          if (didInvaderHitPlayer(i)) {
            return true;
          }
        }
        return false;
      }

    //CHECKING IF THAT SPECIFIC INVADER HIT PLAYER
    bool didInvaderHitPlayer(uint8_t indexIn) {
      if (enemies[indexIn].getStrength() == HAS_NO_STRENGTH) {
        return false;
      }
      else {
        if (enemies[indexIn].getY() == SCREEN_HEIGHT - 4) {
          return true;
        }
        else if ((enemies[indexIn].getY() == SCREEN_HEIGHT - 5) 
                && ((enemies[indexIn].getX() == stickPosition) 
                || (enemies[indexIn].getX() == stickPosition + 3))) {
          return true;
        }
        else {
          return false;
        }
      }
    }

    //CHECKING IF BALL HIT ANY INVADER AND WHICH
      uint8_t didInvaderGetHit() {
        for (uint8_t i = 0; i < NUM_ENEMIES; i++) {
          if (didBallHitInvader(i)) {
            return i;
          }
        }
        return DID_NOT_HIT_INVADER;
      }

    //CHECKING IF BALL HIT THAT SPECIFIC INVADER
      bool didBallHitInvader(uint8_t indexIn) {
        if (enemies[indexIn].getStrength() == 0) {
          return false;
        }
        else {
          uint8_t invaderX = enemies[indexIn].getX();
          uint8_t invaderY = enemies[indexIn].getY();

          uint8_t ballX = ball.getX();
          uint8_t ballY = ball.getY();

          if ((invaderX == ballX) && (invaderY + 3 == ballY || invaderY + 2 == ballY || invaderY + 1 == ballY)) {
            return true;
          }

          if ((invaderX + 1 == ballX) && (invaderY + 2 == ballY || invaderY + 1 == ballY || invaderY + 0 == ballY)) {
            return true;
          }

          if ((invaderX + 2 == ballX) && (invaderY + 2 == ballY ||  invaderY + 1 == ballY || invaderY + 0 == ballY)) {
            return true;
          }

          if ((invaderX + 3 == ballX) && (invaderY + 3 == ballY ||  invaderY + 2 == ballY || invaderY + 1 == ballY)) {
            return true;
          }

          return false;

        }
      }

};

InvadersGame invadersGame;