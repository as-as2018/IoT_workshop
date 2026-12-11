
/*
  ============================================================
       NODEMCU ESP8266 + BLYNK IoT + SERVO MOTOR
                  SERVO CONTROL SYSTEM
  ============================================================

  BLYNK VIRTUAL PIN CONFIGURATION:

      V4 = Servo Motor Angle (0 - 180 Degrees)

  HARDWARE CONNECTION:

      Servo Motor          NodeMCU ESP8266
      ------------------------------------
      Signal (Orange)  ---> D1 (GPIO5)
      VCC (Red)        ---> External 5V
      GND (Brown)      ---> GND

  IMPORTANT:
      Connect external power supply GND to NodeMCU GND.
*/


// ============================================================
// BLYNK TEMPLATE CONFIGURATION
// ============================================================

#define BLYNK_TEMPLATE_ID "TMPL3DFvP_tge"

#define BLYNK_TEMPLATE_NAME "New Template"

#define BLYNK_AUTH_TOKEN "7WhyjYYU0mYagD7Wx0Cj2weHG8hJlhYh"

#define BLYNK_PRINT Serial


// ============================================================
// REQUIRED LIBRARIES
// ============================================================

#include <ESP8266WiFi.h>

#include <BlynkSimpleEsp8266.h>

#include <Servo.h>


// ============================================================
// WIFI AND BLYNK AUTHENTICATION
// ============================================================

char auth[] = BLYNK_AUTH_TOKEN;

char ssid[] = "Uno robotics";

char pass[] = "123456789";


// ============================================================
// SERVO MOTOR PIN CONFIGURATION
// ============================================================

#define SERVO_PIN D1


// ============================================================
// GLOBAL VARIABLES
// ============================================================

// Create Servo object
Servo myServo;

// Store current servo angle
int servoAngle = 90;


// ============================================================
// BLYNK VIRTUAL PIN V4
// PURPOSE: Receive slider value and control servo
// ============================================================

BLYNK_WRITE(V4)
{

  // Read slider value from Blynk
  servoAngle = param.asInt();

  // Restrict angle between 0 and 180 degrees
  servoAngle = constrain(servoAngle, 0, 180);

  // Move servo motor to selected angle
  myServo.write(servoAngle);

  // Display angle on Serial Monitor
  Serial.print("Servo Angle: ");

  Serial.print(servoAngle);

  Serial.println(" Degrees");

}


// ============================================================
// FUNCTION: setup()
// PURPOSE: Initialize hardware and Blynk connection
// ============================================================

void setup()
{

  // ----------------------------------------------------------
  // STEP 1: INITIALIZE SERIAL COMMUNICATION
  // ----------------------------------------------------------

  Serial.begin(115200);

  Serial.println();

  Serial.println("NodeMCU Servo Motor Control");

  Serial.println("Initializing...");


  // ----------------------------------------------------------
  // STEP 2: INITIALIZE SERVO MOTOR
  // ----------------------------------------------------------

  // Attach servo to NodeMCU D1 pin
  myServo.attach(SERVO_PIN);

  // Set initial servo position to 90 degrees
  myServo.write(servoAngle);

  Serial.println("Servo Motor Initialized");


  // ----------------------------------------------------------
  // STEP 3: CONNECT TO WIFI AND BLYNK CLOUD
  // ----------------------------------------------------------

  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);

  Serial.println("Connected to Blynk Cloud");


  // ----------------------------------------------------------
  // STEP 4: SYNCHRONIZE SLIDER VALUE
  // ----------------------------------------------------------

  // Get the latest V4 value from Blynk
  Blynk.syncVirtual(V4);

}


// ============================================================
// FUNCTION: loop()
// PURPOSE: Maintain Blynk communication
// ============================================================

void loop()
{

  // Maintain communication with Blynk Cloud
  Blynk.run();

}


// ============================================================
//                    END OF PROGRAM
// ============================================================
