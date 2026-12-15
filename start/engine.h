#pragma once
#include "config.h"
#include "gamebase.h"
#include "mode.h"
#include "color.h"
#include "button.h"
#include "stick.h"
#include "library.h"
#include "menu.h"

class Engine {

  public:
    Engine() 
      : index(INDEX_DEFAULT),
        time(TIME_DEFAULT),
        lastTime(TIME_DEFAULT),
        frame(FRAME_DEFAULT),
        loadingBegin(true),
        loadingNext(false),
        loadingExit(false),
        wasSkipped(false) {}

    void update(uint16_t potentiometerValue, bool buttonPressed) {

      // get current time after mode changed
      time = millis();

      // updating if button pressed during time in between frames
      if (buttonPressed) {
        button.becomesPressed();
      }

      // updating the frame
      if (time >= lastTime + frameTime) {
        lastTime = time;
        frame++;

        updateButton();

        if (loadingBegin) {

          bool hasTransitionEndedBegin;

          if (index == INDEX_INVADERS) {
            hasTransitionEndedBegin = invaders_game.hasTransitionEndedBegin(frame);
          }
          else if (index == INDEX_FLAPPY) {
            hasTransitionEndedBegin = flappy_game.hasTransitionEndedBegin(frame);
          }
          else {
            hasTransitionEndedBegin = main_menu.hasTransitionEndedBegin(frame);
          }

          if (hasTransitionEndedBegin) {

            matrix.fillScreen(BLACK.to_333());

            if (index == INDEX_INVADERS) {
              invadersGame.endBegin();
              stick.setDividers(DIVIDERS_INVADERS);
              stick_did_not_move = DIVIDERS_INVADERS + 1;
              initializePosition(potentiometerValue);
              frameTime = FRAME_TIME_INVADERS;
            }
            else if (index == INDEX_FLAPPY) {
              flappyGame.endBegin();
              stick.setDividers(DIVIDERS_FLAPPY);
              stick_did_not_move = DIVIDERS_FLAPPY + 1;
              initializePosition(potentiometerValue);
              frameTime = FRAME_TIME_INVADERS;
            }
            else {
              menu.endBegin();
              stick.setDividers(DIVIDERS_MENU);
              stick_did_not_move = DIVIDERS_MENU + 1;
              initializePosition(potentiometerValue);
              frameTime = FRAME_TIME_MENU;
            }

            animation_frames = ANIMATION_TIME / frame_time;

            button.becomesUnlocked();
            button.becomesUnpressed();
            frame = FRAME_DEFAULT;
            loadingBegin = false;

          }

        }
        else if (loadingNext) {

          bool hasTransitionEndedNext;

          if (index == INDEX_INVADERS) {
            hasTransitionEndedNext = invadersGame.hasTransitionEndedNext(frame);
          }
          else if (index == INDEX_FLAPPY) {
            hasTransitionEndedNext = flappyGame.hasTransitionEndedNext(frame);
          }
          else {
            hasTransitionEndedNext = menu.hasTransitionEndedNext(frame);
          }

          if (hasTransitionEndedNext) {

             matrix.fillScreen(BLACK.to_333());

            if (index == INDEX_INVADERS) {
              invadersGame.endNext();
              initializePosition(potentiometerValue);
            }
            else if (index == INDEX_FLAPPY) {
              flappyGame.endNext();
              initializePosition(potentiometerValue);
            }
            else {
              menu.endNext();
              initializePosition(potentiometerValue);
            }

            button.becomesUnlocked();
            button.becomesUnpressed();
            frame = FRAME_DEFAULT;
            loadingNext = false;

          }
        }

        else if (loadingExit) {

          bool hasTransitionEndedExit;

          if (index == INDEX_INVADERS) {
            hasTransitionEndedExit = invadersGame.hasTransitionEndedExit(frame);
          }
          else if (index == INDEX_FLAPPY) {
            hasTransitionEndedExit = flappyGame.hasTransitionEndedExit(frame);
          }
          else {
            hasTransitionEndedExit = menu.hasTransitionEndedExit(frame);
          }

          if (hasTransitionEndedExit) {

            matrix.fillScreen(BLACK.to_333());

            if (index == INDEX_INVADERS) {
              invadersGame.endExit();
              index = INDEX_INVADERS;
            }
            else if (index == INDEX_FLAPPY) {
              flappyGame.endExit();
              index = INDEX_FLAPPY;
            }
            else {
              menu.endExit();
              index = INDEX_MENU;
            }

            frame = FRAME_DEFAULT;

            loadingExit = false;
            loadingBegin = true;

          }
        }

        else {

          bool hasNextStarted;

          if (index == INDEX_INVADERS) {
            hasNextStarted = flappyGame.startNext();
          }
          else if (index == INDEX_FLAPPY) {
            hasNextStarted = flappyGame.startNext();
          }
          else {
            hasNextStarted = menu.startNext();
          }

          if (hasNextStarted) {
            matrix.fillScreen(BLACK.to_333());

            button.becomesUnlocked();

            frame = FRAME_DEFAULT;

            loadingNext = true;

            return;
          }

          bool hasExitStarted;

          if (index == INDEX_INVADERS) {
            hasExitStarted = invadersGame.startExit();
          }
          else if (index == INDEX_FLAPPY) {
            hasExitStarted = flappyGame.startExit();
          }
          else {
            hasExitStarted = menu.startExit();
          }

          if (hasExitStarted) {
            matrix.fillScreen(BLACK.to_333());
            
            button.becomesUnlocked();

            frame = FRAME_DEFAULT;

            loadingExit = true;

            return;
          }
    
          updateFrame(frame);
          updatePosition(potentiometerValue);
          updateLock();

          button.becomesUnpressed();
      
        }
      }
    }

