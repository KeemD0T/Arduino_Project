#pragma once
#include "gamebase.h"
#include "dinosaurplayer.h"
#include "dinosauricon.h"

class DinosaurGame : public GameBase {
  public:
  DinosaurGame() :
    GameBase(1, 2, MAIN_MENU_INDEX, 0),
    dinosaur_player() 
      {icon = DinosaurIcon();}

  private:
    DinosaurPlayer dinosaur_player;

};