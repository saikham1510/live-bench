// Wi-Fi, clock (NTP) and MQTT for Live Bench.
#pragma once

#include <stddef.h>

constexpr char DEVICE_ID[] = "bench-01";

// Call once from setup(). Starts Wi-Fi in the background; doesn't wait.
void connectionBegin();

// Call on every loop(). Keeps Wi-Fi and MQTT connected; never blocks for 
// long, except while connecting to the broker (about 2 s at most).
void connectionLoop();

// Publishes one telemetry JSON with QoS 1. Returns true only when the broker
// confirmed it (PUBACK). Returns false at once if there's no broker.
bool publishTelemetry(const char* json);

// True once NTP has set the clock.
bool clockIsSet();

// Writes the current UTC time, e.g. "2026-11-29T14:05:00Z" (needs 21 bytes).
void utcTimestamp(char* out, size_t outSize);

// Wi-Fi signal strength in dBm (0 when not connected).
int wifiRssi();