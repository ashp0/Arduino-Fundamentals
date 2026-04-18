// Ashwin Paudel
// Reads a PIR motion sensor. Prints a detection message when motion is sensed.
// Board: Arduino Uno R4 | Component: PIR Motion Sensor

const int PIR_PIN = 2;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
}

void loop() {
  bool motionActive = digitalRead(PIR_PIN);

  if (motionActive) {
    Serial.println("Motion detected!");
  } else {
    Serial.println("Monitoring...");
    delay(100);
  }
}
