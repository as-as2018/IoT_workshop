/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  HC-SR501 PIR MOTION SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  The pyroelectric sensor responds to changes in infrared radiation. Its
  module holds OUT HIGH when it detects movement, with hold time controlled
  by the onboard adjuster.

  HARDWARE CONNECTION

  VCC → regulated 5 V, GND → common GND, OUT → D2 (GPIO4). Typical HC-SR501
  OUT is about 3.3 V. Verify the output level of your module.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Motion (1 = detected) (Int)

  BlynkTimer samples every 1000 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See README.md for the test and calibration procedure.
  ============================================================
*/

// ============================================================
// BLYNK TEMPLATE AND WIFI CONFIGURATION
// ============================================================
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "HC-SR501 PIR Motion Sensor"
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
unsigned long poweredAt;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Ignore startup transitions while the PIR settles.
  if (millis() - poweredAt < 60000UL)
  {
    return;
  }

  // A HIGH output means the module is holding a motion detection.
  const int motion = digitalRead(SENSOR_PIN) == HIGH;

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Motion (1 = detected): ");
  Serial.println(motion);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, motion);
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
  Serial.println("HC-SR501 PIR Motion Sensor");

  // STEP 2: Set up the sensor interface.
  pinMode(SENSOR_PIN, INPUT);
  poweredAt = millis();
  Serial.println("PIR settling for 60 seconds.");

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
  timer.setInterval(1000L, getSendData);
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
