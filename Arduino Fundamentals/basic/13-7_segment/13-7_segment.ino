// Ashwin Paudel
// Displays 1-9 and A-F on a 7-segment display, one character per second.
// Board: Arduino Uno R4 | Component: 7-Segment Display

// Segment pin assignments
const int SEG_A = 7, SEG_B = 6, SEG_C = 5, SEG_D = 11;
const int SEG_E = 10, SEG_F = 8, SEG_G = 9, SEG_DP = 4;

void allOff() {
  for (int p = 4; p <= 11; p++) digitalWrite(p, LOW);
}

void showChar(bool a, bool b, bool c, bool d, bool e, bool f, bool g) {
  allOff();
  digitalWrite(SEG_A, a); digitalWrite(SEG_B, b); digitalWrite(SEG_C, c);
  digitalWrite(SEG_D, d); digitalWrite(SEG_E, e); digitalWrite(SEG_F, f);
  digitalWrite(SEG_G, g);
}

void setup() {
  for (int p = 4; p <= 11; p++) pinMode(p, OUTPUT);
  allOff();
}

void loop() {
  showChar(0,1,1,0,0,0,0); delay(1000); // 1
  showChar(1,1,0,1,1,0,1); delay(1000); // 2
  showChar(1,1,1,1,0,0,1); delay(1000); // 3
  showChar(0,1,1,0,0,1,1); delay(1000); // 4
  showChar(1,0,1,1,0,1,1); delay(1000); // 5
  showChar(1,0,1,1,1,1,1); delay(1000); // 6
  showChar(1,1,1,0,0,0,0); delay(1000); // 7
  showChar(1,1,1,1,1,1,1); delay(1000); // 8
  showChar(1,1,1,1,0,1,1); delay(1000); // 9
  showChar(1,1,1,0,1,1,1); delay(1000); // A
  showChar(0,0,1,1,1,1,1); delay(1000); // b
  showChar(1,0,0,1,1,1,0); delay(1000); // C
  showChar(0,1,1,1,1,0,1); delay(1000); // d
  showChar(1,0,0,1,1,1,1); delay(1000); // E
  showChar(1,0,0,0,1,1,1); delay(1000); // F
}
