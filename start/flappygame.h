#pragma once
#include "gamebase.h"
#include "flappyplayer.h"

class FlappyGame : public GameBase {


  private:
    FlappyPlayer flappy_player;

    FlappyPlayer* get_player() {
      return static_cast<FlappyPlayer*>(player);
    }

};