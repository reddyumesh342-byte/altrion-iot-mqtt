
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <time.h>
#include "secrets.h"

// ==================================================
// 1. WIFI CONFIGURATION
// ==================================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ==================================================
// 2. EMQX CLOUD CONFIGURATION
// ==================================================

const char* MQTT_SERVER =
  "f19facc3.ala.asia-southeast1.emqxsl.com";

const int MQTT_PORT = 8883;

const char* MQTT_USERNAME = MQTT_USERNAME_SECRET;

// IMPORTANT: Enter your NEW EMQX password.
// Never upload your password to GitHub.

const char* MQTT_PASSWORD = MQTT_PASSWORD_SECRET;

const char* MQTT_CLIENT_ID = "UmeshESP32_Week4";

// ==================================================
// 3. MQTT TOPICS
// ==================================================

const char* SENSOR_TOPIC = "umesh/esp32/sensor";
const char* LED_TOPIC = "umesh/esp32/led";
const char* ALERT_TOPIC = "umesh/esp32/alert";

// ==================================================
// 4. HARDWARE CONFIGURATION
// ==================================================

#define LED_PIN 2
#define POT_PIN 34

// ==================================================
// 5. SENSOR THRESHOLD
// ==================================================

const int SENSOR_THRESHOLD = 3000;

bool previousHighState = false;

// ==================================================
// 6. TIMERS
// ==================================================

unsigned long lastPublish = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;

const unsigned long PUBLISH_INTERVAL = 2000;
const unsigned long WIFI_RETRY_INTERVAL = 10000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;

bool wifiMessageShown = false;
bool timeConfigStarted = false;
bool timeMessageShown = false;

// ==================================================
// 7. SECURE MQTT CLIENT
// ==================================================

WiFiClientSecure espClient;
PubSubClient mqttClient(espClient);

// ==================================================
// 8. DIGICERT GLOBAL ROOT G2 CERTIFICATE
// Original certificate supplied for this project
// ==================================================

const char* ROOT_CA = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDjjCCAnagAwIBAgIQAzrx5qcRqaC7KGSxHQn65TANBgkqhkiG9w0BAQsFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBH
MjAeFw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEcyMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuzfNNNx7a8myaJCtSnX/RrohCgiN9RlUyfuI
2/Ou8jqJkTx65qsGGmvPrC3oXgkkRLpimn7Wo6h+4FR1IAWsULecYxpsMNzaHxmx
1x7e/dfgy5SDN67sH0NO3Xss0r0upS/kqbitOtSZpLYl6ZtrAGCSYP9PIUkY92eQ
q2EGnI/yuum06ZIya7XzV+hdG82MHauVBJVJ8zUtluNJbd134/tJS7SsVQepj5Wz
tCO7TG1F8PapspUwtP1MVYwnSlcUfIKdzXOS0xZKBgyMUNGPHgm+F6HmIcr9g+UQ
vIOlCsRnKPZzFBQ9RnbDhxSJITRNrw9FDKZJobq7nMWxM4MphQIDAQABo0IwQDAP
BgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAdBgNVHQ4EFgQUTiJUIBiV
5uNu5g/6+rkS7QYXjzkwDQYJKoZIhvcNAQELBQADggEBAGBnKJRvDkhj6zHd6mcY
1Yl9PMWLSn/pvtsrF9+wX3N3KjITOYFnQoQj8kVnNeyIv/iPsGEMNKSuIEyExtv4
NeF22d+mQrvHRAiGfzZ0JFrabA0UWTW98kndth/Jsw1HKj2ZL7tcu7XUIOGZX1NG
Fdtom/DzMNU+MeKNhJ7jitralj41E6Vf8PlwUHBHQRFXGU7Aj64GxJUTFy8bJZ91
8rGOmaFvE7FBcf6IKshPECBV1/MUReXgRPTqh5Uykw7+U0b6LJ3/iyK5S9kJRaTe
pLiaWN0bfVKfjllDiIGknibVb63dDcY3fe0Dkhvld1927jyNxF1WW6LZZm6zNTfl
MrY=
-----END CERTIFICATE-----
)EOF";

// ==================================================
// 9. START WIFI CONNECTION
// ==================================================

void connectWiFi() {

  Serial.println();
  Serial.println("Connecting to Wokwi WiFi...");

  WiFi.mode(WIFI_STA);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  lastWiFiAttempt = millis();
}

// ==================================================
// 10. TIME SYNCHRONIZATION
// ==================================================

void synchronizeTime() {

  if (!timeConfigStarted) {

    Serial.println("Starting NTP time synchronization...");

    configTime(
      0,
      0,
      "pool.ntp.org",
      "time.nist.gov"
    );

    timeConfigStarted = true;
  }

  time_t now = time(nullptr);

  if (now > 1700000000) {

    if (!timeMessageShown) {

      Serial.println("System time synchronized!");

      timeMessageShown = true;
    }

  }
  else {

    if (!timeMessageShown) {

      Serial.println("Waiting for valid system time...");

    }

  }
}

// ==================================================
// 11. MQTT CALLBACK - REMOTE LED CONTROL
// ==================================================

