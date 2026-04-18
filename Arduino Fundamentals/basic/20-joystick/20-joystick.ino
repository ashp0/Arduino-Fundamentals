// Ashwin Paudel
// Reads X, Y axes and button (Z) from a joystick module and prints them.
// Board: Arduino Uno R4 | Component: Joystick Module

const int JOY_X  = A0;
const int JOY_Y  = A1;
const int JOY_SW = 8;

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  Serial.print("X: "); Serial.print(analogRead(JOY_X), DEC);
  Serial.print(" | Y: "); Serial.print(analogRead(JOY_Y), DEC);
  Serial.print(" | Z: "); Serial.println(digitalRead(JOY_SW));
  delay(50);
}
