#include "connection.h"

#include <Arduino.h>
#include <MQTT.h>
#include <WiFi.h>
#include <time.h>

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Missing include/secrets.h"
#endif

namespace {
    // --- Settings ---

    constexpr uint16_t KEEPALIVE_S = 15; // broker marks offline ~25s after a silent drop
    constexpr uint32_t MQTT_RETRY_MS = 5000; // wait between broker connection attempts
    constexpr uint32_t WIFI_REPORT_MS = 10000; // log the Wi-Fi status this often while not connected
    constexpr uint32_t TCP_TIMEOUT_MS = 2000; // give up on an unreachable broker after 2 s
    constexpr int MQTT_TIMEOUT_MS = 2000; // wait for CONNACK / PUBACK
    constexpr time_t CLOCK_VALID_AFTER = 1767225600;  // 2026-01-01 00:00 UTC
    constexpr char NTP_1[] = "sg.pool.ntp.org";
    constexpr char NTP_2[] = "pool.ntp.org";
    constexpr char NTP_3[] = "time.google.com";

    char telemetryTopic[48];
    char statusTopic[48];

    WiFiClient net;
    // Buffer must hold the whole CONNECT packet (id, will, username, password).
    MQTTClient mqtt(256);

    bool wifiWasUp = false;
    bool mqttWasUp = false;
    bool ntpStarted = false;
    bool clockWasSet = false;
    uint32_t lastMqttAttemptMs = 0;
    uint32_t lastWifiReportMs = 0;

    // Wi-Fi status for serial log.
    const char* wifiStatusText(wl_status_t status) {
        switch (status)
        {
        case WL_NO_SSID_AVAIL:
            return "network not found";
        
        case WL_CONNECT_FAILED:
            return "connect failed";
        case WL_CONNECTION_LOST:
            return "connection lost";
        default:
            return "still trying";
        }
    }

    // Short reason for a failed connect, for the serial log.
    const char* failureReason() {
        switch (mqtt.lastError()) {
            case LWMQTT_NETWORK_FAILED_CONNECT:
                return "broker unreachable";
            case LWMQTT_CONNECTION_DENIED:
                if (mqtt.returnCode() == LWMQTT_BAD_USERNAME_OR_PASSWORD || mqtt.returnCode() == LWMQTT_NOT_AUTHORIZED) {
                    return "bad username or password";
                } 
                return "refused by broker";
            case LWMQTT_BUFFER_TOO_SHORT:
                return "buffer too small";
            case LWMQTT_NETWORK_TIMEOUT:
            case LWMQTT_NETWORK_FAILED_READ:
            case LWMQTT_MISSING_OR_WRONG_PACKET:
                return "no reply from broker";
            default:
                return "error";
        }
    }

    void connectMqtt() {
        Serial.printf("MQTT: connecting to %s:%u ... ", MQTT_HOST, (unsigned)MQTT_PORT);

        // Blocks until CONNACK or timeout.
        if (!mqtt.connect(DEVICE_ID, MQTT_USER, MQTT_PASS)) {
            Serial.printf("failed: %s (%d%d), retry in %lu s\n", failureReason(), (int)mqtt.lastError(), (int)mqtt.returnCode(), 
            (unsigned long)(MQTT_RETRY_MS / 1000));

            return;
        }

        // Retained. Replaces the will's "offline" after a reconnect.
        bool ok = mqtt.publish(statusTopic, "online", true, 1);
        Serial.println(ok ? "connected": "connected, but 'online' not confirmed");
    }
}


void connectionBegin() {
    snprintf(telemetryTopic, sizeof telemetryTopic, "devices/%s/telemetry", DEVICE_ID);
    snprintf(statusTopic, sizeof statusTopic, "devices/%s/status", DEVICE_ID);

    WiFi.mode(WIFI_STA);
    WiFi.setHostname(DEVICE_ID);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.printf("Wi-Fi: joining \"%s\" ...\n", WIFI_SSID);

    net.setConnectionTimeout(TCP_TIMEOUT_MS);
    mqtt.begin(MQTT_HOST, MQTT_PORT, net);
    mqtt.setKeepAlive(KEEPALIVE_S);
    mqtt.setCleanSession(true);
    mqtt.setTimeout(MQTT_TIMEOUT_MS);

    // Last will
    mqtt.setWill(statusTopic, "offline", true, 1);

    lastMqttAttemptMs = millis() - MQTT_RETRY_MS; // first attempt straight away
}

void connectionLoop() {
    // -- Wi-Fi (reconnects by itself; only log changes) ---
    wl_status_t wifiStatus = WiFi.status();
    bool wifiUp = WiFi.status() == WL_CONNECTED;
    if (wifiUp != wifiWasUp) {
        wifiWasUp = wifiUp;
        if (wifiUp) {
            Serial.printf("Wi-Fi: connected, IP %s, RSSI %d dBm\n", 
                WiFi.localIP().toString().c_str(), (int)WiFi.RSSI());
            if (!ntpStarted) {
                configTime(0, 0, NTP_1, NTP_2, NTP_3); // UTC
                ntpStarted = true;
            }
        } else {
            Serial.println("Wi-Fi: disconnected");
            // Drop dead socket without DISCONNECT, so broker still sends the will.
            net.stop();
            if (mqttWasUp) {
                mqttWasUp = false;
                Serial.println("MQTT: disconnected");
            }
        }
    }

    // --- Clock ---
    if (!clockWasSet && clockIsSet()) {
        clockWasSet = true;
        char now[21];
        utcTimestamp(now, sizeof now);
        Serial.printf("Clock: NTP synced, %s\n", now);
    }

    if (!wifiUp) {
        if (millis() - lastWifiReportMs >= WIFI_REPORT_MS) {
            lastWifiReportMs = millis();
            Serial.printf("Wi-Fi: not connected (%d: %s)\n", (int)wifiStatus, wifiStatusText(wifiStatus));
        }
        return;
    }

    // --- MQTT ---
    if (mqtt.connected()) {
        mqtt.loop(); // keepalive pings + broker replies
        return;
    }
    if (mqttWasUp) {
        mqttWasUp = false;
        Serial.println("MQTT: disconnected");
    }
    if (millis() - lastMqttAttemptMs >= MQTT_RETRY_MS) {
        lastMqttAttemptMs = millis();
        connectMqtt();
        mqttWasUp = mqtt.connected();
    }
}

bool publishTelemetry(const char* json) {
    return mqtt.publish(telemetryTopic, json, false, 1);
}

bool clockIsSet() {
    return time(nullptr) >= CLOCK_VALID_AFTER;
}

void utcTimestamp(char* out, size_t outSize) {
    time_t now = time(nullptr);
    struct tm utc;
    gmtime_r(&now, &utc);
    strftime(out, outSize, "%Y-%m-%dT%H:%M:%SZ", &utc);
}

int wifiRssi() {
    return WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0;
}