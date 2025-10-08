#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int hbPin = 2;
int thresholdPin = 25;
int buzzerPin = 23;
int heartbeat;
int soundThreshold;
int waitTime = 200; // ms

void setup() {
  Wire.begin(21, 22); // SDA=21, SCL=22
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // 0x3C is common I2C address
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.display();

  pinMode(hbPin, INPUT);
  pinMode(thresholdPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  heartbeat = analogRead(hbPin);
  soundThreshold = analogRead(thresholdPin);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Heartbeat:" + String(heartbeat));
  display.println("Threshold is: " + String(soundThreshold));
  display.display();

  // sound
  if (heartbeat >= soundThreshold) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }

  Serial.println("Heartbeat:" + String(heartbeat));
  Serial.println("Threshold is: " + String(soundThreshold));

  delay(waitTime);
}
