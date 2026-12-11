# Rain Sensor

Conductive traces on the rain plate form a variable resistance. Water bridging the traces changes the module AO voltage.

## Hardware wiring

Rain module VCC → 3V3, GND → GND, AO → A0 through scaling if needed. Connect the plate to the module probe terminals.

Check the board's A0 limit and use the divider guidance in the [workshop README](../README.md#wiring-and-analog-input).

## Upload and run

Open [01_rain.ino](01_rain.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Rain plate ADC | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Record the dry baseline, then place a few drops on the plate and compare. Dry the plate after the test. Reading direction depends on the module circuit. Mount the controller board away from water.
