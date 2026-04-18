// Ashwin Paudel
// Fetches current weather from OpenWeatherMap every 60 seconds and
// displays temperature, humidity, pressure, and wind on an OLED.
// Time is synced from NTP so the day/clock are accurate.
// Board: Arduino Uno R4 WiFi | Component: OLED SSD1306
// Libraries: ArduinoJson, Adafruit SSD1306, Adafruit GFX, NTPClient

#include "WiFiS3.h"
#include <ArduinoJson.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "arduino_secrets.h"

#define SCR_W 128
#define SCR_H 64

Adafruit_SSD1306 oled(SCR_W, SCR_H, &Wire, 4);
WiFiUDP   ntpUDP;
NTPClient ntp(ntpUDP, "pool.ntp.org");

char ssid[]   = SECRET_SSID;
char pass[]   = SECRET_PASS;
int  wifiStat = WL_IDLE_STATUS;
WiFiClient client;

const char OWM_HOST[]    = "api.openweathermap.org";
const unsigned long UPD_INTERVAL = 60000UL;
unsigned long lastUpdate = 0;

void connectWiFi() {
  if (WiFi.status() == WL_NO_MODULE) { Serial.println("No WiFi!"); while(true); }
  while (wifiStat != WL_CONNECTED) {
    Serial.print("Connecting to "); Serial.println(ssid);
    wifiStat = WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.print("IP: "); Serial.println(WiFi.localIP());
}

void requestWeather() {
  client.stop();
  String req = "GET /data/2.5/weather?q=" LOCATION "&APPID=" API_KEY " HTTP/1.1";
  if (client.connect(OWM_HOST, 80)) {
    client.println(req);
    client.println("Host: " + String(OWM_HOST));
    client.println("Connection: close");
    client.println();
    lastUpdate = millis();
  } else {
    Serial.println("OWM connection failed.");
  }
}

void showWeather(String weather, float tempC, int hum, float hPa, float wind) {
  String days[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);

  oled.print(days[ntp.getDay()]); oled.print(" ");
  if (ntp.getHours()   < 10) oled.print("0"); oled.print(ntp.getHours());   oled.print(":");
  if (ntp.getMinutes() < 10) oled.print("0"); oled.println(ntp.getMinutes());

  oled.println();
  oled.println(String(LOCATION) + " " + weather);
  oled.print("Temp: ");     oled.print(tempC);  oled.println(" C");
  oled.print("Humidity: "); oled.print(hum);    oled.println("%");
  oled.print("Pressure: "); oled.print(hPa);    oled.println(" bar");
  oled.print("Wind: ");     oled.print(wind);   oled.println(" m/s");
  oled.display();
}

void parseResponse() {
  String payload = "";
  bool inJson = false;

  while (client.available()) {
    char c = client.read();
    if (c == '{') inJson = true;
    if (inJson)   payload += c;
  }
  if (!inJson) return;

  DynamicJsonDocument doc(1024);
  if (deserializeJson(doc, payload)) return;

  String weather = doc["weather"][0]["main"].as<String>();
  float  tempC   = (float)doc["main"]["temp"]     - 273.15f;
  int    hum     = doc["main"]["humidity"];
  float  hPa     = (float)doc["main"]["pressure"] / 1000.0f;
  float  wind    = doc["wind"]["speed"];

  showWeather(weather, tempC, hum, hPa, wind);
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  connectWiFi();
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.clearDisplay(); oled.display();
  ntp.begin();
  ntp.setTimeOffset(3600 * 8); // adjust for your timezone
}

void loop() {
  parseResponse();
  ntp.update();
  if (!lastUpdate || millis() - lastUpdate > UPD_INTERVAL) requestWeather();
}
