// Ashwin Paudel
// Simple button → LED: hold the button to keep the LED on.
// Board: Arduino Uno R4 | Component: Button + LED

const int BTN_PIN = 12;
const int LED_PIN = 13;

void setup() {
  pinMode(BTN_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  bool pressed = digitalRead(BTN_PIN);
  digitalWrite(LED_PIN, pressed ? HIGH : LOW);
}
