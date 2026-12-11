# BMP280 Barometric Pressure Sensor

A MEMS element senses air pressure. The library uses factory calibration coefficients and the temperature reading to compensate pressure. Divide pascals by 100 to obtain hPa.

## Hardware wiring

3.3 V-compatible I2C breakout VCC/VIN → 3V3, GND → GND, SDA → D2 (GPIO4), SCL → D1 (GPIO5). On a breakout exposing CSB, hold CSB HIGH for I2C. Pull SDA/SCL up to 3V3 if the breakout lacks pull-ups.

## Upload and run

Open [09_bmp280.ino](09_bmp280.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk** and **Adafruit BMP280 Library, Adafruit BusIO and Adafruit Unified Sensor**. Open Serial Monitor at **115200 baud**. The sample interval is **2000 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Pressure (hPa) | Double |
| V3 | Temperature (°C) | Double |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Check the local pressure and temperature on Serial. The pressure is measured at your location and elevation. Weather reports often show sea-level-adjusted pressure. Check both supported addresses and the CSB pin if initialization fails.
