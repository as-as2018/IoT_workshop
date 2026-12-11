/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  MAGNETIC REED DOOR SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  With the magnet near a commonly used normally open contact, the switch
  closes to GND. The ESP8266 internal pull-up produces HIGH when the magnet
  moves away.

  HARDWARE CONNECTION

  Passive two-wire reed switch → D2 (GPIO4) and GND. For units with
  COM/NO/NC, use COM and the contact that closes with the magnet near.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Door (1 = open) (Int)

  BlynkTimer samples every 500 ms. Serial Monitor shows each valid
  sample. Blynk receives the available values while connected.
  See README.md for the test and calibration procedure.
  ============================================================
*/

// ============================================================
// BLYNK TEMPLATE AND WIFI CONFIGURATION
// ============================================================
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Magnetic Reed Door Sensor"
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
constexpr uint8_t REED_PIN = D2;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // The input is pulled HIGH when the contact opens.
  const int doorOpen = digitalRead(REED_PIN) == HIGH;

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Door (1 = open): ");
  Serial.println(doorOpen);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, doorOpen);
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
  Serial.println("Magnetic Reed Door Sensor");

  // STEP 2: Set up the sensor interface.
  pinMode(REED_PIN, INPUT_PULLUP);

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
