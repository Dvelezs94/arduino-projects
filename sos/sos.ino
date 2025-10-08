// Lection 2
// Here we introduce variables and for loops to 
// make an SOS transmiting device through the LED


int pinNumber = 13;

void setup() {
  pinMode(pinNumber, OUTPUT);
}

void loop() {
  int DOT_MS=150;
  int DASH_MS=300;
  
  // S
  for(int i = 0; i < 3; i++){
    digitalWrite(pinNumber, HIGH);
    delay(DOT_MS);
    digitalWrite(pinNumber, LOW);
    delay(DOT_MS);
  }
  // O
  for(int i = 0; i < 3; i++){
    digitalWrite(pinNumber, HIGH);
    delay(DASH_MS);
    digitalWrite(pinNumber, LOW);
    delay(DASH_MS);
  }
  // S
  for(int i = 0; i < 3; i++){
    digitalWrite(pinNumber, HIGH);
    delay(DOT_MS);
    digitalWrite(pinNumber, LOW);
    delay(DOT_MS);
  }
  // wait 3 seconds for next msg
  delay(3000);

}
