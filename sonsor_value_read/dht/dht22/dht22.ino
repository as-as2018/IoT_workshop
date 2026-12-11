/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  DHT22 TEMPERATURE AND HUMIDITY SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  The DHT22 internally measures temperature and relative humidity and
  returns both over its timed single-data-wire interface.

  HARDWARE CONNECTION

  VCC → 3V3, GND → GND, DATA → D2 (GPIO4). On a bare four-pin DHT22, fit a
  4.7–10 kΩ pull-up from DATA to 3V3 and leave NC open. Check your breakout
  labels.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Temperature (°C) (Double)
  V3 = Humidity (%RH) (Double)

  BlynkTimer samples every 2500 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See ../README.md for wiring, setup and the sensor comparison.
  ============================================================
*/

// ============================================================
// BLYNK TEMPLATE AND WIFI CONFIGURATION
// ============================================================
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Sensor Workshop"
#define BLYNK_AUTH_TOKEN "YOUR_DEVICE_AUTH_TOKEN"
#define BLYNK_PRINT Serial

// ============================================================
// REQUIRED LIBRARIES
// ============================================================
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <string.h>
#include <DHT.h>
#include <math.h>

const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
BlynkTimer timer;
bool cloudEnabled = false;

// D2 is GPIO4. The sensor type selects the correct timing and data format.
DHT dht(D2, DHT22);

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Request both values. The DHT library reuses the same sample.
  const float temperature = dht.readTemperature();
  const float humidity = dht.readHumidity();

  // A timing or checksum failure produces NaN. Skip that sample.
  if (isnan(temperature) || isnan(humidity))
  {
    Serial.println("DHT22 read failed. Check data wiring and pull-up.");
    return;
  }

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Temperature (C): ");
  Serial.println(temperature, 2);
  Serial.print("Humidity (%RH): ");
  Serial.println(humidity, 2);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, temperature);
    Blynk.virtualWrite(V3, humidity);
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
  Serial.println("DHT22 Temperature and Humidity Sensor");

  // STEP 2: Set up the sensor interface.
  dht.begin();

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
  timer.setInterval(2500L, getSendData);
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
