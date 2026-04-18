// Ashwin Paudel
// DC motor direction control via serial input ('A' = CW, 'B' = CCW).
// Runs for 3 seconds then auto-stops.
// Board: Arduino Uno R4 | Component: DC Motor + TA6586

const int MOTOR_A = 9;   // forward
const int MOTOR_B = 10;  // backward

void stopMotor()               { analogWrite(MOTOR_A, 0);     analogWrite(MOTOR_B, 0); }
void spinCW(int spd)           { analogWrite(MOTOR_B, 0);     analogWrite(MOTOR_A, spd); }
void spinCCW(int spd)          { analogWrite(MOTOR_A, 0);     analogWrite(MOTOR_B, spd); }

void setup() {
  pinMode(MOTOR_A, OUTPUT);
  pinMode(MOTOR_B, OUTPUT);
  Serial.begin(9600);
  Serial.println("Send 'A' for clockwise, 'B' for counter-clockwise.");
}

void loop() {
  if (Serial.available() > 0) {
    int cmd = Serial.read();
    switch (cmd) {
      case 'A':
        spinCW(255);
        Serial.println("Spinning clockwise.");
        break;
      case 'B':
        spinCCW(255);
        Serial.println("Spinning counter-clockwise.");
        break;
    }
  }
  delay(3000);
  stopMotor();
}
