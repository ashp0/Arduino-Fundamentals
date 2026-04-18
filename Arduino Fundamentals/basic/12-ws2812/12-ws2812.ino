// Ashwin Paudel
// Chases a single blue pixel through 8 WS2812 NeoPixels using FastLED.
// Board: Arduino Uno R4 | Component: WS2812 LED Strip
// Library: FastLED by Daniel Garcia

#include <FastLED.h>

#define STRIP_LEN  8
#define DATA_PIN   6

CRGB strip[STRIP_LEN];

void setup() {
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(strip, STRIP_LEN);
}

void loop() {
  for (int i = 0; i < STRIP_LEN; i++) {
    strip[i] = CRGB::Blue;
    FastLED.show();
    strip[i] = CRGB::Black;
    delay(30);
  }
}
