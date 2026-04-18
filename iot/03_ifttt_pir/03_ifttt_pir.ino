// Ashwin Paudel
// Detects motion with a PIR sensor and fires an IFTTT webhook to
// send a security alert.
// Board: Arduino Uno R4 WiFi | Component: PIR Motion Sensor

#include "WiFiS3.h"
#include "arduino_secrets.h"

char ssid[]  = SECRET_SSID;
char pass[]  = SECRET_PASS;
int  wifiStatus = WL_IDLE_STATUS;

WiFiClient client;

const char IFTTT_HOST[]  = "maker.ifttt.com";
const char EVENT_NAME[]  = "SecurityWarning";
String webhookPath = "/trigger/" + String(EVENT_NAME) + "/with/key/" + String(WEBHOOKS_KEY);

const int PIR_PIN = 2;
bool pirTriggered = false;

void printNetInfo() {
  Serial.print("SSID: "); Serial.println(WiFi.SSID());
  Serial.print("IP:   "); Serial.println(WiFi.localIP());
  Serial.print("RSSI: "); Serial.print(WiFi.RSSI()); Serial.println(" dBm");
}

void fireWebhook() {
  client.stop();
  if (!client.connect(IFTTT_HOST, 80)) {
    Serial.println("IFTTT connection failed.");
    return;
  }
  client.println("GET " + webhookPath + " HTTP/1.1");
  client.println("Host: " + String(IFTTT_HOST));
  client.println("User-Agent: ArduinoWiFi/1.1");
  client.println("Connection: close");
  client.println();
  Serial.println("Webhook sent.");
}

void drainResponse() {
  while (client.available()) {
    char c = client.read();
    Serial.print(c);
  }
}

void setup() {
  Serial.begin(9600);
  while (!Serial);

  if (WiFi.status() == WL_NO_MODULE) { Serial.println("No WiFi module!"); while (1); }
  if (WiFi.firmwareVersion() < WIFI_FIRMWARE_LATEST_VERSION) Serial.println("Firmware update available.");

  while (wifiStatus != WL_CONNECTED) {
    Serial.print("Connecting to "); Serial.println(ssid);
    wifiStatus = WiFi.begin(ssid, pass);
  }
  printNetInfo();
  pinMode(PIR_PIN, INPUT);
}

void loop() {
  drainResponse();

  bool motion = digitalRead(PIR_PIN);
  if (motion && !pirTriggered) {
    Serial.println("Motion detected!");
    fireWebhook();
    pirTriggered = true;
  } else if (!motion) {
    pirTriggered = false;
  }
}
