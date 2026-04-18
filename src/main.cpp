#include <Arduino.h>

#define LED_Blue_Pin 36
#define LED_Red_Pin 35

void setup() {
  pinMode(LED_Blue_Pin, OUTPUT);
  pinMode(LED_Red_Pin, OUTPUT);
}

void loop() {
  digitalWrite(LED_Blue_Pin, HIGH);
  digitalWrite(LED_Red_Pin, LOW);

  delay(250);

  digitalWrite(LED_Blue_Pin, LOW);
  digitalWrite(LED_Red_Pin, HIGH);

  delay(250);
}
