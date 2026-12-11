# DHT11 and DHT22

Dono sensors temperature aur relative humidity ko ek digital data wire se NodeMCU ko bhejte hain. Connected sensor ke liye matching sketch upload karein.

- [DHT11 sketch](dht11/dht11.ino)
- [DHT22 sketch](dht22/dht22.ino)

## DHT11 vs DHT22

| Specification | DHT11 | DHT22 (AM2302) |
| --- | --- | --- |
| Temperature range | 0 to 50 °C | −40 to 80 °C |
| Temperature accuracy | ±2 °C | ±0.5 °C |
| Relative humidity range | 20–80% RH | 0–100% RH |
| Humidity accuracy | ±5% RH | ±2–5% RH |
| Fastest sensor sampling | 1 second | 2 seconds |
| Sketch ka sampling interval | 2.5 seconds | 2.5 seconds |
| Use | Basic indoor readings | Wider range aur better temperature accuracy |

Ranges aur accuracy sensor variant par depend kar sakti hain. Table Adafruit ki specifications par based hai. [Adafruit DHT comparison](https://learn.adafruit.com/dht/overview)

Dono sketches 2.5 seconds ka interval use karte hain. Adafruit library 2 seconds se kam ke gap par previous sample reuse kar sakti hai. [Adafruit DHT library](https://github.com/adafruit/DHT-sensor-library/blob/1.4.7/DHT.cpp)

## NodeMCU wiring

| Sensor | NodeMCU ESP8266 |
| --- | --- |
| VCC / + | 3V3 |
| DATA / OUT / S | D2 (GPIO4) |
| GND / − | GND |

Bare four-pin sensor par DATA aur 3V3 ke beech 4.7–10 kΩ pull-up resistor lagayein aur NC open chhodein. Three-pin module par printed pin labels follow karein. Kai modules par pull-up pehle se hota hai.

## Upload aur test

1. Arduino IDE mein **Blynk**, **DHT sensor library by Adafruit**, aur **Adafruit Unified Sensor** install karein.
2. Matching sketch kholkar **NodeMCU 1.0 (ESP-12E Module)** select karein aur upload karein. [Workshop setup](../README.md#arduino-ide-setup)
3. **115200 baud** par Serial Monitor kholein. Reading fail hone par sensor type, D2 wire, pull-up aur common ground check karein.
4. Blynk dashboard ke liye credentials fill karein. Default placeholders ke saath readings Serial Monitor par milengi. [Blynk setup](../README.md#blynk-iot-setup)

| Blynk virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Temperature (°C) | Double |
| V3 | Relative humidity (%RH) | Double |
