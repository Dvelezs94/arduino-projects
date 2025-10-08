int red_led = 3;
int green_led = 4;
int blue_led = 5;

void setup () {
    pinMode(red_led, OUTPUT);
    pinMode(green_led, OUTPUT);
    pinMode(blue_led, OUTPUT);
}

void loop() {
    analogWrite(red_led, 125);
    analogWrite(green_led, 20);
    analogWrite(blue_led, 80);
    delay(1000);
    reset_colors();
    delay(1000);
}

void reset_colors() {
    analogWrite(red_led, 0);
    analogWrite(green_led, 0);
    analogWrite(blue_led, 0);
}