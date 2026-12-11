# LDR Light Sensor

An LDR's resistance falls in brighter light. With the LDR above a fixed resistor in a voltage divider, the junction voltage rises as light increases.

## Hardware wiring

Connect 3V3 → LDR → divider junction → 10 kΩ → GND. Feed the junction into A0 only through suitable scaling if it can exceed your board's A0 limit.

Check the board's A0 limit and use the divider guidance in the [workshop README](../README.md#wiring-and-analog-input).

## Upload and run

Open [06_ldr.ino](06_ldr.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Brightness ADC | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Cover the LDR and then shine a light at it. The count should increase with light for the wiring above. ADC counts are relative brightness. Lux requires separate calibration.
