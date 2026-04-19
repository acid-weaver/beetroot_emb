#include <Arduino.h>

#define BUTTON_PIN 47

volatile uint32_t bounce_peaks = 0;   // Total raw triggers (the noise)
volatile uint32_t clean_count = 0;    // The actual number of presses
volatile unsigned long last_trigger = 0;
const unsigned long debounce_threshold = 50; // ms

void reaction_button() {
    unsigned long now = millis();
    bounce_peaks++; // Increment every single time the hardware triggers

    // If the time since the last trigger is greater than our threshold,
    // we assume this is a brand new intentional press.
    if (now - last_trigger > debounce_threshold) {
        clean_count++;
    }
    
    last_trigger = now;
}

void setup() {
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    // Use CHANGE to see both the press and the release bounces
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), reaction_button, CHANGE);
}

void loop() {
    static uint32_t last_clean = 0;
    static uint32_t last_peaks = 0;

    // Only print when things have settled for at least 100ms
    if (millis() - last_trigger > 100 && bounce_peaks != last_peaks) {
        Serial.println("--- Button Event Detected ---");
        Serial.print("Raw Hardware Triggers (Bounces): ");
        Serial.println(bounce_peaks - last_peaks);
        
        Serial.print("Total Stable Presses: ");
        Serial.println(clean_count);
        
        last_peaks = bounce_peaks;
        last_clean = clean_count;
        Serial.println("-----------------------------\n");
    }
}
