// Ashwin Paudel
// Toggles a relay on pin 8 every second.
// Board: Arduino Uno R4 | Component: Relay

const int RELAY_PIN = 8;

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
}

void loop() {
  digitalWrite(RELAY_PIN, HIGH);
  delay(1000);
  digitalWrite(RELAY_PIN, LOW);
  delay(1000);
}
