// Ashwin Paudel
// Plays a short melody once on a passive buzzer via tone().
// Board: Arduino Uno R4 | Component: Passive Buzzer

#include "pitches.h"

const int BUZZER_PIN = 9;

int notes[]     = { NOTE_C4, NOTE_G3, NOTE_G3, NOTE_A3, NOTE_G3, 0, NOTE_B3, NOTE_C4 };
int durations[] = { 4, 8, 8, 4, 4, 4, 4, 4 }; // 4 = quarter, 8 = eighth

void setup() {
  for (int i = 0; i < 8; i++) {
    int noteLen    = 1000 / durations[i];
    int pauseLen   = noteLen * 1.30;
    tone(BUZZER_PIN, notes[i], noteLen);
    delay(pauseLen);
    noTone(BUZZER_PIN);
  }
}

void loop() {
  // Melody plays once — nothing to loop
}
