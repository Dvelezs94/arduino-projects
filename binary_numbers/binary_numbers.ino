int w1 = 3;
int w2 = 4;
int w4 = 5;
int w8 = 6;
int w16 = 7;
int bitnumber = 5; // number of LEDs
int enumeration_start = 0;
int enumeration_end = 31;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);  // Initialize Serial communication
  pinMode(w1, OUTPUT);
  pinMode(w2, OUTPUT);
  pinMode(w4, OUTPUT);
  pinMode(w8, OUTPUT);
  pinMode(w16, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  for (int i = enumeration_start; i <= enumeration_end; i++) {
    int binary = toBinary(i, bitnumber);
    digitalWrite(w1, binary & 1);
    digitalWrite(w2, binary & 2);
    digitalWrite(w4, binary & 4);
    digitalWrite(w8, binary & 8);
    digitalWrite(w16, binary & 16);
    
    // Print the current number and its binary representation
    Serial.print("Number: ");
    Serial.print(i);
    Serial.print(" Binary: ");
    Serial.print(binary & 8 ? "1" : "0");
    Serial.print(binary & 4 ? "1" : "0");
    Serial.print(binary & 2 ? "1" : "0");
    Serial.println(binary & 1 ? "1" : "0");
    
    delay(200);
  }
}

int toBinary(int number, int bits) {
    // Implementation of the binary conversion
    // usage: toBinary(5, 4) 
    // returns: 0101
    int result = 0;
    int power = 1;
    
    for (int i = 0; i < bits; i++) {
        if (number & (1 << i)) {
            result += power;
        }
        power *= 2;
    }
    
    return result;
}