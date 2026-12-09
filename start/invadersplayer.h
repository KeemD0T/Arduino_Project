#pragma once

class InvadersPlayer{
   public:
    InvadersPlayer() :
      position(0), 
      color(RED),
      hit(false) {}
    
    // getters
    int get_position() const {
      return position;
    }

    // setter
    void set_x(int x_in) {
      x = x_in;
    }

    void set_color(Color color_in) {
      color = color_in;
    }

    bool get_color() {
      return color;
    }

    bool got_hit() const {
      return hit;
    }

    void becomes_hit() {
      hit = true;
    }
    
    // draws the Player
    // calls: draw_with_rgb
    void draw() {
      draw_with_rgb(color);
    }
    
    // draws black where the Player used to be
    // calls: draw_with_rgb
    void erase() {
      draw_with_rgb(BLACK);
    }

    void reset() {
      x = 0;
      color = RED;
      hit = false;
    }

  private:
    int position;
    bool hit;
    Color color;

    // sets private data members x and y to initial values
    void initialize(int x_in) {
      x = x_in;
    }
    
    // draws the player
    void draw_with_rgb(Color color_in) {
      matrix.drawPixel(x, PLAYER_HEIGHT - 1, color_in.to_333());
      matrix.drawPixel(x, PLAYER_HEIGHT, color_in.to_333());
      matrix.drawPixel(x + 1, PLAYER_HEIGHT, color_in.to_333());
      matrix.drawPixel(x - 1, PLAYER_HEIGHT, color_in.to_333());
    }
};