#pragma once

class Button {

  public:
    Button() {
      active = true;
      pressed = false;
      unlocked = true;
    }

    bool isActive() const {
      return active;
    }

    bool isPressed() const {
      return pressed;
    }

    bool isUnlocked() const {
      return unlocked;
    }

    void becomesActive() {
      active = true;
    }

    void becomesInactive() {
      active = false;
    }

    void becomesPressed() {
      pressed = true;
    }

   void becomesUnpressed() {
    pressed = false;
   }

   void becomesUnlocked() {
      unlocked = true;
   }

   void becomesLocked() {
    unlocked = false;
   }

  private:
    //0 -> false/inactive, 1 -> true/active
      bool active;
    //0 -> false/was not pressed, 1 -> true/pressed
      bool pressed;
    //0 -> false/locked, 1 -> true/unlocked
      bool unlocked;
};