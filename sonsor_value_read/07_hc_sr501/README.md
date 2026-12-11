# HC-SR501 PIR Motion Sensor

The pyroelectric sensor responds to changes in infrared radiation. Its module holds OUT HIGH when it detects movement, with hold time controlled by the onboard adjuster.

## Hardware wiring

VCC → regulated 5 V, GND → common GND, OUT → D2 (GPIO4). Typical HC-SR501 OUT is about 3.3 V. Verify the output level of your module.

## Upload and run

Open [07_hc_sr501.ino](07_hc_sr501.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk**. Open Serial Monitor at **115200 baud**. The sample interval is **1000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Motion (1 = detected) | Integer |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Wait 60 seconds after reset, then walk across the sensor's field of view. Adjust the delay and sensitivity pots as needed. A stationary person may produce little change in infrared.
