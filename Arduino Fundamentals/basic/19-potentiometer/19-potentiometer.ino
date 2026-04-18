// Ashwin Paudel
// Reads a potentiometer and uses it to dim an LED via PWM.
// Also logs raw and mapped values to Serial.
// Board: Arduino Uno R4 | Component: Potentiometer + LED

const int POT_PIN = A0;
const int LED_PIN = 9;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw     = analogRead(POT_PIN);
  int mapped  = map(raw, 0, 1023, 0, 255);

  Serial.print("Raw: ");    Serial.print(raw);
  Serial.print("  PWM: ");  Serial.println(mapped);

  analogWrite(LED_PIN, mapped);
  delay(1000);
}
