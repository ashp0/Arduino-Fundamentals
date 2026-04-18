// Ashwin Paudel
// Cycles an RGB LED through a palette of colours using PWM.
// Board: Arduino Uno R4 | Component: RGB LED

const int RED_PIN   = 11;
const int GREEN_PIN = 10;
const int BLUE_PIN  = 9;

// Set RGB LED to a specific colour
void setColour(int r, int g, int b) {
  analogWrite(RED_PIN,   r);
  analogWrite(GREEN_PIN, g);
  analogWrite(BLUE_PIN,  b);
}

void setup() {
  pinMode(RED_PIN,   OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN,  OUTPUT);
}

void loop() {
  // Primary colours
  setColour(255, 0,   0);   delay(1000); // Red
  setColour(0,   255, 0);   delay(1000); // Green
  setColour(0,   0,   255); delay(1000); // Blue

  // Mixed colours
  setColour(255, 0,   252); delay(1000); // Magenta
  setColour(237, 109, 0);   delay(1000); // Orange
  setColour(255, 215, 0);   delay(1000); // Yellow
  setColour(34,  139, 34);  delay(1000); // Forest Green
  setColour(0,   112, 255); delay(1000); // Sky Blue
  setColour(0,   46,  90);  delay(1000); // Indigo
  setColour(128, 0,   128); delay(1000); // Purple
}
