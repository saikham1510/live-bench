// Live Bench firmware, read sensors and print them over serial

#include <Arduino.h>
#include <DHT.h>
#include <esp_timer.h>

#include "connection.h"
#include "telemetry.h"

// --- Pins (GPIO numbers) ---
constexpr uint8_t LED_PIN = 2;   // blue on-board LED
constexpr uint8_t DHT_PIN = 26;  // DHT22 "out"
constexpr uint8_t PIR_PIN = 27;  // HC-SR501 OUT
constexpr uint8_t LDR_PIN = 34;  // LDR divider midpoint. 

// --- Timing ---
#ifdef LIVE_BENCH_FAST
constexpr uint32_t REPORT_INTERVAL_MS = 5000; // evn esp32dev_fast: bench testing
#else
constexpr uint32_t REPORT_INTERVAL_MS = 60000; // the contract's 60 s
#endif
constexpr uint32_t PIR_WARMUP_MS = 60000; // HC-SR501 warm-up after power-up

// --- LDR calibration ---
constexpr int LDR_DARK_RAW = 125;
constexpr int LDR_BRIGHT_RAW = 3920;

DHT dht(DHT_PIN, DHT22);

uint32_t lastReportMs = 0;
bool presenceSeen = false;
bool pirWarm = false;            // true once the warm-up is over
bool windowStartedWarm = false;  // PIR was warm when this report window began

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

// Seconds since power-up. 64-bit esp_timer, no 49.7-day wrap like millis().
uint32_t uptimeSeconds() {
    return (uint32_t)(esp_timer_get_time() / 1000000);
}

void report() {
    int lightRaw = readLightRaw();

    char timestamp[21];  // "2026-11-29T14:05:00Z" + '\0'
    bool clockSet = clockIsSet();
    if (clockSet) {
        utcTimestamp(timestamp, sizeof timestamp);
    }

    Reading r;
    r.deviceId = DEVICE_ID;
    r.timestamp = clockSet ? timestamp : nullptr;
    r.temperature = readTemperature();
    r.lightLevel = toLightLevel(lightRaw);
    r.presenceKnown = windowStartedWarm;
    r.presence = presenceSeen;
    r.rssi = wifiRssi();
    r.uptimeS = uptimeSeconds();

    char json[256];
    size_t length = buildTelemetry(r, json, sizeof json);
    bool sent = length > 0 && publishTelemetry(json);

    // Readable line (raw LDR for calibration only), then the JSON as sent.
    Serial.printf("[%6lus] ", (unsigned long)r.uptimeS);
    if (isnan(r.temperature)) {
        Serial.print("temp=null");
    } else {
        Serial.printf("temp=%.1f C", r.temperature);
    }
    Serial.printf("  light=%d %% (raw %d)", r.lightLevel, lightRaw);
    Serial.printf("  presence=%s", !r.presenceKnown ? "null" : (r.presence ? "true" : "false"));
    Serial.printf("  rssi=%d", r.rssi);
    Serial.println(sent ? "  -> sent" : "  -> NOT sent");
    Serial.printf("          %s\n", length > 0 ? json : "(JSON too big for the buffer)");
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    pinMode(PIR_PIN, INPUT);
    dht.begin();
    Serial.println();
    Serial.println("Live Bench: Hello from ESP32");
    connectionBegin(); // Wi-Fi joins during the delay
    delay(2000);      // DHT22 needs time after power-up
}

void loop() {
    connectionLoop();

    if (!pirWarm && millis() >= PIR_WARMUP_MS) {
        pirWarm = true;
        Serial.println("PIR: warmed up");
    }

    bool pirHigh = digitalRead(PIR_PIN) == HIGH;
    digitalWrite(LED_PIN, pirHigh ? HIGH : LOW);
    if (pirHigh) {
        presenceSeen = true;
    }

    uint32_t now = millis();
    if (now - lastReportMs >= REPORT_INTERVAL_MS) {
        lastReportMs = now;
        report();
        presenceSeen = false;          // start a fresh window
        windowStartedWarm = pirWarm;   // windows starting in warm-up report null
    }
}