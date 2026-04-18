// Ashwin Paudel
// Drives a 7-segment display through a 74HC595 shift register,
// cycling through 0-9 and A-F one digit per second.
// Board: Arduino Uno R4 | Component: 74HC595

const int LATCH_PIN = 12; // ST_CP
const int CLOCK_PIN = 8;  // SH_CP
const int DATA_PIN  = 11; // DS

// Segment byte patterns for 0-9, A-F (common cathode)
const int DIGIT_MAP[16] = {
  252, 96, 218, 242, 102, 182, 190, 224,
  254, 246, 238, 62,  156, 122, 158, 142
};

void setup() {
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(DATA_PIN,  OUTPUT);
}

void loop() {
  for (int digit = 0; digit < 16; digit++) {
    digitalWrite(LATCH_PIN, LOW);
    shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, DIGIT_MAP[digit]);
    digitalWrite(LATCH_PIN, HIGH);
    delay(1000);
  }
}
