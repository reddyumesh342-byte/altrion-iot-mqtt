#include <WiFi.h>
#include <PubSubClient.h>

// Wokwi's built-in simulated Wi-Fi network.
// Do not replace these with your home Wi-Fi credentials when using Wokwi.
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// Public MQTT broker used for this learning exercise.
const char* MQTT_BROKER = "broker.emqx.io";
const int MQTT_PORT = 1883;

// Use your own topic namespace to avoid collisions with other learners.
const char* MQTT_TOPIC = "altrion/umesh/temp";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastPublish = 0;
const unsigned long PUBLISH_INTERVAL = 5000;
unsigned long lastReconnectAttempt = 0;
const unsigned long RECONNECT_INTERVAL = 5000;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6); // Wokwi-GUEST channel

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

bool reconnectMQTT() {
  if (mqttClient.connected()) {
    return true;
  }

  Serial.print("Connecting to MQTT...");

  // A unique client ID helps prevent one simulator session disconnecting another.
  String clientId = "Umesh-ESP32-";
  clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

  if (mqttClient.connect(clientId.c_str())) {
    Serial.println("Connected!");
    return true;
  }

  Serial.print("MQTT connection failed, state=");
  Serial.println(mqttClient.state());
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("Week 2 - ESP32 MQTT Device Publishing");

  connectWiFi();

  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setKeepAlive(30);

  reconnectMQTT();
}

void loop() {
  // Reconnect to Wi-Fi if the connection is lost.
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // Retry MQTT connection periodically without blocking the whole loop.
  if (!mqttClient.connected() &&
      (millis() - lastReconnectAttempt >= RECONNECT_INTERVAL)) {
    lastReconnectAttempt = millis();
    reconnectMQTT();
  }

  mqttClient.loop();

  // Publish one JSON message every five seconds.
  if (mqttClient.connected() &&
      (millis() - lastPublish >= PUBLISH_INTERVAL)) {
    lastPublish = millis();

    // Simulated readings for Wokwi. Replace with real sensor readings
    // when connecting a physical temperature/humidity sensor.
    int temperature = random(25, 36);
    int humidity = random(40, 81);

    char payload[128];
    snprintf(payload, sizeof(payload),
             "{\"device\":\"ESP32\",\"temperature\":%d,\"humidity\":%d}",
             temperature, humidity);

    Serial.println();
    Serial.println("Publishing MQTT data...");
    Serial.print("Topic: ");
    Serial.println(MQTT_TOPIC);
    Serial.print("Payload: ");
    Serial.println(payload);

    if (mqttClient.publish(MQTT_TOPIC, payload)) {
      Serial.println("MQTT DATA PUBLISHED");
    } else {
      Serial.println("MQTT publish failed");
    }
  }

  delay(10);
}
