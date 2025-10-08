// this code makes the integrated arduino LED blink
void setup() {
  pinMode(12, OUTPUT);
}

void loop() {
  digitalWrite(12, HIGH);
  delay(900); // in ms
  digitalWrite(12, LOW);
  delay(100);
}
