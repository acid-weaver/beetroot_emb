#include <Arduino.h>

#define LED_1_PIN 1
#define LED_2_PIN 2
#define LED_3_PIN 4

uint32_t last_triggered[3] = {0};
uint32_t led_states[3] = {0};
uint32_t current = millis();

void setup() {
    Serial.begin(115200);
    delay(1000);
    pinMode(LED_1_PIN, OUTPUT);
    pinMode(LED_2_PIN, OUTPUT);
    pinMode(LED_3_PIN, OUTPUT);
}

void loop() {
    current = millis();

    if (current - last_triggered[0] > 200) {
        last_triggered[0] = current;
        digitalWrite(LED_1_PIN, ! led_states[0]);
        led_states[0] = ! led_states[0];
    }

    if (current - last_triggered[1] > 500) {
        last_triggered[1] = current;
        digitalWrite(LED_2_PIN, ! led_states[1]);
        led_states[1] = ! led_states[1];
    }

    if (current - last_triggered[2] > 1000) {
        last_triggered[2] = current;
        digitalWrite(LED_3_PIN, ! led_states[2]);
        led_states[2] = ! led_states[2];
    }
}
