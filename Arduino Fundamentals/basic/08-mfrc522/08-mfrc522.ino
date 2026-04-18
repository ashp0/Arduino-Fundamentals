// Ashwin Paudel
// Scans for RFID cards using the MFRC522 module.
// Prints the card type and 4-byte UID to the serial monitor.
// Board: Arduino Uno R4 | Component: RFID-RC522 Module

#include "rfid1.h"

RFID1 rfid;

void setup() {
  Serial.begin(9600);
  rfid.begin(7, 5, 4, 3, 6, 2); // IRQ, SCK, MOSI, MISO, SDA, RST
  delay(100);
  rfid.init();
}

void loop() {
  uchar status;
  uchar cardData[MAX_LEN];

  status = rfid.request(PICC_REQIDL, cardData);
  if (status != MI_OK) return;

  Serial.print("Card type: ");
  Serial.println(rfid.readCardType(cardData));

  // Anti-collision: get the 4-byte serial number
  status = rfid.anticoll(cardData);
  if (status == MI_OK) {
    Serial.print("UID: ");
    for (int i = 0; i < 4; i++) {
      Serial.print(cardData[i], HEX);
    }
    Serial.println();
    Serial.println();
  }

  delay(500);
  rfid.halt();
}
