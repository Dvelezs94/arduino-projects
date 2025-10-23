#include "WiFi.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HTTPClient.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int hbPin = 34;
int thresholdPin = 35;
int buzzerPin = 23;
int heartbeat;
int soundThreshold;
int waitTime = 50; // ms
int http_timeout = 500; // ms
String wifi_ip;
int failed_post_requests;

// POST API to to store data
const char* influx_host = "http://192.168.0.17:8086/api/v2/write?org=my-org&bucket=sensors&precision=us";
String influx_token = "my-super-secret-token";

const char* ssid = "IZZI-F52E";
const char* password = "F0AF854EF52E";

void setup() {
    Serial.begin(115200);

    // wifi
    wifi_setup();

    // display
    Wire.begin(21, 22); // SDA=21, SCL=22
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // 0x3C is common I2C address
        Serial.println(F("SSD1306 allocation failed"));
        for(;;);
    }
    display.display();

    // GPIO
    pinMode(hbPin, INPUT);
    pinMode(thresholdPin, INPUT);
    pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // reconnect to wifi
  //   while (WiFi.status() != WL_CONNECTED) {
  //     delay(500);
  //     wifi_setup();
  //   }
  heartbeat = analogRead(hbPin);
  soundThreshold = analogRead(thresholdPin);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("IP: " + wifi_ip);
  display.println("Heartbeat:" + String(heartbeat));
  display.println("Threshold: " + String(soundThreshold));
  display.println("failed post: " + String(failed_post_requests));
  display.display();
  post_data("heartbeat", heartbeat);

  // sound
  if (heartbeat >= soundThreshold) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }

  Serial.println("Heartbeat: " + String(heartbeat));
  Serial.println("Threshold is: " + String(soundThreshold));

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

void post_data(String measurement_name, float value){
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi disconnected, reconnecting...");
    wifi_setup();
    return;
  }

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    http.setTimeout(http_timeout);

    // Set destination
    http.begin(influx_host); 

    // header
    String auth_header = "Token " + influx_token;
    http.addHeader("Authorization", auth_header);

    // Create JSON data
    String requestBody = measurement_name + ",sensor=esp32 value=" + String(value);

    // Send POST request
    int httpResponseCode = http.POST(requestBody);

    // Print response
    if (httpResponseCode >= 200 && httpResponseCode <= 299) {
      Serial.printf("HTTP Response code: %d\n", httpResponseCode);
      //String payload = http.getString();
      //Serial.println("Response: " + payload);
    } else {
      Serial.printf("Error code: %d\n", httpResponseCode);
      failed_post_requests++;
    }

    http.end();  // Free resources
  } else {
    Serial.println("WiFi Disconnected");
  }
}