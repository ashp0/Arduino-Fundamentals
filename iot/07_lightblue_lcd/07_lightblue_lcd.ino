// Ashwin Paudel
// BLE peripheral that accepts text from a central device and displays
// it on a 16x2 I2C LCD. Great for testing BLE from the LightBlue app.
// Board: Arduino Uno R4 WiFi | Component: LCD 1602 (I2C)
// Libraries: LiquidCrystal I2C, ArduinoBLE

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoBLE.h>

#define SVC_UUID  "19B10002-E8AA-548E-4F6C-D104768A1214"
#define CHAR_UUID "19B10003-E8AA-548E-4F6C-D104768A1214"

BLEService        textService(SVC_UUID);
char              blankValue[] = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
BLECharacteristic textChar(CHAR_UUID, BLERead | BLEWrite, blankValue);

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  while (!Serial);

  if (!BLE.begin()) {
    Serial.println("BLE init failed!");
    while (1);
  }

  BLE.setLocalName("UNO R4 BLE");
  BLE.setAdvertisedService(textService);
  textService.addCharacteristic(textChar);
  BLE.addService(textService);
  BLE.advertise();
  Serial.println("BLE advertising as 'UNO R4 BLE'");

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Bluetooth LCD");
}

void loop() {
  BLEDevice central = BLE.central();
  if (!central) return;

  Serial.print("Connected: "); Serial.println(central.address());

  while (central.connected()) {
    if (!textChar.written()) continue;

    int len = textChar.valueLength();
    byte buf[len + 1];
    textChar.readValue(buf, len);
    buf[len] = '\0';

    Serial.print("Received: "); Serial.println((char*)buf);

    lcd.clear();
    lcd.setCursor(0, 0); lcd.print("Message:");
    lcd.setCursor(0, 1); lcd.print((char*)buf);
  }

  Serial.print("Disconnected: "); Serial.println(central.address());
}
