/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  MQ-3 ALCOHOL SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  A heated metal-oxide element changes resistance when exposed to alcohol
  vapor. The module circuit converts the resistance change into an analog
  voltage.

  HARDWARE CONNECTION

  Module VCC → regulated 5 V, GND → common GND, AO → A0 through a voltage
  divider designed for a 5 V input. Leave DO disconnected.
  Verify the A0 header voltage limit before wiring the signal.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Alcohol sensor ADC (Int)

  BlynkTimer samples every 1000 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See README.md for the test and calibration procedure.
  ============================================================
*/

// ============================================================
// BLYNK TEMPLATE AND WIFI CONFIGURATION
// ============================================================
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "MQ-3 Alcohol Sensor"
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

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Read a relative response after the heater baseline has stabilized.
  const int adc = analogRead(A0);

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Alcohol sensor ADC: ");
  Serial.println(adc);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, adc);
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
  Serial.println("MQ-3 Alcohol Sensor");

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
