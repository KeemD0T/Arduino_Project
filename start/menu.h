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

    //BEGIN
      void endBegin() override {
        invadersIcon.inactive();
        flappyIcon.inactive();

        matrix.setCursor(0,0);
        matrix.setTextColor(WHITE.to_333());
        matrix.setTextSize(STANDARD_SIZE);

        matrix.print("     ");
        matrix.print("     ");
        matrix.print("MAIN MENU");
      }

    //EXIT
      bool startExit() override {
        return wasSelected;
      }

      void endExit() override {
        wasSelected = false;
      }

    //UPDATE MODE
      void act() override {
        wasSelected = true;
        exitIndex = stickPosition;
      }

    //UPDATE DRAWING FOR STICK OBJECT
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

  private:
    bool wasSelected;
};

Menu menu; 
