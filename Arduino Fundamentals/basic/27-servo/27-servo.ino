// Ashwin Paudel
// Sweeps a servo from 0° to 180° and back in 10° steps.
// Board: Arduino Uno R4 | Component: SG90 Servo

#include <Servo.h>

const int SERVO_PIN = 9;
Servo arm;

void setup() {
  arm.attach(SERVO_PIN);
}

void loop() {
  for (int angle = 0; angle < 180; angle += 10) {
    arm.write(angle);
    delay(50);
  }
  for (int angle = 180; angle > 0; angle -= 10) {
    arm.write(angle);
    delay(50);
  }
}
