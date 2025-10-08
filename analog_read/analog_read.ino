
// https://www.youtube.com/watch?v=5TitZmA66bI&list=PLGs0VKk2DiYw-L-RibttcvK-WBZm8WLEP&index=10
int readPin = A3;


void setup() {
    pinMode(readPin, INPUT);
    Serial.begin(9600);
}

void loop() {
    // sensor value goes from 0 to 1023, where 0 is 0V and 1023 is 5V
    int sensorValue = analogRead(readPin);
    // voltage is calculated  by multiplying the sensor value by the voltage of the power supply (5V) and dividing by the maximum value of the sensor (1023)
    float voltage = getVoltage(sensorValue);
    Serial.print(voltage);
    Serial.println("V");
    delay(200);
}

float getVoltage(int sensorValue) {
    return sensorValue * (5.0 / 1023.0);
}