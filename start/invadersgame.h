#pragma once
#include "gamebase.h"
#include "invadersplayer.h"

class InvadersGame : public GameBase {




  private:
    InvadersPlayer invaders_player;

    InvadersPlayer* get_player() {
      return static_cast<InvadersPlayer*>(player);
    }

};