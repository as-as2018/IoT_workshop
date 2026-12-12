#define BLYNK_TEMPLATE_ID "TMPL3R8DeFWV7"
#define BLYNK_TEMPLATE_NAME "rover"
#define BLYNK_AUTH_TOKEN "BSGD3lYLHW5tuQ1K5aO0TksdWNI9ikPT"

#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>


//Initialize the LCD display



char auth[] = "BSGD3lYLHW5tuQ1K5aO0TksdWNI9ikPT";  //Enter your Auth token
char ssid[] = "Uno robotics";                      //Enter your WIFI name
char pass[] = "123456789";                        //Enter your WIFI password
                                                   //(sensor pin,sensor type)
BlynkTimer timer;


  BLYNK_WRITE(V0) 
  {
 int value = param.asInt();

  Serial.println("Forward");
  Serial.println();
  Serial.print(value);
  Serial.println();

  if(value==1)
  {
    digitalWrite(D0,HIGH);
    digitalWrite(D1,LOW);
    digitalWrite(D2,HIGH);
    digitalWrite(D3,LOW);
  }
  if(value==0)
  {
   digitalWrite(D0,LOW);
    digitalWrite(D1,LOW);
    digitalWrite(D2,LOW);
    digitalWrite(D3,LOW);
  }
}
BLYNK_WRITE(V1) 
  {
 int value1 = param.asInt();
  Serial.println(value1);
  if(value1==1)
  {
    digitalWrite(D0,LOW);
    digitalWrite(D1,HIGH);
    digitalWrite(D2,LOW);
    digitalWrite(D3,HIGH);
  }
  if(value1==0)
  {
   digitalWrite(D0,LOW);
    digitalWrite(D1,LOW);
    digitalWrite(D2,LOW);
    digitalWrite(D3,LOW); 
  }
}
BLYNK_WRITE(V2) 
  {
 int value2 = param.asInt();
  Serial.println(value2);
  if(value2==1)
  {
    digitalWrite(D0,LOW);
    digitalWrite(D1,HIGH);
    digitalWrite(D2,HIGH);
    digitalWrite(D3,LOW);
  }
  if(value2==0)
  {
   digitalWrite(D0,LOW);
    digitalWrite(D1,LOW);
    digitalWrite(D2,LOW);
    digitalWrite(D3,LOW); 
  }
}
BLYNK_WRITE(V3) 
  {
 int value3 = param.asInt();
  Serial.println(value3);
  if(value3==1)
  {
    digitalWrite(D0,HIGH);
    digitalWrite(D1,LOW);
    digitalWrite(D2,LOW);
    digitalWrite(D3,HIGH);
  }
  if(value3==0)
  {
   digitalWrite(D0,LOW);
    digitalWrite(D1,LOW);
    digitalWrite(D2,LOW);
    digitalWrite(D3,LOW); 
  }
}
BLYNK_WRITE(V4) 
{
  int value4 = param.asInt();
  Serial.println(value4);
  if (value4 == 1) {
    digitalWrite(D4, HIGH);
  }
  if (value4 == 0) {
    digitalWrite(D4, LOW);
  }
}


  
void setup() {
 
  pinMode(D0, OUTPUT);
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);
  pinMode(D4, OUTPUT);
  
  Serial.begin(115200);
  
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
 
}

void loop()
 {
  Blynk.run();
  timer.run();
}