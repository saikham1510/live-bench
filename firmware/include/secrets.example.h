#pragma once

#include <stdint.h>

// Phone hotspot. Must be 2.4 GHz: the ESP32 has no 5 GHz radio.
constexpr char WIFI_SSID[] = "hotspot-name";
constexpr char WIFI_PASS[] = "hotspot-password";

// MQTT broker
constexpr char MQTT_HOST[] = "192.168.0.100";
constexpr uint16_t MQTT_PORT = 1883;
constexpr char MQTT_USER[] = "bench-01";
constexpr char MQTT_PASS[] = "bench-01-password";