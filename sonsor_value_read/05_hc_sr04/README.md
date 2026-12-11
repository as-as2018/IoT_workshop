# HC-SR04 Ultrasonic Distance Sensor

A 10 µs TRIG pulse starts a burst of ultrasound. ECHO pulse width measures the round-trip time. Distance in cm is time in µs × 0.0343 ÷ 2. Inches = cm ÷ 2.54.

## Hardware wiring

VCC → regulated 5 V, GND → common GND, TRIG → D2 (GPIO4), ECHO → D1 (GPIO5) via divider. Connect 10 kΩ from ECHO to D1 and 15 kΩ from D1 to GND for roughly 3.0 V at D1.

## Upload and run

Open [05_hc_sr04.ino](05_hc_sr04.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Distance (cm) | Double |
| V3 | Distance (in) | Double |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Place a flat target 20–100 cm ahead and compare V2 to a ruler. Aim the target squarely at the sensor. A missing echo leaves the last dashboard value displayed.
