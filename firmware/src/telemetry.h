// Builds the telemetry JSON sent to devices/<id>/telemetry.
// Shape: follows docs/api-contract.md, "MQTT payloads".
#pragma once

#include <stddef.h>
#include <stdint.h>

struct Reading {
    const char* deviceId;   // "bench-01"
    const char* timestamp;  // "2026-11-29T14:05:00Z", or nullptr if the clock isn't set yet
    float temperature;      // degrees C, or NAN if the DHT22 read failed
    int lightLevel;         // 0-100
    bool presenceKnown;     // false while the PIR is still warming up
    bool presence;          // PIR fired since the last report
    int rssi;               // Wi-Fi signal in dBm
    uint32_t uptimeS;       // seconds since power-up
};

// Writes the JSON into out (with a '\0' at the end).
// Returns its length, or 0 if out is too small.
size_t buildTelemetry(const Reading& r, char* out, size_t outSize);