  private:
    unsigned long index;
    unsigned long time;
    unsigned long lastTime;
    unsigned long frame;
    bool loadingBegin;
    bool loadingNext;
    bool loadingExit;
    bool wasSkipped;

    Button button;
    Stick stick;

    void updateFrame(unsigned long frameIn) {
      if (index == INDEX_INVADERS) {
        invadersGame.tick(frameIn);
      }
      else if (index == INDEX_FLAPPY) {
        flappyGame.tick(frameIn);
      }
      else {
        menu.tick(frameIn);
      }
    }

    void updateButton() {
      if (button.isPressed()) {
        if (button.isActive()) {
          button.becomesInactive();
          if (button.isUnlocked()) {
            if (loadingBegin || loadingNext || loadingExit) {
              wasSkipped = true;
            }
            else {
              if (index == INDEX_INVADERS) {
                invadersGame.act();
              }
              else if (index == INDEX_FLAPPY) {
                flappyGame.act();
              }
              else {
                menu.act();
              }
            }
          }
        }
      }
      else {
        button.becomesActive();
      }
      button.becomesUnpressed();
    }

    void updatePosition(uint16_t potentiometerValueIn) {
      uint8_t space = stick.movesTo(potentiometerValueIn);

      if (space != noStickMovement) {
        if (index == INDEX_INVADERS) {
          invadersGame.erase();
          invadersGame.setStickPosition(space);
          invadersGame.draw();
        }
        else if (index == INDEX_FLAPPY) {
          flappyGame.erase();
          flappyGame.setStickPosition(space);
          flappyGame.draw();
        }
        else {
          menu.erase();
          menu.setStickPosition(space);
          menu.draw();
        }
      }
    }

    void initializePosition(uint16_t potentiometerValueIn) {
      uint8_t space = stick.initialize(potentiometerValueIn);

        if (index == INDEX_INVADERS) {
          invadersGame.setStickPosition(space);
          invadersGame.draw();
        }
        else if (index == INDEX_FLAPPY) {
          flappyGame.setStickPosition(space);
          flappyGame.draw();
        }
        else {
          menu.setStickPosition(space);
          menu.draw();
        }
    }

    void updateLock() {
      bool hasBeenUnlocked;

      if (index == INDEX_INVADERS) {
        hasBeenUnlocked = invadersGame.unlock();
      }
      else if (index == INDEX_FLAPPY) {
        hasBeenUnlocked = flappyGame.unlock();
      }
      else {
        hasBeenUnlocked = menu.unlock();
      }

      if (hasBeenUnlocked) {
        button.becomesUnlocked();
      }
      else {
        button.becomesLocked();
      }
    }

};

Engine engine;