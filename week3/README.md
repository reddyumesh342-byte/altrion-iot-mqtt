# Week 3 - ESP32 MQTT Dashboard (Assessment Build)

## What this project demonstrates
1. ESP32 reads a potentiometer on GPIO 34.
2. ESP32 publishes readings every 2 seconds to MQTT.
3. Browser dashboard subscribes and plots live readings.
4. Dashboard publishes `ON` / `OFF` commands.
5. ESP32 subscribes and toggles an LED on GPIO 2.
6. ESP32 publishes confirmed LED state to a status topic.

## Folder structure
- `dashboard/` - HTML, CSS and JavaScript dashboard
- `esp32/sketch.ino` - ESP32 Arduino code

## Wokwi wiring
- Potentiometer VCC -> 3V3
- Potentiometer GND -> GND
- Potentiometer SIG -> GPIO 34
- LED anode through 220 ohm resistor -> GPIO 2
- LED cathode -> GND

## Setup
1. Add `PubSubClient` to Wokwi Library Manager.
2. Paste `esp32/sketch.ino` into Wokwi `sketch.ino`.
3. Keep the dashboard topic names exactly as shown in the sketch.
4. Open `dashboard/index.html` with VS Code Live Server.
5. Keep Wokwi simulation running while testing.
6. Turn potentiometer and confirm live chart changes.
7. Press LED ON/OFF and confirm both physical/simulated LED and dashboard status update.

## MQTT
- ESP32 TCP broker: `test.mosquitto.org:1883`
- Browser secure WebSocket broker: `wss://test.mosquitto.org:8081`
- Sensor: `umesh/esp32/sensor`
- Command: `umesh/esp32/led`
- LED feedback: `umesh/esp32/led/status`

The public broker is shared and unauthenticated. Use it only for demonstrations. For a public assessment, consider changing `umesh` to a unique topic prefix and updating both the sketch and dashboard.

## Evidence checklist for submission
- Screenshot of Wokwi circuit and Serial Monitor showing changing sensor values.
- Screenshot of dashboard showing connected status and live chart.
- Screenshot/video showing LED turns ON and OFF from dashboard.
- Short demo video showing sensor movement and remote control.
- Include this README and all source files in your GitHub `week3` folder.

## Important
A high-quality dashboard cannot guarantee a 100/100 score. Follow the assessor's exact rubric and demonstrate every required function live.
