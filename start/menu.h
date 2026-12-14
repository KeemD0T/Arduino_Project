#pragma once
#include "mode.h"
#include "config.h"
#include "library.h"

class Menu : public Mode {
  public:
    //CONSTRUCTOR
    Menu() :
      Mode(MAIN_MENU_INDEX),
      selected(false) {}
      
    void erase() override {
      if (stickPosition == INDEX_INVADERS) {
        invadersIcon.inactive();
      }
      else {
        flappyIcon.inactive();
      }
    
    }

    void draw() override {
      if (stickPosition == INDEX_INVADERS) {
        invadersIcon.active();
      }
      else {
        flappyIcon.active();
      }
    }

    void endBegin() override {
      invadersIcon.inactive();
      flappyIcon.inactive();
    }

    bool startExit() override {
      return selected;
    }

    void endExit() override {
      selected = false;
    }

    void act() override {
      selected = true;
      exitIndex = stickPosition;
    }

  private:
    bool selected;
};

Menu menu; 
