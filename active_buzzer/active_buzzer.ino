int pin = 3;
int wait = 5000;

void setup() {
  pinMode(pin, OUTPUT);
}

void loop() {
  analogWrite(pin, 255);
  delay(wait);
  analogWrite(pin, 125);
  delay(wait);
  analogWrite(pin, 0);
  delay(wait);
}