int pr = A0;
int led = 10; 
int wait = 100;


void setup() {
  pinMode(pr, INPUT);
  Serial.begin(9600);
}

void loop() {
    int pv = readPhotoValue();
    while (pv < 300) {
        digitalWrite(led, HIGH);
        pv = readPhotoValue();
        delay(wait);
    }
    digitalWrite(led, LOW);  // Turn off LED when light level is sufficient
    delay(wait);
}

int readPhotoValue() {
    int photoValue = analogRead(pr);  // Read the photoresistor again
    Serial.print(photoValue);
    Serial.println(" PR");
    return photoValue;
}