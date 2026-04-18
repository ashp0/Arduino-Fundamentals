// Ashwin Paudel
// Subscribes to the public CheerLights MQTT topic and updates a strip
// of 8 NeoPixels to match the commanded colour in real time.
// Board: Arduino Uno R4 WiFi | Component: WS2812 LED Strip
// Libraries: ArduinoMqttClient, FastLED

#include <WiFiS3.h>
#include <ArduinoMqttClient.h>
#include <FastLED.h>
#include "arduino_secrets.h"

#define NUM_LEDS 8
#define DATA_PIN 6

CRGB leds[NUM_LEDS];

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
int  wifiStatus = WL_IDLE_STATUS;

WiFiClient wifi;
MqttClient mqtt(wifi);

const char BROKER[] = "mqtt.cheerlights.com";
const int  PORT     = 1883;
const char TOPIC[]  = "cheerlights";

// Colour look-up table
struct ColourEntry { const char* name; uint8_t r, g, b; };
ColourEntry PALETTE[] = {
  { "red",       255,   0,   0 },
  { "pink",      255, 192, 203 },
  { "green",       0, 255,   0 },
  { "blue",        0,   0, 255 },
  { "cyan",        0, 255, 255 },
  { "white",     255, 255, 255 },
  { "warmwhite", 255, 223, 223 },
  { "oldlace",   255, 223, 223 },
  { "purple",    128,   0, 128 },
  { "magenta",   255,   0, 255 },
  { "yellow",    255, 255,   0 },
  { "orange",    255, 165,   0 }
};
const int PALETTE_SIZE = sizeof(PALETTE) / sizeof(PALETTE[0]);

void setAllLEDs(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < NUM_LEDS; i++) leds[i] = CRGB(r, g, b);
  FastLED.show();
}

void onMqttMessage(int /*len*/) {
  String color = mqtt.readString();
  color.toLowerCase();
  Serial.print("CheerLights colour: "); Serial.println(color);

  for (int i = 0; i < PALETTE_SIZE; i++) {
    if (color == PALETTE[i].name) {
      setAllLEDs(PALETTE[i].r, PALETTE[i].g, PALETTE[i].b);
      return;
    }
  }
}

void setup() {
  Serial.begin(9600);
  while (!Serial);

  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);

  if (WiFi.status() == WL_NO_MODULE) { Serial.println("No WiFi module!"); while (true); }
  while (wifiStatus != WL_CONNECTED) {
    Serial.print("Connecting to "); Serial.println(ssid);
    wifiStatus = WiFi.begin(ssid, pass);
    delay(10000);
  }
  Serial.print("IP: "); Serial.println(WiFi.localIP());

  if (!mqtt.connect(BROKER, PORT)) {
    Serial.print("MQTT error: "); Serial.println(mqtt.connectError());
    while (1);
  }
  mqtt.onMessage(onMqttMessage);
  mqtt.subscribe(TOPIC);
  Serial.println("Subscribed to cheerlights.");
}

void loop() {
  mqtt.poll();
  delay(5000);
}
