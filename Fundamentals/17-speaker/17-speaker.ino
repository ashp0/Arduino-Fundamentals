// Ashwin Paudel
// Plays a simple melody through an audio module + speaker using tone().
// Board: Arduino Uno R4 | Component: Audio Module + Speaker

#include "pitches.h"

const int SPEAKER_PIN = 8;

int notes[]     = { NOTE_C4, NOTE_G3, NOTE_G3, NOTE_A3, NOTE_G3, 0, NOTE_B3, NOTE_C4 };
int durations[] = { 4, 8, 8, 4, 4, 4, 4, 4 };

void setup() {
  for (int i = 0; i < 8; i++) {
    int noteLen  = 1000 / durations[i];
    int pauseLen = noteLen * 1.30;
    tone(SPEAKER_PIN, notes[i], noteLen);
    delay(pauseLen);
    noTone(SPEAKER_PIN);
  }
}

void loop() {}
