# Smart Home IoT Temperature & Humidity Monitor

A BME280 sensor on an Arduino UNO R4 WiFi publishes readings over MQTT (Mosquitto) to a Node-RED Dashboard 2.0. An SSD1306 OLED can show the readings locally.

**Data flow:** BME280 => Arduino Board => MQTT => Node-RED dashboard

## Hardware
- Arduino UNO R4 WiFi
- BME280 sensor (I2C, address 0x76)
- SSD1306 OLED, 4-pin I2C (address 0x3C)
- Breadboard and jumper wires

## Wiring (both devices share the I2C bus)
| Sensor/OLED pin | Arduino pin |
|---|---|
| VCC / VDD | 3.3V |
| GND | GND |
| SCL | SCL |
| SDA | SDA |

## Files
- `sensor_scanner.ino`: I2C scanner, lists the addresses of all connected devices (expect 0x76 and 0x3C).
- `display_initial_text.ino`: checks that text appears on the OLED.
- `mqtt_connector.ino`: reads the BME280 and publishes JSON to MQTT.
- `flows.json`: Node-RED dashboard flow.
- `mosquitto.conf`: broker configuration.

## Arduino IDE setup
1. Install the Arduino IDE.
2. Boards Manager: install **Arduino UNO R4 Boards**.
3. Library Manager, install:
   - Adafruit BME280 Library (and Adafruit Unified Sensor)
   - Adafruit SSD1306
   - Adafruit GFX Library
   - PubSubClient (MQTT)
   - WiFiS3 comes with the UNO R4 board package
4. In `mqtt_connector.ino`, set your Wi-Fi name, Wi-Fi password and the laptop's IP address (the broker).
```
const char* ssid = "YOUR_WIFI_NAME"; // your wifi/hotspot
const char* password = "YOUR_WIFI_PASSWORD"; 
const char* mqtt_server = "192.168.0.2";  // your laptop's local IP
const int mqtt_port = 1883;               
```

## MQTT broker (Mosquitto)
1. Install Mosquitto on the laptop.
2. Use this config (`mosquitto.conf`):
```
listener 1883 0.0.0.0
allow_anonymous true
```
3. Start it with `mosquitto -c mosquitto.conf -v`.
4. Allow port 1883 through the firewall, including the Public network profile if needed.
5. Find the laptop's IP (`ipconfig`). It may change between networks, so update the sketch if so.

Note: anonymous access is fine for a local demo but not for real deployments.

## Node-RED dashboard
1. Install Node.js, then run `npm install -g node-red`, then `node-red`.
2. Install **@flowfuse/node-red-dashboard** (Dashboard 2.0) via Manage Palette.
3. Menu, Import, paste `flows.json`.
4. Flow: `mqtt in` (topic `smarthome/livingroom/env`) => `json` (set to *Always convert to JavaScript Object*) => gauge (`msg.payload.temp`, range 15-35), chart (`msg.payload.hum`), debug.
5. Deploy and open `http://localhost:1880/dashboard`.

## MQTT message
Topic: `smarthome/livingroom/env`, published every 5 seconds:
```
{"temp": 22.4, "hum": 45.1, "pres": 1012.3}
```
Invalid readings (I2C glitches) are skipped.

## Troubleshooting
- Scanner finds nothing: check SDA/SCL and 3.3V/GND, and look for loose jumpers or shorts.
- No data on dashboard: confirm the broker IP, the firewall rule and the topic name.
- OLED blank: confirm address 0x3C and a firm connection.
- Absurd values (e.g. 178°C): loose wire on the I2C bus.

## Authors
Group coursework project
1. Hassan Ibrahim - Group Lead, Testing & Analysis
2. Alex Woods - Hardware Lead, Component Procurement & Artefact Assembly
3. Ibrahim Khairi - Software Lead, Artefact Finalisation & Sketch + MQTT
4. Anas Alsebai - Documentation Lead, Presentation + Poster & Demo
