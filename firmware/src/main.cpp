// Live Bench firmware, read sensors and print them over serial

#include <Arduino.h>

constexpr uint8_t LED_PIN = 2; // on-board LED

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    delay(500);
    Serial.println();
    Serial.println("Live Bench: Hello from ESP32");
}

void loop() {
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
    delay(500);
    Serial.printf("alive for %lu s\n", millis() / 1000);
}