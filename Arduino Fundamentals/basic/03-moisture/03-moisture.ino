// Ashwin Paudel
// Reads raw soil-moisture level from an analog sensor on A0
// and streams the value every 100 ms.
// Board: Arduino Uno R4 | Component: Soil Moisture Sensor

const int MOISTURE_PIN = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int moistureLevel = analogRead(MOISTURE_PIN);
  Serial.println(moistureLevel);
  delay(100);
}
