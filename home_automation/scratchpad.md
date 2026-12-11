# Technical Scratchpad

Technical notes and observations:

## 2026-12-08 17:23:12
User hardware update (2026-12-08): 2-channel relay module on NodeMCU ESP8266, IN1->D1 (GPIO5) controls bulb 1, IN2->D2 (GPIO4) controls bulb 2. main.ino updated to ACTIVE LOW relay logic (RELAY_ON=LOW, RELAY_OFF=HIGH) since most relay boards are active LOW; both pins initialized to RELAY_OFF in setup. If relay is active HIGH, user needs to swap RELAY_ON/RELAY_OFF values. Devices remain: bulb 1 (6b183b8f7d04ce9fd6834404), bulb 2 (6b183c237d04ce9fd68344fb), both SWITCH type. SinricPro 3.5.2 already validated. Wiring reminder: relay VCC->3V3 (or 5V/VIN if board has optocouplers and JD-VCC jumper), GND->GND, IN1->D1, IN2->D2.

## 2026-12-08 17:21:51
User devices: bulb 1 (6b183b8f7d04ce9fd6834404) and bulb 2 (6b183c237d04ce9fd68344fb), both registered as sinric.devices.types.SWITCH (not Light). App key 097f6f51-0d0c-405c-b3e9-77e04debfb28 shared by both. Board: NodeMCU ESP8266 (esp8266:esp8266:nodemcuv2). Sketch written to /main.ino using SinricProSwitch with single shared onPowerState callback dispatching by deviceId, pins D1/D2, restoreDeviceStates(true). SinricPro lib v3.5.2 validated. WIFI_SSID/WIFI_PASS placeholders still need user input.

