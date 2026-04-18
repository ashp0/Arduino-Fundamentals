// Ashwin Paudel
// Reads light intensity from a photoresistor on pin A0 and logs it
// to the serial console every 10ms.
// Board: Arduino Uno R4 | Component: Photoresistor

const int LIGHT_SENSOR_PIN = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int rawLight = analogRead(LIGHT_SENSOR_PIN);
  Serial.println(rawLight);
  delay(10);
}
