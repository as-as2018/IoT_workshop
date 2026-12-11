# NodeMCU ESP8266 Sensor Workshop

Each sensor folder contains independent Arduino sketches with wiring, Blynk datastreams, and test instructions. Upload one sketch at a time to a NodeMCU 1.0 (ESP-12E Module).

## Arduino IDE setup

1. In Arduino IDE Preferences, add the [ESP8266 board package index](https://arduino.esp8266.com/stable/package_esp8266com_index.json) to Additional Boards Manager URLs.
2. Install **esp8266 by ESP8266 Community** in Boards Manager. Select **NodeMCU 1.0 (ESP-12E Module)** and your USB port.
3. Install **Blynk** in Library Manager even for Serial-only use. Install any additional libraries in the sensor's README.
4. Open the matching `.ino` file, upload, and open Serial Monitor at **115200 baud**.

### Windows compile fallback

All 15 sketches compiled and linked for **NodeMCU 1.0 (ESP-12E Module)** with **ESP8266 core 3.1.2** and **Blynk 1.4.0**. Verification used Arduino CLI for the four sketches with extra sensor libraries and the same Arduino compiler and linker commands with reused WiFi and Blynk build objects for the other eleven.

If the ESP8266 compiler reports a DLL relocation or `cc1plus.exe: out of memory` error, run Arduino CLI from a normal Windows PowerShell session with one build job and reduced compiler memory settings. This example compiles the Rain Sensor for NodeMCU 1.0 with ESP8266 core 3.1.2. Run it from the workshop root and substitute another sketch folder as needed.

```powershell
$cli = 'C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe'
$config = Join-Path $env:USERPROFILE '.arduinoIDE\arduino-cli.yaml'
$flags = '-g0 -fno-ipa-pta --param=ggc-min-expand=5 --param=ggc-min-heapsize=4096'
& $cli compile --config-file $config --fqbn esp8266:esp8266:nodemcuv2 --jobs 1 `
    --build-property "compiler.cpp.extra_flags=$flags" `
    --build-property "compiler.c.extra_flags=$flags" `
    .\sonsor_value_read\01_rain
```

## Blynk IoT setup

1. Create a Blynk template for **ESP8266** with **WiFi**, then create a device from that template. Each sketch starts its mapping at V2. Use separate templates when running different sensors on independent devices to avoid conflicting mappings.
2. Create the virtual-pin datastreams listed in the sensor README. Match the data type and choose a range that covers the expected output. For switches, use 0–1. For ADC counts, use 0–1023. For motion axes and tared load counts, allow signed values.
3. Add a value display, indicator, or chart and assign each datastream to its widget.
4. In the sketch, replace the placeholders for template ID, template name, device auth token, and WiFi SSID/password. Use a 2.4 GHz network. With default placeholders, the timer and Serial readings run locally. With WiFi configured, sensor reads continue between cloud connection attempts.

## Wiring and analog input

- Connect sensor and NodeMCU grounds together. ESP8266 digital pins are 3.3 V logic. Check output voltages on 5 V-powered modules and use the specified level shifting.
- The ESP8266 chip's bare ADC accepts 0–1.0 V. Some NodeMCU boards have an onboard divider at the A0 header. Verify your own board's A0 rating before connecting an analog output. [ESP8266 Arduino Core reference](https://arduino-esp8266.readthedocs.io/en/latest/reference.html#analog-input)
- If the output can exceed A0's limit, use a divider with the upper resistor between AO and A0, and the lower resistor between A0 and GND. For a 5 V source and a bare 1.0 V full-scale input, 47 kΩ upper and 10 kΩ lower gives about 0.88 V before input loading. Verify the actual voltage and keep it below your board's limit. Calibrate ADC counts with the final divider in place.
- NodeMCU has one A0 channel. The wiring tables are intended for one sensor sketch at a time.

## Sketches

- [Rain Sensor](01_rain/README.md)
- [Resistive Soil Moisture Sensor](02_soil_moisture/README.md)
- [DHT11 and DHT22 Temperature and Humidity Sensors](dht/README.md)
- [MQ-3 Alcohol Sensor](04_mq3/README.md)
- [HC-SR04 Ultrasonic Distance Sensor](05_hc_sr04/README.md)
- [LDR Light Sensor](06_ldr/README.md)
- [HC-SR501 PIR Motion Sensor](07_hc_sr501/README.md)
- [FC-51 Infrared Obstacle Sensor](08_fc51/README.md)
- [BMP280 Barometric Pressure Sensor](09_bmp280/README.md)
- [Magnetic Reed Door Sensor](10_reed_door/README.md)
- [SW-420 Vibration Sensor](11_sw420/README.md)
- [KY-038 Sound Sensor](12_ky038/README.md)
- [TTP223 Capacitive Touch Sensor](13_ttp223/README.md)
- [MPU-6050 Accelerometer and Gyroscope](14_mpu6050/README.md)
- [Strain-Gauge Load Cell with HX711](15_hx711_load_cell/README.md)

The existing [ultrasonic reference](ultrasonic.ino/ultrasonic.ino.ino) contains WiFi and Blynk credentials. Keep that file private and rotate those credentials if they have been shared. The workshop sketches use placeholders.
