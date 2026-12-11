/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  FC-51 INFRARED OBSTACLE SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  An IR LED illuminates objects and the receiver detects reflected light.
  The module comparator switches when the reflected signal crosses the
  potentiometer threshold.

  HARDWARE CONNECTION

  VCC → 3V3 for a module rated for 3.3 V operation, GND → GND, OUT → D2
  (GPIO4). If your module needs 5 V and outputs 5 V, level-shift OUT.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Obstacle (1 = detected) (Int)

  BlynkTimer samples every 500 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See README.md for the test and calibration procedure.
  ============================================================
*/

// ============================================================
// BLYNK TEMPLATE AND WIFI CONFIGURATION
// ============================================================
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "FC-51 Infrared Obstacle Sensor"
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
constexpr uint8_t SENSOR_PIN = D2;
constexpr uint8_t ACTIVE_LEVEL = LOW;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Convert the comparator output to a consistent dashboard flag.
  const int obstacle = digitalRead(SENSOR_PIN) == ACTIVE_LEVEL;

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Obstacle (1 = detected): ");
  Serial.println(obstacle);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, obstacle);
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
  Serial.println("FC-51 Infrared Obstacle Sensor");

  // STEP 2: Set up the sensor interface.
  pinMode(SENSOR_PIN, INPUT);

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
  timer.setInterval(500L, getSendData);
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
