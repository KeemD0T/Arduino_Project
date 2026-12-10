#pragma once
#include "gamebase.h"
#include "flappyplayer.h"
#include "flappyicon.h"

class FlappyGame : public GameBase {
  public:
  FlappyGame() :
    GameBase(1, 1, MAIN_MENU_INDEX, 0),
    flappy_player()
      {icon = FlappyIcon();}

  private:
    FlappyPlayer flappy_player;

};