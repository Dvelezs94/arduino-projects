#include "WiFi.h"
#include <Wire.h>
#include <PubSubClient.h>


int v1706Pin = 34;
int ad8232Pin = 35;
int light_sensor_hb;
int ecg_sensor_hb;
int waitTime = 50; // ms
int http_timeout = 500; // ms
String wifi_ip;
int failed_post_requests;

// POST API to to store data
const char* mosquitto_server = "mqtt://192.168.0.17:1883/heartbeat";

// Wifi
const char* ssid = "IZZI-F52E";
const char* password = "F0AF854EF52E";

// MQTT
const char *mqtt_server = "192.168.0.17";
const char *mqtt_topic_light = "heartbeat/light";
const char *mqtt_topic_ecg = "heartbeat/ecg";
const int mqtt_port = 1883;
const char* mqtt_client_id = "esp32-publisher"; // name of the device

// ----- WiFi and MQTT clients -----
WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
    Serial.begin(115200);

    // wifi
    wifi_setup();

    // mqtt
    client.setServer(mqtt_server, mqtt_port);

    // GPIO
    pinMode(v1706Pin, INPUT);
    pinMode(ad8232Pin, INPUT);
}

void loop() {
  // reconnect to wifi
  //   while (WiFi.status() != WL_CONNECTED) {
  //     delay(500);
  //     wifi_setup();
  //   }
  light_sensor_hb = analogRead(v1706Pin);
  ecg_sensor_hb = analogRead(ad8232Pin); 

  post_data(light_sensor_hb, ecg_sensor_hb);
  Serial.println("light: " + String(light_sensor_hb));
  Serial.println("ecg: " + String(ecg_sensor_hb));
  Serial.println("failed post: " + String(failed_post_requests));

  delay(waitTime);
}

void wifi_setup(){
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  wifi_ip = WiFi.localIP().toString();
  Serial.println("Connected to Wi-Fi");
  Serial.print("IP Address: ");
  Serial.println(wifi_ip);
  Serial.print("Gateway (Router IP): ");
  Serial.println(WiFi.gatewayIP());
}

void post_data(int light_value, int ecg_value){

  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  String light_payload = String(light_value);
  String ecg_payload = String(ecg_value);
  Serial.println("light payload: " + light_payload );
  Serial.println("ecg payload: " + ecg_payload );
  client.publish(mqtt_topic_light, light_payload.c_str());
  client.publish(mqtt_topic_ecg, ecg_payload.c_str());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect(mqtt_client_id)) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying in 5 seconds...");
      delay(5000);
    }
  }
}