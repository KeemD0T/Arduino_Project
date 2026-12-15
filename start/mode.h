#pragma once

class Mode {
  public:
    //CONSTRUCTOR
      Mode(uint8_t exitIndexIn) :
        exitIndex(exitIndexIn),
        stickPosition(STICK_POSITION_DEFAULT) {}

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

    //VIRTUALS
      //BEGIN
        virtual bool hasTransitionEndedBegin(unsigned long frameIn) {return true;}

        virtual void endBegin() {}

      //START
        virtual bool startNext() {return false;}

        virtual bool hasTransitionEndedNext(unsigned long frameIn) {return true;}

        virtual void endNext() {}

      //EXIT
        virtual bool startExit() {return true;}

        virtual bool hasTransitionEndedExit(unsigned long frameIn) {return true;}

        virtual void endExit() {}

      //UPDATE MODE
        virtual void act() {}

        virtual bool unlock() {return true;}

        virtual void tick(unsigned long frameIn) {}

      //UPDATE DRAWING FOR STICK OBJECT
        virtual void erase() {}

        virtual void draw() {}
      
  protected:
    uint8_t exitIndex;
    uint8_t stickPosition;
  
};
  