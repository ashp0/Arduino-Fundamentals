// Ashwin Paudel
// Rotates a 28BYJ-48 stepper motor one full revolution CW at 5 RPM,
// then one full revolution CCW at 15 RPM, with a 1s pause between each.
// Board: Arduino Uno R4 | Component: 28BYJ-48 + ULN2003

#include <Stepper.h>

#define STEPS_PER_REV 2038

Stepper motor(STEPS_PER_REV, 2, 3, 4, 5); // IN1, IN3, IN2, IN4

void setup() {}

void loop() {
  motor.setSpeed(5);
  motor.step(STEPS_PER_REV);  // one revolution CW
  delay(1000);

  motor.setSpeed(15);
  motor.step(-STEPS_PER_REV); // one revolution CCW
  delay(1000);
}
