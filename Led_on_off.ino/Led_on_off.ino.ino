#define BLYNK_TEMPLATE_ID "TMPL3DFvP_tge"
#define BLYNK_TEMPLATE_NAME "New Template"
#define BLYNK_AUTH_TOKEN "7WhyjYYU0mYagD7Wx0Cj2weHG8hJlhYh"

#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>


char auth[] = "7WhyjYYU0mYagD7Wx0Cj2weHG8hJlhYh";  //Enter your Auth token
char ssid[] = "blynk";                      //Enter your WIFI name
char pass[] = "blynk123";                        //Enter your WIFI password
                                                   //(sensor pin,sensor type)
BlynkTimer timer;

BLYNK_WRITE(V0) 
  {
 int value4 = param.asInt();
  Serial.println(value4);

  if(value4==0)
  {
    digitalWrite(D1,LOW);
  }
  if(value4==1)
  {
    digitalWrite(D1,HIGH);
  }
 
  } 

  BLYNK_WRITE(V1) 
  {
 int value5 = param.asInt();
  Serial.println(value5);

  if(value5==0)
  {
    digitalWrite(D2,LOW);
  }
  if(value5==1)
  {
    digitalWrite(D2,HIGH);
  }
 
  } 








   
  
  
  
void setup() {
 
  pinMode(D0, INPUT);
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
   pinMode(D3, OUTPUT);
  
  
  Serial.begin(115200);
 

 
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
 
 
}

void loop() {
  Blynk.run();
  timer.run();
}