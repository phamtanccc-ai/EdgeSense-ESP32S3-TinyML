#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "secrets.h"
#include "model_config.h"
#include "model_data.h"

// ================== WIFI ==================
const char* WIFI_SSID = "your_wifi_ssid";
const char* WIFI_PASSWORD = "your_wifi_password";

// ================== MQTT ==================
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* TOPIC_SCORE = "edgesense/tann/score";
const char* TOPIC_STATUS = "edgesense/tann/status";
const char* TOPIC_LED = "edgesense/tann/led";

// ================== LED ==================
#define LED_PIN 14

// ================== MPU6050 ==================
Adafruit_MPU6050 mpu;

// ================== MQTT CLIENT ==================
WiFiClient espClient;
PubSubClient client(espClient);

// ================== DATA WINDOW ==================
float windowData[WINDOW_SIZE][NUM_AXIS];
int sampleIndex = 0;

// Chống nhiễu trạng thái
int abnormalCount = 0;
int normalCount = 0;
const int CONFIRM_COUNT = 3;
bool isAbnormal = false;

// Gửi MQTT mỗi 1 giây
unsigned long lastPublishTime = 0;
const unsigned long PUBLISH_INTERVAL = 1000;

float lastScore = 0.0f;

// ================== WIFI CONNECT ==================
void connectWiFi() {
  Serial.print("Dang ket noi WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// ================== MQTT CONNECT ==================
void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Dang ket noi MQTT...");

    String clientId = "EdgeSense-ESP32S3-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" thu lai sau 2 giay");
      delay(2000);
    }
  }
}

// ================== RMS SCORE ==================
float calculateRmsScore() {
  float sumSq = 0.0f;

  for (int i = 0; i < WINDOW_SIZE; i++) {
    for (int j = 0; j < NUM_AXIS; j++) {
      float v = windowData[i][j];
      sumSq += v * v;
    }
  }

  float meanSq = sumSq / (WINDOW_SIZE * NUM_AXIS);
  return sqrt(meanSq);
}

// ================== UPDATE STATUS ==================
void updateStatus(float score) {
  if (score > ANOMALY_THRESHOLD) {
    abnormalCount++;
    normalCount = 0;
  } else {
    normalCount++;
    abnormalCount = 0;
  }

  if (abnormalCount >= CONFIRM_COUNT) {
    isAbnormal = true;
  }

  if (normalCount >= CONFIRM_COUNT) {
    isAbnormal = false;
  }

  if (isAbnormal) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
}

// ================== MQTT PUBLISH ==================
void publishMQTT() {
  if (millis() - lastPublishTime >= PUBLISH_INTERVAL) {
    lastPublishTime = millis();

    char scoreBuffer[20];
    dtostrf(lastScore, 1, 4, scoreBuffer);

    const char* statusText = isAbnormal ? "ABNORMAL" : "NORMAL";
    const char* ledText = isAbnormal ? "ON" : "OFF";

    client.publish(TOPIC_SCORE, scoreBuffer);
    client.publish(TOPIC_STATUS, statusText);
    client.publish(TOPIC_LED, ledText);

    Serial.print("MQTT Published -> Score: ");
    Serial.print(scoreBuffer);
    Serial.print(" | Status: ");
    Serial.print(statusText);
    Serial.print(" | LED: ");
    Serial.println(ledText);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(8, 9);

  Serial.println("EdgeSense - MQTT Dashboard Version");

  if (!mpu.begin()) {
    Serial.println("Khong tim thay MPU6050!");
    Serial.println("Kiem tra lai day VCC, GND, SDA, SCL");
    while (1) {
      delay(10);
    }
  }

  Serial.println("MPU6050 OK!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.print("Model size: ");
  Serial.print(g_model_len);
  Serial.println(" bytes");

  connectWiFi();

  client.setServer(MQTT_SERVER, MQTT_PORT);

  Serial.println("Dang thu cua so 50 mau...");
}

void loop() {
  if (!client.connected()) {
    reconnectMQTT();
  }

  client.loop();

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float raw[3] = {
    a.acceleration.x,
    a.acceleration.y,
    a.acceleration.z
  };

  for (int i = 0; i < NUM_AXIS; i++) {
    windowData[sampleIndex][i] =
      (raw[i] - SCALER_MEAN[i]) / SCALER_SCALE[i];
  }

  sampleIndex++;

  if (sampleIndex >= WINDOW_SIZE) {
    sampleIndex = 0;

    lastScore = calculateRmsScore();

    updateStatus(lastScore);

    Serial.print("Score: ");
    Serial.print(lastScore, 4);

    Serial.print(" | Threshold: ");
    Serial.print(ANOMALY_THRESHOLD, 4);

    Serial.print(" | Status: ");

    if (isAbnormal) {
      Serial.println("ABNORMAL");
    } else {
      Serial.println("NORMAL");
    }

    publishMQTT();
  }

  delay(20);
}