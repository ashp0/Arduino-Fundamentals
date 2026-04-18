// Ashwin Paudel
// Receives and decodes IR remote signals, mapping raw command codes
// to human-readable key labels.
// Board: Arduino Uno R4 | Component: IR Receiver
// Library: IRremote by shirriff, z3t0, ArminJo

#include <IRremote.h>

const int IR_PIN = 2;

String mapIRCode(long code) {
  switch (code) {
    case 0x16: return "0";
    case 0x0C: return "1";
    case 0x18: return "2";
    case 0x5E: return "3";
    case 0x08: return "4";
    case 0x1C: return "5";
    case 0x5A: return "6";
    case 0x42: return "7";
    case 0x52: return "8";
    case 0x4A: return "9";
    case 0x09: return "+";
    case 0x15: return "-";
    case 0x07: return "EQ";
    case 0x0D: return "U/SD";
    case 0x19: return "CYCLE";
    case 0x44: return "PLAY/PAUSE";
    case 0x43: return "FORWARD";
    case 0x40: return "BACKWARD";
    case 0x45: return "POWER";
    case 0x47: return "MUTE";
    case 0x46: return "MODE";
    default:   return "UNKNOWN";
  }
}

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  if (!IrReceiver.decode()) return;

  IrReceiver.printIRResultShort(&Serial);
  Serial.println(mapIRCode(IrReceiver.decodedIRData.command));
  Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
  IrReceiver.resume();
}
