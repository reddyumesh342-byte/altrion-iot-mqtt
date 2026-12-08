#include <WiFi.h>
#include <PubSubClient.h>

// Wokwi virtual Wi-Fi
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// MQTT broker: ESP32 uses TCP port 1883
const char* MQTT_SERVER = "test.mosquitto.org";
const int MQTT_PORT = 1883;

// Keep these topics identical to dashboard settings
const char* SENSOR_TOPIC = "umesh/esp32/sensor";
const char* LED_TOPIC = "umesh/esp32/led";
const char* LED_STATUS_TOPIC = "umesh/esp32/led/status";

#define LED_PIN 2
#define POT_PIN 34

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

unsigned long lastPublish = 0;
unsigned long lastWifiAttempt = 0;
unsigned long lastMqttAttempt = 0;
const unsigned long PUBLISH_INTERVAL = 2000;

void publishLedStatus(bool isOn) {
  if (mqtt.connected()) {
    mqtt.publish(LED_STATUS_TOPIC, isOn ? "ON" : "OFF", true);
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) message += (char)payload[i];
  message.trim();
  message.toUpperCase();

  Serial.print("MQTT command on ");
  Serial.print(topic);
  Serial.print(": ");
  Serial.println(message);

  if (String(topic) == LED_TOPIC) {
    if (message == "ON") {
      digitalWrite(LED_PIN, HIGH);
      publishLedStatus(true);
      Serial.println("LED ON - status published");
    } else if (message == "OFF") {
      digitalWrite(LED_PIN, LOW);
      publishLedStatus(false);
      Serial.println("LED OFF - status published");
    } else {
      Serial.println("Unknown command. Use ON or OFF.");
    }
  }
}

void startWiFi() {
  Serial.println("Connecting to Wokwi Wi-Fi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);
  lastWifiAttempt = millis();
}

void connectMqtt() {
  Serial.print("Connecting to MQTT...");
  String clientId = "UmeshESP32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  if (mqtt.connect(clientId.c_str())) {
    Serial.println(" connected");
    mqtt.subscribe(LED_TOPIC);
    publishLedStatus(digitalRead(LED_PIN) == HIGH);
    Serial.println("Subscribed: " + String(LED_TOPIC));
  } else {
    Serial.print(" failed, state=");
    Serial.println(mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  analogReadResolution(12);

  Serial.println();
  Serial.println("WEEK 3 - ESP32 TWO-WAY MQTT DASHBOARD");
  startWiFi();
  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setKeepAlive(30);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWifiAttempt > 10000) {
      Serial.println("Wi-Fi unavailable; retrying...");
      startWiFi();
    }
    delay(10);
    return;
  }

  static bool wifiPrinted = false;
  if (!wifiPrinted) {
    Serial.println("Wi-Fi connected");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    wifiPrinted = true;
  }

  if (!mqtt.connected()) {
    if (millis() - lastMqttAttempt > 5000) {
      lastMqttAttempt = millis();
      connectMqtt();
    }
  } else {
    mqtt.loop();
  }

  if (mqtt.connected() && millis() - lastPublish >= PUBLISH_INTERVAL) {
    lastPublish = millis();
    int value = analogRead(POT_PIN);
    char payload[12];
    snprintf(payload, sizeof(payload), "%d", value);
    if (mqtt.publish(SENSOR_TOPIC, payload)) {
      Serial.print("Sensor published: ");
      Serial.println(value);
    } else {
      Serial.println("Sensor publish failed");
    }
  }
}
