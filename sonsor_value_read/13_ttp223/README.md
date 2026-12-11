# TTP223 Capacitive Touch Sensor

A finger changes capacitance at the touch pad. The module detects the change and switches its output. The sketch assumes default active-HIGH momentary mode.

## Hardware wiring

VCC → 3V3, GND → GND, OUT/I/O → D2 (GPIO4).

## Upload and run

Open [13_ttp223.ino](13_ttp223.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **250 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Touch (1 = active) | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Power up without touching the pad. Hold a finger against it for one second, then release. If it stays latched, check the module's toggle/momentary solder pad configuration.
