# MPU-6050 Accelerometer and Gyroscope

The accelerometer senses specific force on three axes. A stationary board still shows about 9.8 m/s² in magnitude due to gravity. The gyroscope senses angular velocity on three axes in rad/s.

## Hardware wiring

3.3 V-compatible breakout VCC → 3V3, GND → GND, SDA → D2 (GPIO4), SCL → D1 (GPIO5). Pull SDA/SCL up to 3V3 if the breakout lacks pull-ups. AD0 selects I2C address 0x68 (LOW) or 0x69 (HIGH).

## Upload and run

Open [14_mpu6050.ino](14_mpu6050.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk** and **Adafruit MPU6050, Adafruit BusIO and Adafruit Unified Sensor**. Open Serial Monitor at **115200 baud**. The sample interval is **500 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Accel X (m/s²) | Double |
| V3 | Accel Y (m/s²) | Double |
| V4 | Accel Z (m/s²) | Double |
| V5 | Gyro X (rad/s) | Double |
| V6 | Gyro Y (rad/s) | Double |
| V7 | Gyro Z (rad/s) | Double |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Place the board flat and check that one acceleration axis is near ±9.8 m/s². Rotate the board and watch the gyroscope readings while it moves. The sign depends on the board orientation.