void callback(char* topic, byte* payload,
              unsigned int length) {

  String message = "";

  for (unsigned int i = 0; i < length; i++) {

    message += (char)payload[i];

  }

  message.trim();
  message.toUpperCase();

  Serial.print("Received Topic: ");
  Serial.println(topic);

  Serial.print("Received Command: ");
  Serial.println(message);

  if (String(topic) == LED_TOPIC) {

    if (message == "ON") {

      digitalWrite(LED_PIN, HIGH);

      Serial.println("LED turned ON");

    }

    else if (message == "OFF") {

      digitalWrite(LED_PIN, LOW);

      Serial.println("LED turned OFF");

    }

    else {

      Serial.println("Invalid LED command");

    }

  }
}

// ==================================================
// 12. CONNECT TO EMQX CLOUD
// ==================================================

void reconnectMQTT() {

  Serial.println();
  Serial.println("Connecting to EMQX Cloud...");

  if (mqttClient.connect(
        MQTT_CLIENT_ID,
        MQTT_USERNAME,
        MQTT_PASSWORD
      )) {

    Serial.println();
    Serial.println("================================");
    Serial.println(" SECURE MQTT CONNECTED!");
    Serial.println(" TLS CERTIFICATE VERIFIED");
    Serial.println("================================");

    if (mqttClient.subscribe(LED_TOPIC)) {

      Serial.println("LED subscription successful!");

    }
    else {

      Serial.println("LED subscription failed!");

    }

  }

  else {

    Serial.print("MQTT connection failed. State: ");

    Serial.println(mqttClient.state());

  }
}

// ==================================================
// 13. SENSOR DATA PUBLISHING
// ==================================================

void publishSensorData() {

  int sensorValue = analogRead(POT_PIN);

  bool highState =
    sensorValue > SENSOR_THRESHOLD;

  char data[200];

  snprintf(
    data,
    sizeof(data),
    "{\"device\":\"ESP32\","
    "\"sensor_value\":%d,"
    "\"threshold\":%d,"
    "\"status\":\"%s\","
    "\"security\":\"TLS\"}",
    sensorValue,
    SENSOR_THRESHOLD,
    highState ? "HIGH" : "NORMAL"
  );

  if (mqttClient.publish(SENSOR_TOPIC, data)) {

    Serial.println();
    Serial.println("Sensor data published:");

    Serial.println(data);

  }

  else {

    Serial.println("Sensor publishing failed!");

  }

  // HIGH THRESHOLD ALERT

  if (highState && !previousHighState) {

    char alert[150];

    snprintf(
      alert,
      sizeof(alert),
      "{\"device\":\"ESP32\","
      "\"alert\":\"THRESHOLD EXCEEDED\","
      "\"sensor_value\":%d,"
      "\"threshold\":%d}",
      sensorValue,
      SENSOR_THRESHOLD
    );

    if (mqttClient.publish(ALERT_TOPIC, alert)) {

      Serial.println("WARNING: THRESHOLD EXCEEDED!");

    }

  }

  // NORMAL CONDITION ALERT

  if (!highState && previousHighState) {

    mqttClient.publish(
      ALERT_TOPIC,
      "{\"device\":\"ESP32\",\"alert\":\"NORMAL AGAIN\"}"
    );

    Serial.println("Sensor returned to normal!");

  }

  previousHighState = highState;
}

// ==================================================
// 14. SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  analogReadResolution(12);

  Serial.println();
  Serial.println("====================================");
  Serial.println(" WEEK 4 - SECURE IOT PROJECT");
  Serial.println(" ESP32 + EMQX CLOUD");
  Serial.println(" MQTT AUTHENTICATION + TLS");
  Serial.println("====================================");

  // Configure trusted CA certificate

  espClient.setCACert(ROOT_CA);

  // Configure MQTT

  mqttClient.setServer(
    MQTT_SERVER,
    MQTT_PORT
  );

  mqttClient.setCallback(callback);

  mqttClient.setKeepAlive(60);

  mqttClient.setBufferSize(512);

  mqttClient.setSocketTimeout(15);

  // Start WiFi

  connectWiFi();

  Serial.println("ESP32 setup completed!");

}

// ==================================================
// 15. MAIN LOOP
// ==================================================

void loop() {

  // WIFI CONNECTION CHECK

  if (WiFi.status() != WL_CONNECTED) {

    wifiMessageShown = false;

    timeConfigStarted = false;

    timeMessageShown = false;

    if (mqttClient.connected()) {

      mqttClient.disconnect();

    }

    if (millis() - lastWiFiAttempt >= WIFI_RETRY_INTERVAL) {

      Serial.println("WiFi disconnected. Reconnecting...");

      WiFi.disconnect();

      connectWiFi();

    }

    return;
  }

  // WIFI CONNECTED

  if (!wifiMessageShown) {

    Serial.println();

    Serial.println("WIFI CONNECTED!");

    Serial.print("IP Address: ");

    Serial.println(WiFi.localIP());

    wifiMessageShown = true;

  }

  // SYNCHRONIZE TIME BEFORE TLS

  synchronizeTime();

  time_t currentTime = time(nullptr);

  if (currentTime < 1700000000) {

    delay(100);

    return;

  }

  // MQTT CONNECTION

  if (!mqttClient.connected()) {

    if (millis() - lastMQTTAttempt >= MQTT_RETRY_INTERVAL) {

      lastMQTTAttempt = millis();

      reconnectMQTT();

    }

  }

  else {

    mqttClient.loop();

  }

  // PUBLISH SENSOR DATA EVERY 2 SECONDS

  if (mqttClient.connected() &&
      millis() - lastPublish >= PUBLISH_INTERVAL) {

    lastPublish = millis();

    publishSensorData();

  }

}
