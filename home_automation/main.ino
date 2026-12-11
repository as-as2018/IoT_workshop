#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

#define WIFI_SSID         "Uno robotics"
#define WIFI_PASS         "123456789"
#define APP_KEY           "097f6f51-0d0c-405c-b3e9-77e04debfb28"
#define APP_SECRET        "1a009bcf-f1f5-46ed-a52f-019b76b9b3ec-f9e05ceb-303d-4304-8e88-bb90fb2c1ce9"

#define BULB_1_ID         "6b183b8f7d04ce9fd6834404"
#define BULB_2_ID         "6b183c237d04ce9fd68344fb"

#define BULB_1_PIN        D1   // GPIO5  -> bulb 1 relay
#define BULB_2_PIN        D2   // GPIO4  -> bulb 2 relay

// Most 2-channel relay boards are ACTIVE LOW (relay ON when pin LOW).
// If your relay is active HIGH, swap these two values.
#define RELAY_ON          LOW
#define RELAY_OFF         HIGH

#define BAUD_RATE         115200

bool onPowerState(const String &deviceId, bool &state) {
  if (deviceId == BULB_1_ID) {
    digitalWrite(BULB_1_PIN, state ? RELAY_ON : RELAY_OFF);
    Serial.printf("[bulb 1] turned %s\r\n", state ? "on" : "off");
  } else if (deviceId == BULB_2_ID) {
    digitalWrite(BULB_2_PIN, state ? RELAY_ON : RELAY_OFF);
    Serial.printf("[bulb 2] turned %s\r\n", state ? "on" : "off");
  }
  return true;
}

void setupWiFi() {
  Serial.printf("\r\n[WiFi]: Connecting to %s", WIFI_SSID);
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.printf(".");
    delay(250);
  }
  IPAddress localIP = WiFi.localIP();
  Serial.printf("connected!\r\n[WiFi]: IP-Address is %d.%d.%d.%d\r\n", localIP[0], localIP[1], localIP[2], localIP[3]);
}

void setupSinricPro() {
  SinricProSwitch &bulb1 = SinricPro[BULB_1_ID];
  bulb1.onPowerState(onPowerState);

  SinricProSwitch &bulb2 = SinricPro[BULB_2_ID];
  bulb2.onPowerState(onPowerState);

  SinricPro.onConnected([]() { Serial.printf("[SinricPro]: Connected\r\n"); });
  SinricPro.onDisconnected([]() { Serial.printf("[SinricPro]: Disconnected\r\n"); });

  SinricPro.restoreDeviceStates(true);
  SinricPro.begin(APP_KEY, APP_SECRET);
}

void setup() {
  pinMode(BULB_1_PIN, OUTPUT);
  pinMode(BULB_2_PIN, OUTPUT);
  digitalWrite(BULB_1_PIN, RELAY_OFF);
  digitalWrite(BULB_2_PIN, RELAY_OFF);

  Serial.begin(BAUD_RATE);
  Serial.printf("\r\n\r\n");
  setupWiFi();
  setupSinricPro();
}

void loop() {
  SinricPro.handle();
}
