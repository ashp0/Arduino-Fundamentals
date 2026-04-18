// Ashwin Paudel
// Connects to an MQTT broker and publishes a message whenever one of
// four buttons (pins 2-5) is pressed.
// Board: Arduino Uno R4 WiFi | Component: 4x Buttons
// Library: ArduinoMqttClient

#include <WiFiS3.h>
#include <ArduinoMqttClient.h>
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
int  wifiStatus = WL_IDLE_STATUS;

WiFiClient  wifi;
MqttClient  mqtt(wifi);

const char BROKER[]  = "broker.hivemq.com";
const int  PORT      = 1883;
const char TOPIC[]   = "SunFounder MQTT Test";

const int  BTN_PINS[4]  = { 2, 3, 4, 5 };
bool       prevState[4] = { false, false, false, false };

void publishButton(int num) {
  String msg = "Button " + String(num) + " was pressed.";
  Serial.println(msg);
  mqtt.beginMessage(TOPIC);
  mqtt.print(msg);
  mqtt.endMessage();
}

void onMessage(int len) {
  String msg = mqtt.readString();
  Serial.print("MQTT ["); Serial.print(mqtt.messageTopic()); Serial.print("]: ");
  Serial.println(msg);
}

void setup() {
  Serial.begin(9600);
  while (!Serial);

  if (WiFi.status() == WL_NO_MODULE) { Serial.println("No WiFi module!"); while (true); }
  while (wifiStatus != WL_CONNECTED) {
    Serial.print("Connecting to "); Serial.println(ssid);
    wifiStatus = WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println("WiFi connected.");

  if (!mqtt.connect(BROKER, PORT)) {
    Serial.print("MQTT error: "); Serial.println(mqtt.connectError());
    while (1);
  }
  Serial.println("MQTT connected.");
  mqtt.onMessage(onMessage);
  mqtt.subscribe(TOPIC);

  for (int i = 0; i < 4; i++) {
    pinMode(BTN_PINS[i], INPUT_PULLUP);
    prevState[i] = digitalRead(BTN_PINS[i]);
  }
}

void loop() {
  mqtt.poll();

  for (int i = 0; i < 4; i++) {
    bool cur = digitalRead(BTN_PINS[i]);
    if (!cur && prevState[i]) publishButton(i + 1);
    prevState[i] = cur;
  }
  delay(50);
}
