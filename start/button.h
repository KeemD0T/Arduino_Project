#pragma once

class Button {

  public:
    //CONSTRUCTOR
      Button() :
        hasBeenPressed(false),
        hasBeenActivated(true),
        hasBeenUnlocked(true)  {}

    //GET/SET
      bool isActive() const {
        return hasbeenActivated;
      }

      bool isPressed() const {
        return hasBeenPressed;
      }

      bool isUnlocked() const {
        return hasBeenUnlocked;
      }

      void becomesActive() {
        hasbeenActivated = true;
      }

      void becomesInactive() {
        hasbeenActivated = false;
      }

      void becomesPressed() {
        hasBeenPressed = true;
      }

      void becomesUnpressed() {
        hasBeenPressed = false;
      }

      void becomesUnlocked() {
        hasBeenUnlocked = true;
      }

      void becomesLocked() {
        hasBeenUnlocked = false;
      }

  private:
      bool hasBeenPressed;
      bool hasbeenActivated;
      bool hasBeenUnlocked;
};