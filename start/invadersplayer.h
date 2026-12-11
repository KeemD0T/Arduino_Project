#pragma once

class InvadersPlayer{
   public:
    InvadersPlayer() :
      color(DEFAULT_INVADER_PLAYER_COLOR),
      hit(false),
      eliminated_all(false) {}
    
    // getters

    void set_color(Color color_in) {
      color = color_in;
    }

    Color get_color() {
      return color;
    }

    bool got_hit() const {
      return hit;
    }

    void becomes_hit() {
      hit = true;
    }

    void has_won() {
      eliminated_all = true;
    }

    bool won() {
      return eliminated_all;
    }
    
    // draws the Player
    // calls: draw_with_rgb
    void draw(int x_in) {
      draw_with_rgb(color, x_in);
    }
    
    // draws black where the Player used to be
    // calls: draw_with_rgb
    void erase(int x_in) {
      draw_with_rgb(BLACK, x_in);
    }

    void next() {
      hit = false;
      eliminated_all = false;
    }

    void initialize() {
      color = DEFAULT_INVADER_PLAYER_COLOR;
      hit = false;
      eliminated_all = false;
    }

  private:
    bool hit;
    bool eliminated_all;
    Color color;
    
    // draws the player
    void draw_with_rgb(Color color_in, int x_in) {
      matrix.drawPixel(x_in, PLAYER_HEIGHT - 1, color_in.to_333());
      matrix.drawPixel(x_in, PLAYER_HEIGHT, color_in.to_333());
      matrix.drawPixel(x_in + 1, PLAYER_HEIGHT, color_in.to_333());
      matrix.drawPixel(x_in - 1, PLAYER_HEIGHT, color_in.to_333());
    }
};