#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

#define TRIG_PIN 5
#define ECHO_PIN 18

// AJUSTE AQUI
const char* WIFI_SSID     = "SEU_SSID";
const char* WIFI_PASSWORD = "SUA_SENHA";
const char* API_URL       = "http://SEU_IP:3000/api/sensor"; 
// Ex.: http://192.168.0.10:3000/api/sensor

void connectWifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi conectado. IP: ");
  Serial.println(WiFi.localIP());
}

long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout opcional
  long distance = duration * 0.034 / 2;
  return distance;
}

void sendToApi(long distance) {
  if (WiFi.status() != WL_CONNECTED) {
    connectWifi();
  }

  HTTPClient http;
  http.begin(API_URL);
  http.addHeader("Content-Type", "application/json");

  String body = "{ \"distance\": " + String(distance) + " }";

  int httpResponseCode = http.POST(body);
  Serial.print("POST /api/sensor -> ");
  Serial.println(httpResponseCode);

  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  connectWifi();
}

void loop() {
  long d = measureDistance();
  Serial.print("Distancia: ");
  Serial.print(d);
  Serial.println(" cm");

  sendToApi(d);  // envia para o Next

  delay(1000);   // 1 leitura por segundo
}