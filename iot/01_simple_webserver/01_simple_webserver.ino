// Ashwin Paudel
// Minimal WiFi web server: visit /H to turn the built-in LED on,
// visit /L to turn it off. IP address is printed to Serial on boot.
// Board: Arduino Uno R4 WiFi

#include "WiFiS3.h"
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;

int wifiStatus = WL_IDLE_STATUS;
WiFiServer server(80);

void printNetworkInfo() {
  Serial.print("SSID: ");      Serial.println(WiFi.SSID());
  Serial.print("IP:   ");      Serial.println(WiFi.localIP());
  Serial.print("Signal: ");    Serial.print(WiFi.RSSI()); Serial.println(" dBm");
  Serial.print("Open http://"); Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("WiFi module missing!");
    while (true);
  }
  if (WiFi.firmwareVersion() < WIFI_FIRMWARE_LATEST_VERSION)
    Serial.println("Firmware update available.");

  while (wifiStatus != WL_CONNECTED) {
    Serial.print("Connecting to "); Serial.println(ssid);
    wifiStatus = WiFi.begin(ssid, pass);
    delay(10000);
  }

  server.begin();
  printNetworkInfo();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  Serial.println("Client connected.");
  String line = "";

  while (client.connected()) {
    if (!client.available()) continue;

    char c = client.read();
    Serial.write(c);

    if (c == '\n') {
      if (line.length() == 0) {
        client.println("HTTP/1.1 200 OK");
        client.println("Content-type:text/html");
        client.println();
        client.print("<p style=\"font-size:7vw;\">Click <a href=\"/H\">here</a> to turn LED ON</p>");
        client.print("<p style=\"font-size:7vw;\">Click <a href=\"/L\">here</a> to turn LED OFF</p>");
        client.println();
        break;
      }
      line = "";
    } else if (c != '\r') {
      line += c;
    }

    if (line.endsWith("GET /H")) digitalWrite(LED_BUILTIN, HIGH);
    if (line.endsWith("GET /L")) digitalWrite(LED_BUILTIN, LOW);
  }

  client.stop();
  Serial.println("Client disconnected.");
}
