#pragma once
#include "icon.h"

class Mode {
  public:
    //CONSTRUCTOR
      Mode(uint8_t exitIndexIn) :
        exitIndex(exitIndexIn),
        stickPosition(DEFAULT_STICK_POSITION) {}

    //GET/SET
      uint8_t getExitIndex() const {
        return exitIndex;
      }

      void setExitIndex(uint8_t exitIndexIn) {
        exitIndex = exitIndexIn;
      }

      uint8_t getStickPosition() const {
        return stickPosition;
      }

      void setStickPosition(uint8_t stickPositionIn) {
        stickPosition = stickPositionIn;
      }

    //VIRTUAL

      //BEGIN
        virtual bool hasTransitionEndedBegin(unsigned long frameIn) {}

        virtual void endBegin() {}

      //START
        virtual bool startNext() {return false;}

        virtual bool hasTransitionEndedNext(unsigned long frameIn) {}

        virtual void endNext() {}

      //EXIT
        virtual bool startExit() {}

        virtual bool hasTransitionEndedExit(unsigned long frameIn) {}

        virtual void endExit() {}

      //UPDATE MODE
        virtual void act() {}

        virtual bool unlock() {}

        virtual void tick(unsigned long frameIn) {}

      //UPDATE DRAWING FOR STICK OBJECT
        virtual void erase() {}

        virtual void draw() {}
      
  protected:
    uint8_t exitIndex;
    uint8_t stickPosition;
  
};
  