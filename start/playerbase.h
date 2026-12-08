class PlayerBase {

  public:
    virtual ~PlayerBase() {
      lives = 0;
      position = 0;
    }

    PlayerBase(int lives_in) {
      lives = lives_in;
      position = 0;
    }

     PlayerBase(int lives_in, int position_in) {
      lives = lives_in;
      position = position_in;
    }

    void remove_life() {
      lives--;
    }

    int get_lives() {
      return lives;
    }

  protected:
    int lives;
    int position;

};