// Ashwin Paudel
// Blinks an LED on pin 9 with a 500ms on/off cycle.
// Board: Arduino Uno R4 | Component: LED

const int LED_PIN = 9;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);
}
