#pragma once
#include "gamebase.h"
#include "flappyplayer.h"

class FlappyGame : public GameBase {
  FlappyGame() :
    GameBase(1, 1, MAIN_MENU_INDEX, 0),
    flappy_player() {}

  private:
    FlappyPlayer flappy_player;

};