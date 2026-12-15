

class Buzzer {
  public:

    Buzzer(uint8_t pin) : pin(pin) {
      pinMode(pin, INPUT);
    }

    void blip(uint16_t freq) {
      tone(pin, freq, BLIP_TIME);
    }

    void descending_pew(uint16_t start_freq, uint8_t step_delay) {

        start_time = millis(); // FIXME - NEEDS DIFF DATA TYPE OR THIS FINE?
        last_time = start_time;
        i = 0;
        tone(pin, start_freq, step_delay * .18);
        while (millis() < start_time + (STEPS * step_delay)) {
          if (millis() > last_time + step_delay) {
            tone(pin, start_freq - (i * (.18 * start_freq)), step_delay);
            last_time = millis();
          }
        }


        // for (uint8_t i = 0; i < 6; i++) {
        // // int t = 50 - (t * 7);
        // tone(pin, 7000 - (i * 1000), 15);
        // }

    }

        void ascending_pew(uint16_t start_freq, uint8_t step_delay) {

        start_time = millis(); // FIXME - NEEDS DIFF DATA TYPE OR THIS FINE?
        last_time = start_time;
        i = 0;
        tone(pin, start_freq, step_delay * .18);
        while (millis() < start_time + (STEPS * step_delay)) {
          if (millis() > last_time + step_delay) {
            tone(pin, start_freq + (i * (.18 * start_freq)), step_delay);
            last_time = millis();
          }
        }

    }


  
  private:
    uint8_t pin;
    const uint8_t BLIP_TIME = 30;
    const uint8_t STEPS = 5;
    const uint8_t STEP_TIME = 15;
    
    uint8_t i;
    unsigned long start_time;
    unsigned long last_time;

};