// Ashwin Paudel
// Measures distance with an HC-SR04 ultrasonic sensor and displays
// the result on a 16x2 I2C LCD.
// Board: Arduino Uno R4 | Component: Ultrasonic Module + I2C LCD

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int ECHO_PIN = 3;
const int TRIG_PIN = 4;

float measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  // Speed of sound: 340 m/s -> divide pulse width by 58 to get cm
  return pulseIn(ECHO_PIN, HIGH) / 58.0f;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  lcd.init();
  lcd.clear();
  lcd.backlight();
}

void loop() {
  float dist = measureDistance();

  lcd.setCursor(0, 0);
  lcd.print("Distance:");
  lcd.setCursor(0, 1);
  lcd.print("               "); // clear previous reading
  lcd.setCursor(7, 1);
  lcd.print(dist);
  lcd.setCursor(14, 1);
  lcd.print("cm");

  delay(800);
}
