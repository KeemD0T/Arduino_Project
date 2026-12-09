#pragma once
#include "gamebase.h"
#include "flappyplayer.h"

class FlappyGame : public GameBase {
  FlappyGame :
    Mode(1, 0),
    GameBase(1, flappy_icon), 
    flappy_player() {}

  private:
    FlappyPlayer flappy_player;

};