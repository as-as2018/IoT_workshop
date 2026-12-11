# FC-51 Infrared Obstacle Sensor

An IR LED illuminates objects and the receiver detects reflected light. The module comparator switches when the reflected signal crosses the potentiometer threshold.

## Hardware wiring

VCC → 3V3 for a module rated for 3.3 V operation, GND → GND, OUT → D2 (GPIO4). If your module needs 5 V and outputs 5 V, level-shift OUT.

## Upload and run

Open [08_fc51.ino](08_fc51.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **500 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Obstacle (1 = detected) | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Move a light-colored object toward the sensor and adjust the threshold pot. Surface color, angle and sunlight can affect detection. Change `ACTIVE_LEVEL` if your module uses opposite polarity.
