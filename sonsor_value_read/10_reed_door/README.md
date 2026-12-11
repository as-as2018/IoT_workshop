# Magnetic Reed Door Sensor

With the magnet near a commonly used normally open contact, the switch closes to GND. The ESP8266 internal pull-up produces HIGH when the magnet moves away.

## Hardware wiring

Passive two-wire reed switch → D2 (GPIO4) and GND. For units with COM/NO/NC, use COM and the contact that closes with the magnet near.

## Upload and run

Open [10_reed_door.ino](10_reed_door.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **500 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Door (1 = open) | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Bring the magnet next to the switch and confirm V2 reads 0. Move it away and confirm V2 reads 1. If your contact behaves in reverse, check its terminals or invert the comparison.
