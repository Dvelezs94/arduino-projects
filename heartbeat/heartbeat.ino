// heartbeat monitor
// when a heartbeat is detected, a sound is emitted through buzzer
// PulseSensor library is under ~/Arduino/libraries/

// #include "nPlotter.h"

int hbPin = 2;
int buzzerPin = 23;
int hbThreshold = 517;
int waitTime = 200; // ms

// double plot_x; // global plotter variable
// Plotter p; // create plotter

void setup() {
  Serial.begin(9600);

  pinMode(buzzerPin, OUTPUT);
  pinMode(hbPin, INPUT);

  // p.Begin(); // start plotter
  // p.AddTimeGraph( "Heartbeats", 1500, "Light sensor", plot_x ); // add any graphs you want
}

void loop() {
  
  int hbSignal = analogRead(hbPin);
  Serial.println(String(hbSignal));

  // plot_x = hbSignal;

  // p.Plot();

  if (hbSignal >= hbThreshold) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }
  
  delay(waitTime);
}