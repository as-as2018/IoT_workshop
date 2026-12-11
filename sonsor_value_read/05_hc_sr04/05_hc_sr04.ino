/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  HC-SR04 ULTRASONIC DISTANCE SENSOR
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  A 10 µs TRIG pulse starts a burst of ultrasound. ECHO pulse width measures
  the round-trip time. Distance in cm is time in µs × 0.0343 ÷ 2. Inches =
  cm ÷ 2.54.

  HARDWARE CONNECTION

  VCC → regulated 5 V, GND → common GND, TRIG → D2 (GPIO4), ECHO → D1
  (GPIO5) via divider. Connect 10 kΩ from ECHO to D1 and 15 kΩ from D1 to
  GND for roughly 3.0 V at D1.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Distance (cm) (Double)
  V3 = Distance (in) (Double)

  BlynkTimer samples every 1000 ms. Serial Monitor shows each valid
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

const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
BlynkTimer timer;
bool cloudEnabled = false;

// Sensor configuration and state
constexpr uint8_t TRIG_PIN = D2;
constexpr uint8_t ECHO_PIN = D1;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Send a clean 10-microsecond HIGH pulse to start a measurement.
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure round-trip pulse time. A 30 ms timeout returns zero.
  const unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0)
  {
    Serial.println("No echo received.");
    return;
  }

  // Divide by two to convert round-trip travel into one-way distance.
  const float distanceCm = duration * 0.0343f / 2.0f;
  const float distanceInches = distanceCm / 2.54f;

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Distance (cm): ");
  Serial.println(distanceCm, 2);
  Serial.print("Distance (in): ");
  Serial.println(distanceInches, 2);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, distanceCm);
    Blynk.virtualWrite(V3, distanceInches);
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
  Serial.println("HC-SR04 Ultrasonic Distance Sensor");

  // STEP 2: Set up the sensor interface.
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);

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
