#include "WiFi.h"



const char* ssid = "IZZI-F52E";
const char* password = "F0AF854EF52E";

void setup() {
    Serial.begin(115200);
    wifi_setup();
}

void loop() {

}

void wifi_setup(){
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to Wi-Fi");
  Serial.print("IP Address: " + WiFi.localIP());
  Serial.print("Gateway (Router IP): " + WiFi.gatewayIP());
}