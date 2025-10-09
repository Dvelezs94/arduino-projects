// this code makes the integrated arduino LED blink
int led_pin = 2;

void setup() {
  pinMode(led_pin, OUTPUT);
}

void loop() {
  digitalWrite(led_pin, HIGH);
  delay(900); // in ms
  digitalWrite(led_pin, LOW);
  delay(100);
}
