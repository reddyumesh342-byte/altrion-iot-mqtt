# Week 4 – Secure IoT Project

## ESP32 + EMQX Cloud | MQTT Authentication & TLS

### Project overview
This project demonstrates secure MQTT communication between an ESP32 and an EMQX Cloud broker. The ESP32 reads a potentiometer value, publishes sensor data, detects threshold crossings, publishes alert messages, and accepts MQTT commands for LED control.

### Technologies
- ESP32
- Arduino C++
- Wokwi Simulator
- EMQX Cloud
- MQTTX Desktop
- PubSubClient
- TLS using `WiFiClientSecure`
- DigiCert Global Root G2 CA certificate

### Security configuration
- MQTT username/password authentication
- MQTT over TLS on port `8883`
- CA certificate verification
- NTP time synchronization before the TLS connection

**Credential safety:** `code/secrets.h` is intentionally excluded from Git. Copy `code/secrets.example.h` to `code/secrets.h`, then enter your EMQX username and a newly rotated password. Do not commit `secrets.h`. The password previously exposed in chat/code should be rotated before using this project publicly.

### MQTT topics

| Topic | Purpose |
|---|---|
| `umesh/esp32/sensor` | ESP32 sensor readings and status |
| `umesh/esp32/alert` | Threshold exceeded / normal again alerts |
| `umesh/esp32/led` | Remote LED ON/OFF commands |

### Threshold behavior
- Threshold: `3000`
- Above 3000: publishes a `THRESHOLD EXCEEDED` alert on the transition into HIGH.
- When the reading returns to 3000 or below: publishes `NORMAL AGAIN`.

### Setup
1. Open the Wokwi ESP32 project or an ESP32 project in Arduino IDE.
2. Install the `PubSubClient` library.
3. In the `code` folder, copy `secrets.example.h` to `secrets.h`.
4. Set `MQTT_USERNAME_SECRET` and `MQTT_PASSWORD_SECRET` in `secrets.h`.
5. Copy `code/sketch.ino` and `code/secrets.h` into your Arduino sketch folder (or keep them together in the same project).
6. Confirm the broker hostname, port, topics, and CA certificate match your EMQX deployment.
7. Run the ESP32 and subscribe in MQTTX to:
   - `umesh/esp32/sensor`
   - `umesh/esp32/alert`
8. To test remote LED control, publish `ON` or `OFF` to `umesh/esp32/led`.

### Test evidence
The project was tested with:
- EMQX Cloud broker running
- MQTTX secure connection
- Sensor publishing
- HIGH threshold alert received (`sensor_value: 3382`, threshold `3000`)
- NORMAL AGAIN alert received

Add your own screenshots to the `screenshots/` folder before submitting.

### Folder structure
```text
week4/
├── code/
│   ├── sketch.ino
│   └── secrets.example.h
├── screenshots/
│   └── README.md
├── .gitignore
└── README.md
```

### What I did and learned
I configured an EMQX Cloud MQTT broker, created username/password authentication, and connected an ESP32 using TLS on port 8883 with a trusted CA certificate. I published sensor readings, implemented threshold-based HIGH and NORMAL AGAIN alerts, and tested message reception using MQTTX. I also implemented MQTT-based remote LED control.

### Conclusion
This project demonstrates authenticated and encrypted MQTT communication for an ESP32-based IoT monitoring system.
