/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  TTP223 CAPACITIVE TOUCH SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  A finger changes capacitance at the touch pad. The module detects the
  change and switches its output. The sketch assumes default active-HIGH
  momentary mode.

  HARDWARE CONNECTION

  VCC → 3V3, GND → GND, OUT/I/O → D2 (GPIO4).

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Touch (1 = active) (Int)

  BlynkTimer samples every 250 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See README.md for the test and calibration procedure.
  ============================================================
*/

// ============================================================
// BLYNK TEMPLATE AND WIFI CONFIGURATION
// ============================================================
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "TTP223 Capacitive Touch Sensor"
#define BLYNK_AUTH_TOKEN "YOUR_DEVICE_AUTH_TOKEN"
#define BLYNK_PRINT Serial

// ============================================================
// REQUIRED LIBRARIES
// ============================================================
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <string.h>

const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
BlynkTimer timer;
bool cloudEnabled = false;

// Sensor configuration and state
constexpr uint8_t TOUCH_PIN = D2;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Read the current output state and encode it as 0 or 1.
  const int touch = digitalRead(TOUCH_PIN) == HIGH;

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Touch (1 = active): ");
  Serial.println(touch);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, touch);
  }
}

// Try cloud connection periodically without waiting for WiFi in setup().
void connectBlynk()
{
  if (WiFi.status() == WL_CONNECTED && !Blynk.connected())
  {
    Blynk.connect(100);
  }
}

// ============================================================
// FUNCTION: setup()
// PURPOSE: Initialize Serial, the sensor, WiFi and the timers
// ============================================================
void setup()
{
  // STEP 1: Start Serial Monitor at 115200 baud.
  Serial.begin(115200);
  Serial.println();
  Serial.println("TTP223 Capacitive Touch Sensor");

  // STEP 2: Set up the sensor interface.
  pinMode(TOUCH_PIN, INPUT);

  // STEP 3: Start WiFi and schedule optional Blynk reconnects.
  cloudEnabled = strcmp(BLYNK_TEMPLATE_ID, "YOUR_TEMPLATE_ID") != 0 &&
                 strcmp(BLYNK_AUTH_TOKEN, "YOUR_DEVICE_AUTH_TOKEN") != 0 &&
                 strcmp(WIFI_SSID, "YOUR_WIFI_SSID") != 0;
  if (cloudEnabled)
  {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Blynk.config(BLYNK_AUTH_TOKEN, "blynk.cloud", 80);
    timer.setInterval(5000L, connectBlynk);
  }

  // STEP 4: Schedule the sensor callback, including in Serial-only mode.
  timer.setInterval(250L, getSendData);
}

// ============================================================
// FUNCTION: loop()
// PURPOSE: Service the cloud session and run scheduled callbacks
// ============================================================
void loop()
{
  if (cloudEnabled && Blynk.connected())
  {
    Blynk.run();
  }
  timer.run();
}
