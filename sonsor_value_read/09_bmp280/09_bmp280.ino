/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  BMP280 BAROMETRIC PRESSURE SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  A MEMS element senses air pressure. The library uses factory calibration
  coefficients and the temperature reading to compensate pressure. Divide
  pascals by 100 to obtain hPa.

  HARDWARE CONNECTION

  3.3 V-compatible I2C breakout VCC/VIN → 3V3, GND → GND, SDA → D2 (GPIO4),
  SCL → D1 (GPIO5). On a breakout exposing CSB, hold CSB HIGH for I2C. Pull
  SDA/SCL up to 3V3 if the breakout lacks pull-ups.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Pressure (hPa) (Double)
  V3 = Temperature (°C) (Double)

  BlynkTimer samples every 2000 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See README.md for the test and calibration procedure.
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
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <math.h>

const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
BlynkTimer timer;
bool cloudEnabled = false;

// Sensor configuration and state
Adafruit_BMP280 bmp;
bool sensorReady = false;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Skip measurements when I2C initialization did not succeed.
  if (!sensorReady)
  {
    return;
  }

  // Read the compensated sensor values and convert Pa to hPa.
  const float temperature = bmp.readTemperature();
  const float pressure = bmp.readPressure() / 100.0f;
  if (!isfinite(temperature) || !isfinite(pressure) || pressure <= 0.0f)
  {
    Serial.println("Invalid BMP280 sample.");
    return;
  }

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Pressure (hPa): ");
  Serial.println(pressure, 2);
  Serial.print("Temperature (C): ");
  Serial.println(temperature, 2);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, pressure);
    Blynk.virtualWrite(V3, temperature);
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
  Serial.println("BMP280 Barometric Pressure Sensor");

  // STEP 2: Set up the sensor interface.
  Wire.begin(D2, D1);  // SDA, SCL
  sensorReady = bmp.begin(0x76) || bmp.begin(0x77);
  if (!sensorReady)
  {
    Serial.println("BMP280 not found at 0x76 or 0x77.");
  }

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
  timer.setInterval(2000L, getSendData);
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
