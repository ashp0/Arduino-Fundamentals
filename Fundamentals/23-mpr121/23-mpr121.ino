// Ashwin Paudel
// MPR121 capacitive touch sensor — prints which of the 12 pads
// were just touched or released.
// Board: Arduino Uno R4 | Component: MPR121
// Library: Adafruit MPR121

#include <Wire.h>
#include "Adafruit_MPR121.h"

#ifndef _BV
#define _BV(bit) (1 << (bit))
#endif

Adafruit_MPR121 touchSensor = Adafruit_MPR121();

uint16_t prevTouched = 0;

void setup() {
  Serial.begin(9600);
  while (!Serial) delay(10);

  Serial.println("MPR121 Capacitive Touch Test");

  if (!touchSensor.begin(0x5A)) {
    Serial.println("MPR121 not found — check wiring!");
    while (1);
  }
  Serial.println("MPR121 ready.");
}

void loop() {
  uint16_t currTouched = touchSensor.touched();

  for (uint8_t i = 0; i < 12; i++) {
    bool nowTouched  = currTouched & _BV(i);
    bool wasTouched  = prevTouched  & _BV(i);

    if (nowTouched && !wasTouched) {
      Serial.print(i); Serial.println(" touched");
    }
    if (!nowTouched && wasTouched) {
      Serial.print(i); Serial.println(" released");
    }
  }

  prevTouched = currTouched;
}
