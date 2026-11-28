// Live Bench firmware, read sensors and print them over serial

#include <Arduino.h>
#include <DHT.h>

// --- Pins (GPIO numbers) ---
constexpr uint8_t DHT_PIN = 26; // DHT22 "out"

// --- Timing ---
// 5 s for quicker testing, Real device reports every 60 s.
constexpr uint32_t REPORT_INTERVAL_MS = 5000;

DHT dht(DHT_PIN, DHT22);

uint32_t lastReportMs = 0;

// Temperature in Celsius, or NAN if read failed
float readTemperature() {
    return dht.readTemperature();
}

void report() {
    float temperature = readTemperature();

    Serial.printf("[%6lus] ", millis() / 1000);
    if(isnan(temperature)) {
        Serial.print("temp=null");
    } else {
        Serial.printf("temp=%.1f C", temperature);
    } 
    Serial.println();
}

void setup() {
    Serial.begin(115200);
    dht.begin();
    delay(2000); // DHT22 needs time after power-up
    Serial.println();
    Serial.println("Live Bench: Hello from ESP32");
}

void loop() {
    uint32_t now = millis();
    if (now - lastReportMs >= REPORT_INTERVAL_MS) {
        lastReportMs = now;
        report();
    }
}