# Strain-Gauge Load Cell with HX711

Load bends the strain gauge and changes the Wheatstone bridge's differential voltage. HX711 amplifies and digitizes that voltage. Subtract the unloaded count for tare, then divide by calibration counts per gram.

## Hardware wiring

HX711 module supporting 3.3 V operation: VCC → 3V3, GND → GND, DOUT/DT → D2 (GPIO4), SCK/CLK → D1 (GPIO5). Connect load cell excitation E+/E− and signal A+/A− using its datasheet. Wire colors vary.

## Upload and run

Open [15_hx711_load_cell.ino](15_hx711_load_cell.ino) in Arduino IDE. Select **NodeMCU 1.0 (ESP-12E Module)** and follow the [workshop setup](../README.md#arduino-ide-setup). Install **Blynk** and **HX711 Arduino Library by Bogdan Necula / bogde**. Open Serial Monitor at **115200 baud**. The sample interval is **200 ms**.

## Blynk datastreams

| Virtual pin | Measurement | Type |
| --- | --- | --- |
| V2 | Tared HX711 counts | Integer |
| V3 | Mass (g) | Double |

To enable dashboard updates, set up these datastreams and enter your device and WiFi credentials as shown in the [Blynk setup](../README.md#blynk-iot-setup).

## Test the sensor

Reset with the platform empty and wait for `Tare complete`. Place a known mass on it, wait for the count to settle and divide the signed V2 reading by the mass in grams. For example, −105,000 counts with 500 g gives −210 counts/g. Enter that value in `COUNTS_PER_GRAM`, re-upload and let the empty scale tare again. V3 starts publishing once the factor is set. Keep the test mass below the load cell's rated capacity.
