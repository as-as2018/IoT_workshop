# Resistive Soil Moisture Sensor

The two probe electrodes measure soil conductivity. Moist soil generally conducts better. Fertilizer and soil composition also affect the reading.

## Hardware wiring

Interface module VCC → 3V3, GND → GND, AO → A0 through scaling if needed. Connect the probe to the two probe terminals.

Check the board's A0 limit and use the divider guidance in the [workshop README](../README.md#wiring-and-analog-input).

## Upload and run

Open [02_soil_moisture.ino](02_soil_moisture.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Soil ADC | Integer |
| V3 | Relative moisture (%) | Double |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Measure V2 in dry and adequately watered soil and enter both readings in `dryADC` and `wetADC`. V3 is a relative scale for that setup. Remove power between longer experiments to reduce probe corrosion.
