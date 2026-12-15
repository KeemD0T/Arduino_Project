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
        return hasBeenActivated;
      }

      bool isPressed() const {
        return hasBeenPressed;
      }

      bool isUnlocked() const {
        return hasBeenUnlocked;
      }

      void becomesActive() {
        hasBeenActivated = true;
      }

      void becomesInactive() {
        hasBeenActivated = false;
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
      bool hasBeenActivated;
      bool hasBeenUnlocked;
};