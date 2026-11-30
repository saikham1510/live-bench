#include "telemetry.h"

#include <ArduinoJson.h>
#include <math.h>

size_t buildTelemetry(const Reading& r, char* out, size_t outSize) {
    JsonDocument doc;

    doc["device_id"] = r.deviceId;

    // Left out until NTP has set the clock; the backend then uses its own time.
    if (r.timestamp != nullptr) {
        doc["timestamp"] = r.timestamp;
    }

    // Failed read is null, never 0. Round as double.
    if (isnan(r.temperature)) {
        doc["temperature"] = nullptr;
    } else {
        doc["temperature"] = round(r.temperature * 10.0) / 10.0;
    }

    doc["light_level"] = r.lightLevel;

    if (r.presenceKnown) {
        doc["presence"] = r.presence;
    } else {
        doc["presence"] = nullptr;
    }

    doc["rssi"] = r.rssi;
    doc["uptime_s"] = r.uptimeS;

    if (measureJson(doc) >= outSize) {
        return 0;
    }
    return serializeJson(doc, out, outSize);
}