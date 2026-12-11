/*
  ============================================================
  NODEMCU ESP8266 + BLYNK IoT
  STRAIN-GAUGE LOAD CELL WITH HX711
  ============================================================

  PROJECT DESCRIPTION AND SENSOR WORKING

  Load bends the strain gauge and changes the Wheatstone bridge's
  differential voltage. HX711 amplifies and digitizes that voltage. Subtract
  the unloaded count for tare, then divide by calibration counts per gram.

  HARDWARE CONNECTION

  HX711 module supporting 3.3 V operation: VCC → 3V3, GND → GND, DOUT/DT →
  D2 (GPIO4), SCK/CLK → D1 (GPIO5). Connect load cell excitation E+/E− and
  signal A+/A− using its datasheet. Wire colors vary.

  BLYNK VIRTUAL PIN CONFIGURATION

  V2 = Tared HX711 counts (Int)
  V3 = Mass (g) (Double)

  BlynkTimer samples every 200 ms. Serial Monitor shows each valid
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
#include <HX711.h>

const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
BlynkTimer timer;
bool cloudEnabled = false;

// Sensor configuration and state
HX711 scale;

// Set to the signed counts-per-gram factor found during calibration.
// Zero keeps the sketch in raw calibration mode.
constexpr float COUNTS_PER_GRAM = 0.0f;
constexpr uint8_t TARE_SAMPLES = 10;
uint8_t tareSamples = 0;
long tareSum = 0;
long tareOffset = 0;

// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read the sensor, print the values and publish to Blynk
// ============================================================
void getSendData()
{
  // STEP 1: Read the sensor and process the sample.
  // Check readiness before reading so a missing module does not stall the loop.
  if (!scale.is_ready())
  {
    return;
  }
  const long rawCounts = scale.read();

  // Average the first ten ready conversions with an empty platform.
  if (tareSamples < TARE_SAMPLES)
  {
    tareSum += rawCounts;
    ++tareSamples;
    if (tareSamples == TARE_SAMPLES)
    {
      tareOffset = tareSum / TARE_SAMPLES;
      Serial.println("Tare complete. You can now add a known weight.");
    }
    return;
  }

  // The signed tared count is available before calibration.
  const long netCounts = rawCounts - tareOffset;

  // STEP 2: Display the usable values on Serial Monitor.
  Serial.print("Tared HX711 counts: ");
  Serial.println(netCounts);
  // Convert the tared ADC count to grams only after calibration.
  if (COUNTS_PER_GRAM != 0.0f)
  {
    Serial.print("Mass (g): ");
    Serial.println(netCounts / COUNTS_PER_GRAM, 2);
  }

  // STEP 3: Publish each measurement to its Blynk datastream.
  if (Blynk.connected())
  {
    Blynk.virtualWrite(V2, netCounts);
    if (COUNTS_PER_GRAM != 0.0f)
    {
      Blynk.virtualWrite(V3, netCounts / COUNTS_PER_GRAM);
    }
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
  Serial.println("Strain-Gauge Load Cell with HX711");

  // STEP 2: Set up the sensor interface.
  scale.begin(D2, D1);  // DOUT, SCK
  Serial.println("Leave the scale empty for startup tare.");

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
  timer.setInterval(200L, getSendData);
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
