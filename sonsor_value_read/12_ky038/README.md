# KY-038 Sound Sensor

The microphone and amplifier produce a signal that changes with sound. The module comparator switches as the signal crosses the potentiometer threshold.

## Hardware wiring

Module VCC → 3V3 if supported, GND → GND, DO → D2 (GPIO4). Leave AO disconnected.

## Upload and run

Open [12_ky038.ino](12_ky038.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Pulses in sample window | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Clap near the microphone and tune the threshold pot. The output shows comparator edges per sampling window. Sound pressure in dB requires a calibrated measurement setup. Use `RISING` in `attachInterrupt` for an active-HIGH comparator.
