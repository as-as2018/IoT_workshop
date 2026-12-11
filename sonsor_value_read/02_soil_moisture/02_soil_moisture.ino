/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  RESISTIVE SOIL MOISTURE SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  The two probe electrodes measure soil conductivity. Moist soil generally
  conducts better. Fertilizer and soil composition also affect the reading.

  HARDWARE CONNECTION

  Interface module VCC → 3V3, GND → GND, AO → A0 through scaling if needed.
  Connect the probe to the two probe terminals.
  Verify the A0 header voltage limit before wiring the signal.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Soil ADC (Int)
  V3 = Relative moisture (%) (Double)

  BlynkTimer samples every 1000 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See README.md for the test and calibration procedure.
  ============================================================
*/

// ============================================================
// BLYNK TEMPLATE AND WIFI CONFIGURATION
// ============================================================
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Resistive Soil Moisture Sensor"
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
  // Replace these example ADC endpoints with readings from your own soil.
  const float dryADC = 750.0f;
  const float wetADC = 350.0f;
  const int adc = analogRead(A0);

  // Map the dry and wet endpoints to 0% and 100%, even if wet ADC is lower.
  if (dryADC == wetADC)
  {
    Serial.println("Dry and wet calibration counts must differ.");
    return;
  }
  const float moisture = constrain(100.0f * (adc - dryADC) / (wetADC - dryADC), 0.0f, 100.0f);

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Soil ADC: ");
  Serial.println(adc);
  Serial.print("Relative moisture (%): ");
  Serial.println(moisture, 2);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, adc);
    Blynk.virtualWrite(V3, moisture);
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
  Serial.println("Resistive Soil Moisture Sensor");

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
