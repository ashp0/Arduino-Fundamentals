// Ashwin Paudel
// BLE Environmental Monitor: reads temperature and humidity from a DHT11
// and exposes them as standard BLE Environmental Sensing characteristics.
// Pair with any BLE-capable phone to read live sensor data.
// Board: Arduino Uno R4 | Components: DHT11
// Libraries: DHT sensor library (Adafruit), ArduinoBLE

#include <DHT.h>
#include <ArduinoBLE.h>

#define DHT_PIN  11
#define DHT_TYPE DHT11

// BLE UUIDs per Bluetooth SIG spec
// Service:  Environmental Sensing (0x181A)
// Temp:     Temperature (0x2A6E)
// Humidity: Humidity    (0x2A6F)
BLEService envService("181A");
BLEShortCharacteristic         tempChar("2A6E", BLERead | BLENotify);
BLEUnsignedShortCharacteristic humChar ("2A6F", BLERead | BLENotify);

DHT sensor(DHT_PIN, DHT_TYPE);

const unsigned long READ_INTERVAL = 5000;
unsigned long lastRead = 0;

void setupBLE() {
  BLE.setLocalName("UNO R4 Home");
  BLE.setAdvertisedService(envService);
  envService.addCharacteristic(tempChar);
  envService.addCharacteristic(humChar);
  BLE.addService(envService);

  tempChar.writeValue(0);
  humChar.writeValue(0);

  BLE.setEventHandler(BLEConnected,    [](BLEDevice c) {
    digitalWrite(LED_BUILTIN, HIGH);
    Serial.print("Connected: "); Serial.println(c.address());
  });
  BLE.setEventHandler(BLEDisconnected, [](BLEDevice c) {
    digitalWrite(LED_BUILTIN, LOW);
    Serial.print("Disconnected: "); Serial.println(c.address());
  });

  BLE.advertise();
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  sensor.begin();

  if (!BLE.begin()) {
    Serial.println("BLE init failed!");
    while (1);
  }
  setupBLE();
  Serial.println("BLE environmental monitor running.");
}

void loop() {
  BLE.poll();

  if (lastRead == 0 || millis() - lastRead > READ_INTERVAL) {
    float hum  = sensor.readHumidity();
    float temp = sensor.readTemperature();

    if (isnan(hum) || isnan(temp)) {
      Serial.println("DHT read failed, retrying...");
      return;
    }

    Serial.print("Humidity: "); Serial.print(hum);
    Serial.print("%  Temp: "); Serial.print(temp); Serial.println(" °C");

    tempChar.writeValue((short)round(temp * 100.0f));
    humChar.writeValue((unsigned short)round(hum  * 100.0f));
    lastRead = millis();
  }
}
