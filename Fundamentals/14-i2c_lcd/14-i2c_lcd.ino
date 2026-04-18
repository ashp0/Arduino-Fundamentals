// Ashwin Paudel
// Displays a two-line greeting on a 16x2 I2C LCD.
// Board: Arduino Uno R4 | Component: LCD 1602 (I2C)
// Library: LiquidCrystal I2C by Frank de Brabander

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.clear();
  lcd.backlight();

  lcd.setCursor(2, 0);
  lcd.print("Hello world!");

  lcd.setCursor(2, 1);
  lcd.print("LCD Tutorial");
}

void loop() {
  // Nothing to do — display is static
}
