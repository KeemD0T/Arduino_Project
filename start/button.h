#pragma once

class Button {

  public:
    Button() {
      active = true;
      pressed = false;
      unlocked = true;
    }

    bool is_active() {
      return active;
    }

    bool is_pressed() {
      return pressed;
    }

    bool is_unlocked() {
      return unlocked;
    }

    void becomes_active() {
      active = true;
    }

    void becomes_inactive() {
      active = false;
    }

    void becomes_pressed() {
      pressed = true;
    }

   void becomes_unpressed() {
    pressed = false;
   }

   void becomes_unlocked() {
      unlocked = true;
   }

   void becomes_locked() {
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