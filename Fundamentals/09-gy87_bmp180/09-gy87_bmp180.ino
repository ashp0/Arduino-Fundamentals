// Ashwin Paudel
// BMP180 barometric pressure, temperature, and altitude reader.
// Board: Arduino Uno R4 | Component: GY-87 (BMP180 only)
// Library: Adafruit BMP085 Library

#include <Adafruit_BMP085.h>

Adafruit_BMP085 barometer;

void setup() {
  Serial.begin(9600);
  if (!barometer.begin()) {
    Serial.println("BMP180 not detected — check wiring!");
    while (1);
  }
  Serial.println("BMP180 online.");
}

void loop() {
  Serial.println("\n--- BMP180 Reading ---");
  Serial.print("Temperature : "); Serial.print(barometer.readTemperature()); Serial.println(" °C");
  Serial.print("Pressure    : "); Serial.print(barometer.readPressure());    Serial.println(" Pa");
  Serial.print("Altitude    : "); Serial.print(barometer.readAltitude());    Serial.println(" m");
  Serial.print("Sea level P : "); Serial.print(barometer.readSealevelPressure()); Serial.println(" Pa");
  Serial.println("--- BMP180 Reading ---\n");
  delay(500);
}
