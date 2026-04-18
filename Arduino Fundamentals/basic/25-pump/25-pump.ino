// Ashwin Paudel
// Runs a water pump for 5 seconds then shuts off.
// Board: Arduino Uno R4 | Component: Water Pump + TA6586

const int PUMP_FWD = 10;
const int PUMP_REV = 9;

void setup() {
  pinMode(PUMP_FWD, OUTPUT);
  pinMode(PUMP_REV, OUTPUT);

  // Activate the pump
  digitalWrite(PUMP_REV, HIGH);
  digitalWrite(PUMP_FWD, LOW);
  delay(5000);

  // Shut it down
  digitalWrite(PUMP_REV, LOW);
  digitalWrite(PUMP_FWD, LOW);
}

void loop() {}
