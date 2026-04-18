// Ashwin Paudel
// DHT11 humidity & temperature reader. Also computes the heat index.
// Board: Arduino Uno R4 | Component: DHT11
// Library: DHT sensor library by Adafruit

#include <DHT.h>

#define DHT_PIN  11
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(9600);
  Serial.println(F("DHT11 initialising..."));
  dht.begin();
}

void loop() {
  delay(2000); // sensor is slow — wait between reads

  float humidity  = dht.readHumidity();
  float tempC     = dht.readTemperature();
  float tempF     = dht.readTemperature(true);

  if (isnan(humidity) || isnan(tempC) || isnan(tempF)) {
    Serial.println(F("Read failed — retrying..."));
    return;
  }

  float heatIndexC = dht.computeHeatIndex(tempC, humidity, false);
  float heatIndexF = dht.computeHeatIndex(tempF, humidity);

  Serial.print(F("Humidity: "));    Serial.print(humidity);
  Serial.print(F("%  Temp: "));     Serial.print(tempC);
  Serial.print(F("°C / "));        Serial.print(tempF);
  Serial.print(F("°F  HeatIdx: ")); Serial.print(heatIndexC);
  Serial.print(F("°C / "));        Serial.print(heatIndexF);
  Serial.println(F("°F"));
}
