
/*
  ============================================================
        NODEMCU ESP8266 + DHT11 + BLYNK IoT
              TEMPERATURE & HUMIDITY MONITORING
  ============================================================

  PROJECT DESCRIPTION:

  This project measures temperature and humidity using
  the DHT11 sensor.

  NodeMCU ESP8266 reads sensor data and sends the values
  to Blynk IoT Cloud through WiFi.

  BLYNK VIRTUAL PIN CONFIGURATION:

      V0 = Temperature in Celsius (°C)
      V1 = Humidity in Percentage (%)

  HARDWARE CONNECTION:

      DHT11               NodeMCU ESP8266
      -----------------------------------
      VCC          --->   3V3
      DATA         --->   D2 (GPIO4)
      GND          --->   GND

  ============================================================
*/


// ============================================================
// BLYNK TEMPLATE CONFIGURATION
// ============================================================

// Unique Blynk Template ID
#define BLYNK_TEMPLATE_ID "TMPL3DFvP_tge"

// Blynk Template Name
#define BLYNK_TEMPLATE_NAME "New Template"

// Blynk Device Authentication Token
#define BLYNK_AUTH_TOKEN "7WhyjYYU0mYagD7Wx0Cj2weHG8hJlhYh"

// Enable Blynk debug messages
#define BLYNK_PRINT Serial


// ============================================================
// REQUIRED LIBRARIES
// ============================================================

// ESP8266 WiFi library
#include <ESP8266WiFi.h>

// Blynk library
#include <BlynkSimpleEsp8266.h>

// DHT sensor library
#include <DHT.h>


// ============================================================
// WIFI AND BLYNK AUTHENTICATION
// ============================================================

// Blynk Authentication Token
char auth[] = BLYNK_AUTH_TOKEN;

// WiFi Network Name
char ssid[] = "Uno robotics";

// WiFi Password
char pass[] = "123456789";


// ============================================================
// DHT11 SENSOR PIN CONFIGURATION
// ============================================================

// DHT11 DATA pin connected to D2
#define DHT_PIN D2

// Define sensor type
#define DHT_TYPE DHT11


// ============================================================
// GLOBAL VARIABLES
// ============================================================

// Create DHT sensor object
DHT dht(DHT_PIN, DHT_TYPE);

// Store temperature in Celsius
float temperature;

// Store humidity percentage
float humidity;


// ============================================================
// BLYNK TIMER OBJECT
// ============================================================

// BlynkTimer executes functions at scheduled intervals
// without blocking Blynk communication.

BlynkTimer timer;


// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Read DHT11 sensor and send data to Blynk
// ============================================================

void getSendData()
{

  // ----------------------------------------------------------
  // STEP 1: READ TEMPERATURE AND HUMIDITY
  // ----------------------------------------------------------

  // Read temperature in Celsius
  temperature = dht.readTemperature();

  // Read humidity in percentage
  humidity = dht.readHumidity();
  int ldrvalue=analogRead(A0);
  Serial.println();
  Serial.print("LDR value:: ");
  Serial.print(ldrvalue);
  Serial.println();

  // ----------------------------------------------------------
  // STEP 2: CHECK SENSOR READING
  // ----------------------------------------------------------

  // Check whether sensor readings are valid
  if (isnan(temperature) || isnan(humidity))
  {

    Serial.println("Failed to read from DHT11 sensor!");

    // Stop execution if sensor reading fails
    return;

  }


  // ----------------------------------------------------------
  // STEP 3: DISPLAY DATA ON SERIAL MONITOR
  // ----------------------------------------------------------

  Serial.println("--------------------------------");

  Serial.print("Temperature: ");

  Serial.print(temperature);

  Serial.println(" °C");


  Serial.print("Humidity: ");

  Serial.print(humidity);

  Serial.println(" %");

  Serial.println("--------------------------------");


  // ----------------------------------------------------------
  // STEP 4: SEND DATA TO BLYNK CLOUD
  // ----------------------------------------------------------

  // Check whether NodeMCU is connected to Blynk
  if (Blynk.connected())
  {

    // Send temperature to Virtual Pin V0
    Blynk.virtualWrite(V0, temperature);

    // Send humidity to Virtual Pin V1
    Blynk.virtualWrite(V1, humidity);

    Serial.println("Data sent to Blynk successfully!");

  }

}


// ============================================================
// FUNCTION: setup()
// PURPOSE: Initialize hardware, Serial and Blynk
// ============================================================

void setup()
{

  // ----------------------------------------------------------
  // STEP 1: INITIALIZE SERIAL COMMUNICATION
  // ----------------------------------------------------------

  Serial.begin(115200);

  Serial.println();

  Serial.println("DHT11 Temperature and Humidity Monitoring");

  Serial.println("Initializing NodeMCU...");


  // ----------------------------------------------------------
  // STEP 2: INITIALIZE DHT11 SENSOR
  // ----------------------------------------------------------

  dht.begin();

  Serial.println("DHT11 Sensor Initialized");


  // ----------------------------------------------------------
  // STEP 3: CONNECT TO WIFI AND BLYNK CLOUD
  // ----------------------------------------------------------

  // Connect NodeMCU to WiFi and Blynk Cloud
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);

  Serial.println("Connected to Blynk Cloud");


  // ----------------------------------------------------------
  // STEP 4: CONFIGURE SENSOR READING INTERVAL
  // ----------------------------------------------------------

  // Execute getSendData() every 2000 milliseconds
  // DHT11 should not be read too frequently.

  timer.setInterval(2000L, getSendData);

}


// ============================================================
// FUNCTION: loop()
// PURPOSE: Maintain Blynk communication and timer
// ============================================================

void loop()
{

  // Maintain communication with Blynk Cloud
  Blynk.run();

  // Execute scheduled functions
  timer.run();

}


// ============================================================
//                    END OF PROGRAM
// ============================================================
