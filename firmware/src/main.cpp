// Live Bench firmware, read sensors and print them over serial

#include <Arduino.h>
#include <DHT.h>

// --- Pins (GPIO numbers) ---
constexpr uint8_t LED_PIN = 2;   // blue on-board LED
constexpr uint8_t DHT_PIN = 26;  // DHT22 "out"
constexpr uint8_t PIR_PIN = 27;  // HC-SR501 OUT
constexpr uint8_t LDR_PIN = 34;  // LDR divider midpoint. 

// --- Timing ---
// 5 s for quicker testing, Real device reports every 60 s.
constexpr uint32_t REPORT_INTERVAL_MS = 5000;

// --- LDR calibration ---
constexpr int LDR_DARK_RAW = 125;
constexpr int LDR_BRIGHT_RAW = 3920;

DHT dht(DHT_PIN, DHT22);

uint32_t lastReportMs = 0;
bool presenceSeen = false;

// Temperature in Celsius, or NAN if read failed
float readTemperature() {
    return dht.readTemperature();
}

// Average 16 ADC samples
int readLightRaw() {
    uint32_t sum = 0;
    for (int i = 0; i < 16; i++) {
        sum += analogRead(LDR_PIN);
    }
    return sum / 16;
}

// Turn raw value into 0-100 scale.
int toLightLevel(int raw) {
    int level = map(raw, LDR_DARK_RAW, LDR_BRIGHT_RAW, 0, 100);
    return constrain(level, 0, 100);
}

void report() {
    float temperature = readTemperature();
    int lightRaw = readLightRaw();

    Serial.printf("[%6lus] ", millis() / 1000);
    if(isnan(temperature)) {
        Serial.print("temp=null");
    } else {
        Serial.printf("temp=%.1f C", temperature);
    } 
    Serial.printf("  light=%d %% (raw %d)", toLightLevel(lightRaw), lightRaw);
    Serial.printf(" presence=%s\n:", presenceSeen ? "true" : "false");
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    pinMode(PIR_PIN, INPUT);
    dht.begin();
    delay(2000); // DHT22 needs time after power-up
    Serial.println();
    Serial.println("Live Bench: Hello from ESP32");
}

void loop() {
    bool pirHigh = digitalRead(PIR_PIN) == HIGH;
    digitalWrite(LED_PIN, pirHigh ? HIGH : LOW);
    if (pirHigh) {
        presenceSeen = true;
    }

    uint32_t now = millis();
    if (now - lastReportMs >= REPORT_INTERVAL_MS) {
        lastReportMs = now;
        report();
        presenceSeen = false; // start a fresh window
    }
}