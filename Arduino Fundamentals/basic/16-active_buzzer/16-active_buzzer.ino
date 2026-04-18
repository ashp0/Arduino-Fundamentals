// Ashwin Paudel
// Drives an active buzzer on pin 8 — 1 second on, 1 second off.
// Board: Arduino Uno R4 | Component: Active Buzzer

const int BUZZER_PIN = 8;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(1000);
  digitalWrite(BUZZER_PIN, LOW);
  delay(1000);
}
