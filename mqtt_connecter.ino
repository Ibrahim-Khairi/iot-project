#include <WiFiS3.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

const char* WIFI_SSID = "---";
const char* WIFI_PASS = "---";
const char* MQTT_HOST = "---";
const int   MQTT_PORT = ---;
const char* TOPIC     = "smarthome/livingroom/env";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
Adafruit_BME280 bme;

void connectWifi() {
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    delay(5000);
    Serial.print(".");
  }
  Serial.print(" connected, IP: ");
  Serial.println(WiFi.localIP());
}

void connectMqtt() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");
    if (mqtt.connect("uno-r4-livingroom")) {
      Serial.println(" connected");
    } else {
      Serial.print(" failed, rc=");
      Serial.println(mqtt.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  while (!Serial && millis() < 3000) {}
  if (!bme.begin(0x76)) {
    Serial.println("BME280 not found at 0x76");
    while (true) delay(1000);
  }
  connectWifi();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWifi();
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  char msg[100];
  snprintf(msg, sizeof(msg),
           "{\"temp\":%.2f,\"hum\":%.2f,\"pres\":%.2f}",
           bme.readTemperature(), bme.readHumidity(),
           bme.readPressure() / 100.0F);
  mqtt.publish(TOPIC, msg);
  Serial.println(msg);
  delay(5000);
}