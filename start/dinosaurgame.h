#pragma once
#include "gamebase.h"

class DinosaurGame : public GameBase {
  FlappyGame :
    Mode(1, 0),
    GameBase(1, dinosaur_icon), 
    dinosaur_player() {}

  private:
    DinosaurPlayer dinosaur_player;

};