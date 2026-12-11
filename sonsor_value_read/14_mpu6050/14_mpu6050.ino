/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  MPU-6050 ACCELEROMETER AND GYROSCOPE
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  The accelerometer senses specific force on three axes. A stationary board
  still shows about 9.8 m/s² in magnitude due to gravity. The gyroscope
  senses angular velocity on three axes in rad/s.

  HARDWARE CONNECTION

  3.3 V-compatible breakout VCC → 3V3, GND → GND, SDA → D2 (GPIO4), SCL → D1
  (GPIO5). Pull SDA/SCL up to 3V3 if the breakout lacks pull-ups. AD0
  selects I2C address 0x68 (LOW) or 0x69 (HIGH).

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Accel X (m/s²) (Double)
  V3 = Accel Y (m/s²) (Double)
  V4 = Accel Z (m/s²) (Double)
  V5 = Gyro X (rad/s) (Double)
  V6 = Gyro Y (rad/s) (Double)
  V7 = Gyro Z (rad/s) (Double)

  BlynkTimer samples every 500 ms. Serial Monitor shows each valid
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
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
BlynkTimer timer;
bool cloudEnabled = false;

// Sensor configuration and state
Adafruit_MPU6050 mpu;
bool sensorReady = false;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Skip measurements when the sensor failed to initialize.
  if (!sensorReady)
  {
    return;
  }

  // Adafruit Unified Sensor uses m/s² for acceleration and rad/s for rotation.
  sensors_event_t accel, gyro, temperature;
  if (!mpu.getEvent(&accel, &gyro, &temperature))
  {
    Serial.println("MPU-6050 sample failed.");
    return;
  }

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Accel X (m/s^2): ");
  Serial.println(accel.acceleration.x, 2);
  Serial.print("Accel Y (m/s^2): ");
  Serial.println(accel.acceleration.y, 2);
  Serial.print("Accel Z (m/s^2): ");
  Serial.println(accel.acceleration.z, 2);
  Serial.print("Gyro X (rad/s): ");
  Serial.println(gyro.gyro.x, 2);
  Serial.print("Gyro Y (rad/s): ");
  Serial.println(gyro.gyro.y, 2);
  Serial.print("Gyro Z (rad/s): ");
  Serial.println(gyro.gyro.z, 2);

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, accel.acceleration.x);
    Blynk.virtualWrite(V3, accel.acceleration.y);
    Blynk.virtualWrite(V4, accel.acceleration.z);
    Blynk.virtualWrite(V5, gyro.gyro.x);
    Blynk.virtualWrite(V6, gyro.gyro.y);
    Blynk.virtualWrite(V7, gyro.gyro.z);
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
  Serial.println("MPU-6050 Accelerometer and Gyroscope");

  // STEP 2: Set up the sensor interface.
  Wire.begin(D2, D1);  // SDA, SCL
  sensorReady = mpu.begin(0x68) || mpu.begin(0x69);
  if (!sensorReady)
  {
    Serial.println("MPU-6050 not found at 0x68 or 0x69.");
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
