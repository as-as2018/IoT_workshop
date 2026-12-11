# SW-420 Vibration Sensor

Vibration briefly changes the switch contact state. The module comparator turns this into digital transitions.

## Hardware wiring

Module VCC → 3V3 if supported, GND → GND, DO → D2 (GPIO4).

## Upload and run

Open [11_sw420.ino](11_sw420.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Pulses in sample window | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Tap the surface on which the module is mounted. Adjust the module potentiometer until taps produce a response. One vibration may cause multiple edges. Use `RISING` in `attachInterrupt` for an active-HIGH comparator.
