// class BuzzerTrigger {
//   public:
//     BuzzerTrigger() {
//       pinMode(INVADERS_BUZZER_PIN, OUTPUT);
//       pinMode(FLAPPY_BUZZER_PIN, OUTPUT);
//       digitalWrite(INVADERS_BUZZER_PIN, HIGH);
//       digitalWrite(FLAPPY_BUZZER_PIN, HIGH);
//     }

//     void buzz_invaders() {
//       while (millis() < start_time + 10) {
//         if (millis() > last_time + step_delay) {
//           tone(pin, start_freq - (i * (.18 * start_freq)), step_delay);
//           start_time = millis();
//         }
//     }
      
//     }

//   private:
//     unsigned long start_time;
// };