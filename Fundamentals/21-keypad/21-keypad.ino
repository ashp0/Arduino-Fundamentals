// Ashwin Paudel
// Reads keypress and key-release events from a 4x4 matrix keypad
// and reports them over Serial.
// Board: Arduino Uno R4 | Component: 4x4 Keypad
// Library: Adafruit Keypad

#include "Adafruit_Keypad.h"

const byte ROWS = 4, COLS = 4;

char keyLayout[ROWS][COLS] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

byte rowPins[ROWS] = { 2, 3, 4, 5 };
byte colPins[COLS] = { 8, 9, 10, 11 };

Adafruit_Keypad pad = Adafruit_Keypad(makeKeymap(keyLayout), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  pad.begin();
}

void loop() {
  pad.tick();
  while (pad.available()) {
    keypadEvent ev = pad.read();
    Serial.print((char)ev.bit.KEY);
    if      (ev.bit.EVENT == KEY_JUST_PRESSED)  Serial.println(" pressed");
    else if (ev.bit.EVENT == KEY_JUST_RELEASED)  Serial.println(" released");
  }
  delay(10);
}
