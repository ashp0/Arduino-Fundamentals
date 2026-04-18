// Ashwin Paudel
// Monitors a tilt switch and prints its digital state to the serial monitor.
// Board: Arduino Uno R4 | Component: Tilt Switch

const int TILT_PIN = 2;

void setup() {
  Serial.begin(9600);
  pinMode(TILT_PIN, INPUT);
}

void loop() {
  int tiltState = digitalRead(TILT_PIN);
  Serial.println(tiltState);
  delay(10);
}
