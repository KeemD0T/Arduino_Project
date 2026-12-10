#pragma once 
#include "color.h"


class Icon {
  public:
    Icon() {
      frame_num = IDOL_FRAME;
    }

    virtual void draw() {}

    int get_frame_num() {
      return frame_num;
    }

    void load_animation() {
      frame_num = 0;
    }

    void play_animation() {
      draw();
      frame_num = ++frame_num % MAX_FRAME_ICON_ANI;
    }

    void stop_animation() {
      frame_num = IDOL_FRAME;
      draw();
    }

  protected:
    int frame_num;
};