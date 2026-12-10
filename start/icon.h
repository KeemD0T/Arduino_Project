#pragma once 
#include "color.h"
#include "frame.h"


class Icon {
  public:
    Icon() {
      fill_basic(GRAY, BLACK);
      frame_num = IDOL_FRAME;
    }

    Icon(Color active_in, Color idol_in) {
      fill_basic(active_in, idol_in);
      frame_num = IDOL_FRAME;
    }

    Icon(Color colors_in[MAX_FRAME_ICON]) {
      for (int frame = 0; frame < MAX_FRAME_ICON; frame++) {
        frames[frame].fill(colors_in[frame]);
      }
    }

    void paint(Color color_in, int row_in, int col_in, int frame_in) {
      frames[frame_in].paint(color_in, row_in, col_in);
    }

    void fill(Color colors_in[MAX_FRAME_ICON]) {
      for (int frame = 0; frame < MAX_FRAME_ICON; frame++) {
        frames[frame].fill(colors_in[frame]);
      }
    }

    void fill_basic(Color active_in, Color idol_in) {
      Color colors_custom[MAX_FRAME_ICON];

      for (int color = 0; color < MAX_FRAME_ICON_ANI; color++) {
        colors_custom[color] = active_in;
      }

      colors_custom[IDOL_FRAME] = idol_in;

      fill(colors_custom);
    }

    Frame get_frame() {
      return frames[frame_num];
    }

    int get_frame_num() {
      return frame_num;
    }

    void load_animation() {
      frame_num = 0;
    }

    void play_animation(int slot_in) {
      frames[frame_num].draw(slot_in);
      frame_num = ++frame_num % MAX_FRAME_ICON_ANI;
    }

    void stop_animation(int slot_in) {
      frame_num = IDOL_FRAME;
      frames[frame_num].draw(slot_in);
    }

  private:
    Frame frames[MAX_FRAME_ICON]; 
    int frame_num;
};