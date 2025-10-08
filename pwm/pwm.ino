// With PMW you can control intensity of the current through the pin
// This is a sample pulse mechanism to control the brightness of the LED

void setup() {
    pinMode(11, OUTPUT);
}

void loop() {
    int max_brightness = 128;

    for (int current_brightness = 0; current_brightness < max_brightness; current_brightness++) {
        analogWrite(11, current_brightness);
        delay(10);
    }

    for (int current_brightness = max_brightness; current_brightness > 0; current_brightness--) {
        analogWrite(11, current_brightness);
        delay(10);
    }
}