

class Buzzer {
  public:

    Buzzer(uint8_t pin) : pin(pin) {
      pinMode(pin, INPUT);
    }

    void blip(uint16_t freq) {
      tone(pin, freq, BLIP_TIME);
    }

    void descending_pew(uint16_t start_freq, uint8_t step_delay) {

        int start_time = millis(); // FIXME - NEEDS DIFF DATA TYPE OR THIS FINE?
        int last_time = start_time;
        uint8_t i = 0;
        while (millis() < start_time + (STEPS * STEP_TIME)) {
          if (millis() > last_time + STEP_TIME) {
            tone(pin, start_freq - (i * (.1 * start_freq)));
            last_time = millis();
          }
        }


        for (uint8_t i = 0; i < 6; i++) {
        // int t = 50 - (t * 7);
        tone(BUZZER_PIN_NUMBER, 7000 - (i * 1000), 15);
  }

    }


  
  private:
    uint8_t pin;
    const uint8_t BLIP_TIME = 30;
    const uint8_t STEPS = 6;
    const uint8_t STEP_TIME = 15;

};