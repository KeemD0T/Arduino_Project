#pragma once
#include "mode.h"
#include "config.h"
#include "invadersicon.h"
#include "flappyicon.h"

class Menu : public Mode {
  public:
    //CONSTRUCTOR
      Menu() :
        Mode(INDEX_DEFAULT),
        wasSelected(false) {}
    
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

      setCursor(0,0);
      matrix.setTextColor(WHITE);
      matrix.setTextSize(STANDARD_SIZE);

      matrix.print("     ");
      matrix.print("     ");
      matrix.print("MAIN MENU");

    }

    bool startExit() override {
      return wasSelected;
    }

    void endExit() override {
      wasSelected = false;
    }

    void act() override {
      wasSelected = true;
      exitIndex = stickPosition;
    }

  private:
    bool wasSelected;
};

Menu menu; 
