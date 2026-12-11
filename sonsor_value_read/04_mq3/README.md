# MQ-3 Alcohol Sensor

A heated metal-oxide element changes resistance when exposed to alcohol vapor. The module circuit converts the resistance change into an analog voltage.

## Hardware wiring

Module VCC → regulated 5 V, GND → common GND, AO → A0 through a voltage divider designed for a 5 V input. Leave DO disconnected.

Check the board's A0 limit and use the divider guidance in the [workshop README](../README.md#wiring-and-analog-input).

## Upload and run

Open [04_mq3.ino](04_mq3.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Alcohol sensor ADC | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Condition the sensor and let the baseline stabilize before testing. The [Winsen MQ-3B datasheet](https://www.winsen-sensor.com/d/files/manual/mq-3b.pdf) specifies over 48 hours of preheat under its standard test conditions. Compare clean-air readings with readings near a small alcohol wipe after warm-up. The sketch reports raw counts. Quantitative ppm or blood-alcohol measurements require a different calibrated measurement setup.
