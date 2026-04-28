#include <Arduino.h>

#define LED_1_PIN 4
#define LED_2_PIN 5
#define LED_3_PIN 7

#define GREEN 0
#define GREEN_BLINK 1
#define YELLOW 2
#define RED 3
#define RED_YELLOW 4

uint32_t state_triggered = 0;
uint32_t state = 0;
uint32_t state_len[5] = {4000, 800, 800, 4000, 400};

uint32_t blink_state = 0;
uint32_t last_blinked = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);
    pinMode(LED_1_PIN, OUTPUT);
    pinMode(LED_2_PIN, OUTPUT);
    pinMode(LED_3_PIN, OUTPUT);
}

void loop() {
    if (millis() - state_triggered > state_len[state]) {
        state_triggered = millis();
        state++;
        blink_state = 0;
        last_blinked = 0;
    }

    switch (state) {
        case GREEN:
            digitalWrite(LED_1_PIN, HIGH);
            digitalWrite(LED_2_PIN, LOW);
            digitalWrite(LED_3_PIN, LOW);
            break;
        case GREEN_BLINK:
            if (millis() - last_blinked > 200) {
                digitalWrite(LED_1_PIN, blink_state);
                blink_state = ! blink_state;
                last_blinked = millis();
            }
            digitalWrite(LED_2_PIN, LOW);
            digitalWrite(LED_3_PIN, LOW);
            break;
        case YELLOW:
            digitalWrite(LED_1_PIN, LOW);
            digitalWrite(LED_2_PIN, HIGH);
            digitalWrite(LED_3_PIN, LOW);
            break;
        case RED:
            digitalWrite(LED_1_PIN, LOW);
            digitalWrite(LED_2_PIN, LOW);
            digitalWrite(LED_3_PIN, HIGH);
            break;
        case RED_YELLOW:
            digitalWrite(LED_1_PIN, LOW);
            digitalWrite(LED_2_PIN, HIGH);
            digitalWrite(LED_3_PIN, HIGH);
            break;
        default:
            state = 0;
            state_triggered = millis();
    }
}
