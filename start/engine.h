#pragma once
#include "config.h"
#include "button.h"
#include "stick.h"
#include "invadersgame.h"
#include "flappygame.h"
#include "menu.h"

class Engine {
  public:
<<<<<<< HEAD
    //CONSTRUCTOR
    Engine() :
      index(INDEX_DEFAULT),
      time(TIME_DEFAULT),
      lastTime(TIME_DEFAULT),
      frame(FRAME_DEFAULT),
      loadingBegin(true),
      loadingNext(false),
      loadingExit(false),
      wasSkipped(false) {}
=======
    Engine() 
      : index(MAIN_MENU_INDEX),
        time(0),
        last_time(0),
        frame(DEFAULT_START_FRAME),
        start_frame(DEFAULT_START_FRAME),
        loading_begin(true),
        loading_next(false),
        loading_exit(false) {}
>>>>>>> alden_sound_2

    //UPDATING ENTIRE SYSTEM
      void update(uint16_t potentiometerValue, bool buttonPressed) {
        //UPDATING TIME
          time = millis();

        //UPDATING BUTTON FOR FRAME IF PRESSED DURING
          if (buttonPressed) {
            button.becomesPressed();
          }

        //UPDATING FRAME
          if (time >= lastTime + frameTime) {
            lastTime = time;
            frame++;

            updateButton();
    
            if (loadingBegin) {

              bool hasTransitionEndedBegin;

              if (index == INDEX_INVADERS) {
                hasTransitionEndedBegin = invadersGame.hasTransitionEndedBegin(frame);
              }
              else if (index == INDEX_FLAPPY) {
                hasTransitionEndedBegin = flappyGame.hasTransitionEndedBegin(frame);
              }
              else {
                hasTransitionEndedBegin = menu.hasTransitionEndedBegin(frame);
              }

              if (hasTransitionEndedBegin || wasSkipped) {

                matrix.fillScreen(BLACK.to_333());

                if (index == INDEX_INVADERS) {
                  invadersGame.endBegin();
                }
                else if (index == INDEX_FLAPPY) {
                  flappyGame.endBegin();
                }
                else {
                  menu.endBegin();
                }
                
                wasSkipped = false;

                initializePosition(potentiometerValue);

                button.becomesUnlocked();
          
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

              if (hasTransitionEndedNext || wasSkipped) {

                matrix.fillScreen(BLACK.to_333());

                if (index == INDEX_INVADERS) {
                  invadersGame.endNext();
                }
                else if (index == INDEX_FLAPPY) {
                  flappyGame.endNext();
                }
                else {
                  menu.endNext();
                }

                wasSkipped = false;

                initializePosition(potentiometerValue);

                button.becomesUnlocked();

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

              if (hasTransitionEndedExit || wasSkipped) {

                matrix.fillScreen(BLACK.to_333());

                if (index == INDEX_INVADERS) {
                  invadersGame.endExit();
                  index = invadersGame.getExitIndex();
                }
                else if (index == INDEX_FLAPPY) {
                  flappyGame.endExit();
                  index = flappyGame.getExitIndex();
                }
                else {
                  menu.endExit();
                  index = menu.getExitIndex();
                }

                if (index == INDEX_INVADERS) {
                  stick.setSpaces(SPACES_INVADERS);
                  noStickMovement = SPACES_INVADERS;
                  frameTime = FRAME_TIME_INVADERS;
                }
                else if (index == INDEX_FLAPPY) {
                  stick.setSpaces(SPACES_FLAPPY);
                  noStickMovement = SPACES_FLAPPY;
                  frameTime = FRAME_TIME_FLAPPY;
                }
                else {
                  stick.setSpaces(SPACES_MENU);
                  noStickMovement = SPACES_MENU;
                  frameTime = FRAME_TIME_MENU;
                }

                framesAnimation = TIME_ANIMATION / frameTime;

                wasSkipped = false;

                button.becomesUnlocked();

                frame = FRAME_DEFAULT;

                loadingExit = false;
                loadingBegin = true;

              }
            }

            else {

              bool hasNextStarted;

              if (index == INDEX_INVADERS) {
                hasNextStarted = invadersGame.startNext();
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

              updateLock();
              updateFrame(frame);
              updatePosition(potentiometerValue);

            }
          }
      }

  private:
<<<<<<< HEAD
    unsigned long index;
    unsigned long time;
    unsigned long lastTime;
    unsigned long frame;
    bool loadingBegin;
    bool loadingNext;
    bool loadingExit;
    bool wasSkipped;
=======
    int index;
    int time;
    int last_time;
    int frame;
    int start_frame;
    bool loading_begin;
    bool loading_next;
    bool loading_exit;
>>>>>>> alden_sound_2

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