# Week 2 – ESP32 MQTT Device Publishing

## Objective
Connect an ESP32 to Wi-Fi and an MQTT broker, then publish temperature and humidity readings as JSON every 5 seconds.

## Tools
- Wokwi ESP32 Simulator
- Arduino C++
- MQTTX Desktop
- EMQX public MQTT broker
- PubSubClient library

## Project links
- Wokwi project: https://wokwi.com/projects/482836820474993665
- MQTT broker: `broker.emqx.io`
- MQTT port: `1883` (unencrypted TCP for this public-broker exercise)

## Wi-Fi configuration
For Wokwi simulation, the code uses:
- SSID: `Wokwi-GUEST`
- Password: empty
- Example simulated ESP32 IP shown in the Serial Monitor: `10.10.0.2`

**Important:** `REDDY LAVANYA S` is your home Wi-Fi name, but Wokwi's ESP32 simulator uses the special `Wokwi-GUEST` network. Do not enter your home Wi-Fi password in this public GitHub project. For a physical ESP32 board, change the SSID/password locally and do not commit private credentials.

## MQTT configuration
- Broker: `broker.emqx.io`
- Port: `1883`
- Publish topic: `altrion/umesh/temp`
- Publish interval: 5 seconds

## Example JSON payload
```json
{
  "device": "ESP32",
  "temperature": 29,
  "humidity": 60
}
```

The current Wokwi sketch generates simulated temperature and humidity values using `random()`. It does not yet read from a physical DHT sensor.

## MQTTX verification
In MQTTX, connect to `broker.emqx.io` on port `1883`, then create subscriptions such as:
- `altrion/umesh/temp` – exact topic
- `altrion/umesh/+` – one topic level below `altrion/umesh`
- `altrion/#` – all topic levels under `altrion`

The screenshots in `screenshots/` show the Wokwi setup, Wi-Fi/MQTT publishing output, and MQTTX message reception.

## Files
- `sketch.ino` – complete ESP32 Arduino source code
- `diagram.json` – Wokwi ESP32 board layout
- `libraries.txt` – Wokwi library dependency
- `screenshots/` – practical evidence

## How to run in Wokwi
1. Open the Wokwi project link above, or create a new ESP32 project.
2. Replace the contents of `sketch.ino` with the code in this folder.
3. Ensure `PubSubClient` is installed in Library Manager (or listed in `libraries.txt`).
4. Start the simulation.
5. Open the Serial Monitor and check for Wi-Fi and MQTT connection messages.
6. In MQTTX, connect to the same broker and subscribe to `altrion/umesh/temp`.
7. Confirm that a new JSON message appears approximately every 5 seconds.

## Learning outcomes
- ESP32 Wi-Fi connection
- MQTT broker connection
- MQTT topic publishing
- JSON payload formatting
- Periodic device data publishing
- Basic Wi-Fi and MQTT reconnection handling
- Verification using an MQTT desktop client

## Notes and limitations
- The public broker is shared and is intended for learning/testing; do not publish private or sensitive data.
- Port 1883 is not encrypted. Use TLS and authentication for production systems.
- MQTT reconnect is retried periodically. Wi-Fi reconnection currently waits until Wi-Fi is restored.
- QoS 0 is used by the sketch's `publish()` call. MQTTX screenshots also show separate QoS test activity; the device sketch does not claim to publish at QoS 1 or QoS 2.
