/*
  AirNode: ESP32 air quality node
  Sensors: MQ-135 (gas index), SDS011 (PM2.5/PM10 over UART), DHT22 (temp/humidity)
  Publishes JSON to  <TOPIC_BASE>/<NODE_ID>/data  every 5 s.
  Libraries: PubSubClient, DHT sensor library (Adafruit)
*/
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"

#define DHTPIN 4
#define DHTTYPE DHT22
#define MQ135_PIN 34      // ADC1, input only. Use a voltage divider: see docs/wiring.md
#define SDS_RX 16         // ESP32 RX2  <- SDS011 TX
#define SDS_TX 17         // ESP32 TX2  -> SDS011 RX

const unsigned long PUBLISH_MS = 5000;

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);

float pm25 = NAN, pm10 = NAN;
unsigned long lastPublish = 0;
char topic[96];

// Parse SDS011 frames: AA C0 PM25L PM25H PM10L PM10H ID1 ID2 CHECKSUM AB
// Re-syncs on the header and verifies the checksum, so a misaligned read is never published.
bool readSds011() {
  static uint8_t buf[10];
  static uint8_t idx = 0;
  bool got = false;
  while (Serial2.available()) {
    uint8_t b = Serial2.read();
    if (idx == 0 && b != 0xAA) continue;
    buf[idx++] = b;
    if (idx == 2 && buf[1] != 0xC0) { idx = 0; continue; }
    if (idx == 10) {
      idx = 0;
      if (buf[9] != 0xAB) continue;
      uint8_t sum = 0;
      for (int i = 2; i <= 7; i++) sum += buf[i];
      if (sum != buf[8]) continue;
      pm25 = (buf[2] | (buf[3] << 8)) / 10.0;
      pm10 = (buf[4] | (buf[5] << 8)) / 10.0;
      got = true;
    }
  }
  return got;
}

int readGasIndex() {
  long sum = 0;
  for (int i = 0; i < 16; i++) { sum += analogRead(MQ135_PIN); delay(2); }
  int raw = sum / 16;                 // 0..4095
  return map(raw, 0, 4095, 0, 500);   // uncalibrated relative index, not ppm
}

void connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) delay(500);
}

void connectMqtt() {
  if (WiFi.status() != WL_CONNECTED) connectWifi();
  if (WiFi.status() != WL_CONNECTED) return;
  String id = String("airnode-") + NODE_ID + "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  client.connect(id.c_str());
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, SDS_RX, SDS_TX);
  analogSetPinAttenuation(MQ135_PIN, ADC_11db);
  dht.begin();
  snprintf(topic, sizeof(topic), "%s/%s/data", TOPIC_BASE, NODE_ID);
  connectWifi();
  client.setServer(MQTT_HOST, MQTT_PORT);
}

void loop() {
  if (!client.connected()) { connectMqtt(); delay(500); }
  client.loop();
  readSds011();

  if (millis() - lastPublish >= PUBLISH_MS) {
    lastPublish = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h) || isnan(pm25) || isnan(pm10)) {
      Serial.println("Waiting for valid sensor data...");
      return;
    }
    char payload[200];
    snprintf(payload, sizeof(payload),
      "{\"node\":\"%s\",\"temp\":%.1f,\"hum\":%.1f,\"gas\":%d,\"pm25\":%.1f,\"pm10\":%.1f}",
      NODE_ID, t, h, readGasIndex(), pm25, pm10);
    if (client.connected()) client.publish(topic, payload);
    Serial.println(payload);
  }
}
