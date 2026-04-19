#include <Arduino.h>

#define LED_Blue_Pin 36
#define LED_Red_Pin 35
#define BUTTON_Pin 0  // BOOT button

/*
 * STATE_X_BASE should be greater then the last case of X-1 state
*/

#define STATE_1_BASE 0
#define STATE_1_DELAY 1

#define STATE_2_BASE 3
#define STATE_2_DELAY 2

int16_t state = STATE_1_BASE;
int16_t button = 0;
int16_t delayed = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_Blue_Pin, OUTPUT);
  pinMode(LED_Red_Pin, OUTPUT);

  pinMode(BUTTON_Pin, INPUT_PULLUP);
}

void loop() {
  // Button
  if (digitalRead(BUTTON_Pin) == LOW) {
    button++;
  } else if (button > 0) button = 0;

  // Short press
  if (button == 1) {
    Serial.println("SHORT press detected\n");

    if (state < 3) {
      state = STATE_2_BASE;
    } else {
      state = STATE_1_BASE;
    }
  }

  // Long press
  if (button >= 40) {
    Serial.println("LONG press continue\n");
    delayed = -50;
    digitalWrite(LED_Blue_Pin, HIGH);
    digitalWrite(LED_Red_Pin, HIGH);
  }

  // Timer
  delay(50);
  delayed += 50;

  // LED bliming logic
  if (delayed >= 250) {
    delayed = 0;
    state++;
    Serial.printf("state: %i\n", state);

    switch (state) {
      case STATE_1_BASE + STATE_1_DELAY:
        digitalWrite(LED_Blue_Pin, HIGH);
        digitalWrite(LED_Red_Pin, LOW);

        Serial.printf("CASE: %i\n", STATE_1_BASE + STATE_1_DELAY);
        break;

      case STATE_1_BASE + 2*STATE_1_DELAY:
        digitalWrite(LED_Blue_Pin, LOW);
        digitalWrite(LED_Red_Pin, HIGH);
        state = STATE_1_BASE;

        Serial.printf("CASE: %i\n", STATE_1_BASE + 2*STATE_1_DELAY);
        Serial.println("State cases done.\n");
        break;

      case STATE_2_BASE + STATE_2_DELAY:
        digitalWrite(LED_Blue_Pin, LOW);
        digitalWrite(LED_Red_Pin, LOW);

        Serial.printf("CASE: %i\n", STATE_2_BASE + STATE_2_DELAY);
        break;

      case STATE_2_BASE + 2*STATE_2_DELAY:
        digitalWrite(LED_Blue_Pin, HIGH);
        digitalWrite(LED_Red_Pin, HIGH);
        state = STATE_2_BASE;

        Serial.printf("CASE: %i\n", STATE_2_BASE + 2*STATE_2_DELAY);
        Serial.println("State cases done.\n");
        break;

      default:
        //Serial.println("Switch default.");
        delay(1);
    }
  }
}
