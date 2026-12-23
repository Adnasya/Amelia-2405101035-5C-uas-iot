#include <WiFi.h>
#include <PubSubClient.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define LED_PIN 2

// Ubah batas jarak sesuai keinginanmu (dalam cm)
const float BATAS_JARAK = 30.0;

const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Broker MQTT publik gratis
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_topic = "uas_iot/2405101035/jarak";

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.print("Menghubungkan ke WiFi ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi terhubung!");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT...");
    String clientId = "ESP32-UAS-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("Terhubung ke MQTT!");
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      Serial.println(" coba lagi 2 detik...");
      delay(2000);
    }
  }
}

float bacaJarak() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long durasi = pulseIn(ECHO_PIN, HIGH);
  float jarak = durasi * 0.034 / 2;
  return jarak;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  float jarak = bacaJarak();
  String statusLampu;

  if (jarak < BATAS_JARAK) {
    digitalWrite(LED_PIN, HIGH);
    statusLampu = "NYALA";
  } else {
    digitalWrite(LED_PIN, LOW);
    statusLampu = "MATI";
  }

  // Format data JSON
  String payload = "{\"jarak\":" + String(jarak, 1) + ",\"lampu\":\"" + statusLampu + "\"}";
  client.publish(mqtt_topic, payload.c_str());

  Serial.print("Terkirim: ");
  Serial.println(payload);

  delay(1500);
}