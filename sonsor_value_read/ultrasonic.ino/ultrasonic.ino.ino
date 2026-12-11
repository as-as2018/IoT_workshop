
/*
  ============================================================
       NODEMCU ESP8266 + HC-SR04 + BLYNK IoT
              ULTRASONIC DISTANCE MONITORING
  ============================================================

  PROJECT DESCRIPTION:

  This project measures the distance between an object and
  the HC-SR04 ultrasonic sensor using sound waves.

  The NodeMCU ESP8266 calculates the distance and sends the
  measured values to the Blynk IoT cloud using WiFi.

  BLYNK VIRTUAL PIN CONFIGURATION:

      V2 = Distance in Centimeters (cm)
      V3 = Distance in Inches (inch)

  ============================================================
  HOW DOES THE HC-SR04 ULTRASONIC SENSOR WORK?

  1. The HC-SR04 sensor contains two ultrasonic transducers:

       TRIG = Transmitter
       ECHO = Receiver

  2. The NodeMCU sends a 10-microsecond HIGH pulse to the
     TRIG pin to activate the ultrasonic sensor.

  3. The HC-SR04 generates ultrasonic sound waves at
     approximately 40 KHz frequency.

  4. These sound waves travel through the air until they
     hit an object or surface.

  5. The sound waves reflect from the object and return
     to the ECHO receiver.

  6. The ECHO pin remains HIGH for the time taken by the
     ultrasonic waves to travel to the object and return.

  7. The pulseIn() function measures the HIGH pulse duration
     in microseconds.

  8. The NodeMCU calculates the distance using the speed
     of sound.

  ============================================================
  DISTANCE CALCULATION:

  Speed of Sound = 343 meters/second
                 = 0.0343 centimeters/microsecond

  Distance (cm) = (Duration * 0.0343) / 2

  Distance (inch) = Distance (cm) / 2.54

  WHY DIVIDE BY 2?

  The measured duration represents the total time taken by
  sound waves to travel from the sensor to the object and
  then return to the sensor.

  Therefore, we divide the total distance by 2 to get
  the actual distance between the sensor and the object.

  ============================================================
  HARDWARE CONNECTION:

  HC-SR04              NodeMCU ESP8266
  ------------------------------------
  VCC          --->    VIN (5V)
  GND          --->    GND
  TRIG         --->    D2 (GPIO4)
  ECHO         --->    D1 (GPIO5) through Voltage Divider

  IMPORTANT:

  ESP8266 GPIO pins operate at 3.3V.
  HC-SR04 ECHO output can be 5V.

  Always use a voltage divider between ECHO and NodeMCU
  to reduce the voltage from 5V to approximately 3.3V.

  ============================================================
  BLYNK COMMUNICATION:

  1. NodeMCU connects to the configured WiFi network.
  2. Blynk.begin() establishes a connection with Blynk Cloud.
  3. BlynkTimer calls getSendData() at regular intervals.
  4. The sensor measures the distance.
  5. The calculated distance is sent to Blynk using:

       Blynk.virtualWrite(V2, distanceCm);
       Blynk.virtualWrite(V3, distanceInch);

  6. The Blynk dashboard displays both measurements.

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

// Enable Blynk debug messages on Serial Monitor
#define BLYNK_PRINT Serial


// ============================================================
// REQUIRED LIBRARIES
// ============================================================

// ESP8266 WiFi library for wireless connectivity
#include <ESP8266WiFi.h>

// Blynk library for communication with Blynk Cloud
#include <BlynkSimpleEsp8266.h>

// Math library (included for mathematical operations)
#include <math.h>


// ============================================================
// WIFI AND BLYNK AUTHENTICATION
// ============================================================

// Blynk Authentication Token
char auth[] = BLYNK_AUTH_TOKEN;

// WiFi Network Name (SSID)
char ssid[] = "Uno robotics";

// WiFi Network Password
char pass[] = "123456789";


// ============================================================
// ULTRASONIC SENSOR PIN CONFIGURATION
// ============================================================

// TRIG pin sends the ultrasonic trigger pulse
#define TRIG_PIN D2

// ECHO pin receives the reflected ultrasonic signal
#define ECHO_PIN D1


// ============================================================
// GLOBAL VARIABLES
// ============================================================

// Stores the ECHO pulse duration in microseconds
long duration;

// Stores the calculated distance in centimeters
float distanceCm;

// Stores the calculated distance in inches
float distanceInch;


// ============================================================
// BLYNK TIMER OBJECT
// ============================================================

// BlynkTimer executes functions at scheduled intervals
// without blocking the main Blynk communication loop.

BlynkTimer timer;


// ============================================================
// FUNCTION: getSendData()
// PURPOSE: Measure distance and send data to Blynk
// ============================================================

void getSendData()
{

  // ----------------------------------------------------------
  // STEP 1: RESET TRIGGER PIN
  // ----------------------------------------------------------

  // Keep TRIG LOW before sending a new ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);

  // Wait for 2 microseconds to stabilize the trigger signal
  delayMicroseconds(2);


  // ----------------------------------------------------------
  // STEP 2: GENERATE ULTRASONIC TRIGGER PULSE
  // ----------------------------------------------------------

  // Set TRIG HIGH to activate the HC-SR04 sensor
  digitalWrite(TRIG_PIN, HIGH);

  // Maintain HIGH state for 10 microseconds
  // This triggers the ultrasonic sound wave transmission
  delayMicroseconds(10);

  // Set TRIG LOW to complete the trigger pulse
  digitalWrite(TRIG_PIN, LOW);


  // ----------------------------------------------------------
  // STEP 3: MEASURE ECHO PULSE DURATION
  // ----------------------------------------------------------

  // pulseIn() measures how long the ECHO pin remains HIGH
  // The returned value is in microseconds
  // Timeout is 30,000 microseconds (30 milliseconds)
  // If no echo is received, pulseIn() returns 0

  duration = pulseIn(ECHO_PIN, HIGH, 30000);


  // ----------------------------------------------------------
  // STEP 4: CHECK SENSOR READING
  // ----------------------------------------------------------

  // Check whether a valid echo signal was received
  if (duration == 0)
  {
    Serial.println("No Echo Received / Out of Range");

    // Do not send an invalid measurement to Blynk
    return;
  }


  // ----------------------------------------------------------
  // STEP 5: CALCULATE DISTANCE IN CENTIMETERS
  // ----------------------------------------------------------

  // Speed of sound = 0.0343 cm per microsecond
  // Divide by 2 because sound travels to the object
  // and returns to the ultrasonic sensor

  distanceCm = (duration * 0.0343) / 2;


  // ----------------------------------------------------------
  // STEP 6: CONVERT CENTIMETERS INTO INCHES
  // ----------------------------------------------------------

  // 1 inch = 2.54 centimeters

  distanceInch = distanceCm / 2.54;


  // ----------------------------------------------------------
  // STEP 7: DISPLAY MEASUREMENTS ON SERIAL MONITOR
  // ----------------------------------------------------------

  Serial.print("Distance: ");

  // Display distance in centimeters with 2 decimal places
  Serial.print(distanceCm, 2);

  Serial.print(" cm  |  ");

  // Display distance in inches with 2 decimal places
  Serial.print(distanceInch, 2);

  Serial.println(" inch");


  // ----------------------------------------------------------
  // STEP 8: SEND DISTANCE DATA TO BLYNK CLOUD
  // ----------------------------------------------------------

  // Check whether NodeMCU is connected to Blynk Cloud
  if (Blynk.connected())
  {

    // Send distance in centimeters to Virtual Pin V2
    Blynk.virtualWrite(V2, distanceCm);

    // Send distance in inches to Virtual Pin V3
    Blynk.virtualWrite(V3, distanceInch);

  }

}


// ============================================================
// FUNCTION: setup()
// PURPOSE: Initialize hardware, Serial and Blynk connection
// ============================================================

void setup()
{

  // ----------------------------------------------------------
  // STEP 1: INITIALIZE SERIAL COMMUNICATION
  // ----------------------------------------------------------

  // Set Serial Monitor baud rate to 115200
  // Used for debugging and displaying sensor measurements

  Serial.begin(115200);


  // ----------------------------------------------------------
  // STEP 2: CONFIGURE ULTRASONIC SENSOR PINS
  // ----------------------------------------------------------

  // Configure TRIG pin as OUTPUT
  pinMode(TRIG_PIN, OUTPUT);

  // Configure ECHO pin as INPUT
  pinMode(ECHO_PIN, INPUT);

  // Initialize TRIG pin to LOW
  digitalWrite(TRIG_PIN, LOW);


  // Display startup message on Serial Monitor
  Serial.println();
  Serial.println("Ultrasonic Distance Measurement");
  Serial.println("Initializing NodeMCU...");


  // ----------------------------------------------------------
  // STEP 3: CONNECT TO WIFI AND BLYNK CLOUD
  // ----------------------------------------------------------

  // Connect NodeMCU to WiFi and Blynk Cloud
  // Server: blynk.cloud
  // Port: 80

  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);


  // Display connection confirmation
  Serial.println("Connected to Blynk Cloud");


  // ----------------------------------------------------------
  // STEP 4: CONFIGURE SENSOR READING INTERVAL
  // ----------------------------------------------------------

  // Execute getSendData() every 100 milliseconds
  // This means the sensor attempts to measure distance
  // approximately 10 times per second.

  timer.setInterval(100L, getSendData);

}


// ============================================================
// FUNCTION: loop()
// PURPOSE: Continuously maintain Blynk communication
// ============================================================

void loop()
{

  // Maintain communication with Blynk Cloud
  // Handles incoming and outgoing Blynk messages
  Blynk.run();


  // Execute scheduled timer functions
  timer.run();

}


// ============================================================
//                    END OF PROGRAM
// ============================================================
