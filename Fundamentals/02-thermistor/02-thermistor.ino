// Ashwin Paudel
// Thermistor temperature reader — converts raw ADC reading to °C and °F
// using the Steinhart-Hart beta equation.
// Board: Arduino Uno R4 | Component: Thermistor

const int THERM_PIN  = A0;
const int BETA_VAL   = 3950;   // thermistor beta coefficient
const int PULLUP_KOHM = 10;    // pull-up resistor in kΩ

void setup() {
  Serial.begin(9600);
}

void loop() {
  int adcVal = analogRead(THERM_PIN);

  // Steinhart-Hart simplified equation
  float celsius    = BETA_VAL / (log((1025.0 * PULLUP_KOHM / adcVal - PULLUP_KOHM) / PULLUP_KOHM) + BETA_VAL / 298.0) - 273.0;
  float fahrenheit = celsius * 1.8 + 32.0;

  Serial.print("Temp: ");
  Serial.print(celsius);
  Serial.println(" °C");

  Serial.print("Temp: ");
  Serial.print(fahrenheit);
  Serial.println(" °F");

  delay(200);
}
