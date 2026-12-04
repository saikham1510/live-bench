# Firmware

ESP32 firmware for Live Bench. It reads temperature (DHT22), light (LDR) and room presence (PIR) and publishes one JSON reading a minute over Wi-Fi to an MQTT broker, in the shape set by the [API contract](../docs/api-contract.md) ("MQTT payloads")

Serial output at 115200 baud:

```
Wi-Fi: connected, IP 192.168.43.57, RSSI -58 dBm
MQTT: connecting to 192.168.43.12:1883 ... connected
Clock: NTP synced, 2026-11-29T14:04:03Z
[   120s] temp=29.4 C  light=63 % (raw 2520)  presence=true  rssi=-58  -> sent
    {"device_id":"bench-01","timestamp":"2026-11-29T14:06:00Z","temperature":29.4,"light_level":63,"presence":true,"rssi":-58,"uptime_s":120}
```

## What it publishes

| Topic | QoS | Retained | Payload |
|---|---|---|---|
| `devices/bench-01/telemetry` | 1 | no | One JSON reading every 60 s |
| `devices/bench-01/status` | 1 | yes | `online` after every connect; `offline` as the last will |

- `timestamp` is UTC from NTP. It's left out until the clock has been set; the backend then uses its own receive time.
- `temperature` is `null` when the DHT22 read fails. `presence` is `null` for the first minute after power-up, while the PIR warms up.
- `light_level` is 0–100 %. The raw ADC value only appears on serial, for calibration.
- If Wi-Fi or the broker is down, the reading isn't sent (serial shows `-> NOT sent`) and the board retries the broker every 5 s. Storing readings for later isn't built yet.


## Hardware

- 38-pin ESP32 DevKit (classic ESP32, USB-C, CP2102 USB-serial chip)
- DHT22 temperature module
- HC-SR501 PIR motion sensor
- GL5528 LDR with a 10 kΩ resistor
- 470 µF electrolytic capacitor

## Wi-Fi and broker settings
Copy `include/secrets.example.h` to `include/secrets.h` and fill in the Wi-Fi network, the broker's IP address and the MQTT login. `secrets.h` is gitignored; the build stops with an error if it's missing.

The ESP32 only has a 2.4 GHz radio, so the Wi-Fi network (e.g. a phone hotspot) must offer 2.4 GHz.


## Build and upload

Uses [PlatformIO](https://platformio.org): env `esp32dev`, platform `espressif32` 8.0.0 (Arduino-ESP32 core 3.3.12). Library versions are pinned in `platformio.ini`.

| Environment | Reports every | Use |
|---|---|---|
| `esp32dev` (default) | 60 s | Normal firmware |
| `esp32dev_fast` | 5 s | Bench testing |

From this folder:

```bash
pio run                              # build
pio run -e esp32dev -t upload        # upload over USB
pio run -e esp32dev_fast -t upload   # or the 5 s version
pio device monitor                   # serial output at 115200 baud
```

Or open this folder in VS Code with the PlatformIO IDE extension and use its Build, Upload and Serial Monitor buttons.

On this board the automatic switch into upload mode is unreliable: if an upload stops at `Connecting...`, hold the **BOOT** button until writing starts.

## If it doesn't connect

While Wi-Fi is down, serial prints a status line every 10 s, e.g. `Wi-Fi: not connected (1: network not found)`. A failed broker connection prints one line, e.g. `MQTT: connecting to <ip-address>:<port-number> ... failed: bad username or password (-10/5), retry in 5 s`.

| Reason | Check |
|---|---|
| `network not found` | `WIFI_SSID` matches the network name exactly. The network must offer 2.4 GHz (on an iPhone hotspot, turn on Maximise Compatibility) |
| `connect failed` | `WIFI_PASS` |
| `broker unreachable` | The broker is running; `MQTT_HOST` is still its IP address; the broker's firewall allows TCP 1883 |
| `bad username or password` | `MQTT_USER` and `MQTT_PASS` match a user in the broker's password file |
| `buffer too small` | A very long password: raise the size in `MQTTClient mqtt(...)` in `src/connection.cpp` |
| `no reply from broker` | Something answered on port but didn't speak MQTT; check `MQTT_HOST` and `MQTT_PORT` |


## Code layout
| File | What it does |
|---|---|
| `src/main.cpp` | Reads the sensors, keeps the report schedule |
| `src/telemetry.cpp` | Builds the JSON (no hardware calls) |
| `src/connection.cpp` | Wi-Fi, NTP clock, MQTT connect / reconnect / publish |
| `include/secrets.example.h` | Template for the gitignored `secrets.h` |

## Wiring

| Part | Pin | Connects to | Note |
|---|---|---|---|
| ESP32 | `3V3` / `GND` | 3.3 V rail / GND rail | Feeds both rails |
| DHT22 module | `+` | 3.3 V rail | |
| | `out` | `G26` (GPIO 26) | Module has its own pull-up resistor |
| | `−` | GND rail | |
| HC-SR501 PIR | `VCC` | `V5` pin | Needs 4.5 V or more; never on the 3.3 V rail |
| | `OUT` | `G27` (GPIO 27) | 3.3 V output, safe for the ESP32 |
| | `GND` | GND rail | |
| LDR (GL5528) | one leg | 3.3 V rail | Voltage divider with the 10 kΩ resistor |
| | other leg | `G34` (GPIO 34) | ADC1 pin, so it still reads with Wi-Fi on |
| 10 kΩ resistor | | `G34` → GND rail | |
| 470 µF capacitor | `+` / `−` | 3.3 V rail / GND rail | Smooths the supply during Wi-Fi bursts |

The 38-pin board is too wide for one breadboard, so it spans two. Every pin in use is on the same side of the board, so all wiring stays on one breadboard. The DHT22 sits at the far end, away from the ESP32, which warms up when Wi-Fi is on.

### PIR settings

Trigger jumper on **H** (repeat trigger), time delay at minimum, sensitivity about halfway. Allow about a minute after power-up before trusting the output.

## Light calibration

`light` maps the raw ADC reading (0–4095) to 0–100 % between two measured points. To recalibrate, read `raw` from the serial output with the LDR covered by something opaque (dark) and under a phone torch about 10 cm away (bright), then update the two constants below.

## Settings 

In `src/main.cpp`

| Constant | Value | Meaning |
|---|---|---|
| `REPORT_INTERVAL_MS` | `60000` (`5000` in `esp32dev_fast`) | Time between readings|
| `PIR_WARMUP_MS` | `60000` | Presence is `null` for report windows that start before this |
| `LDR_DARK_RAW` | `125` | Raw reading taken as 0 % light |
| `LDR_BRIGHT_RAW` | `3920` | Raw reading taken as 100 % light |

In `src/connection.cpp`

| Constant | Value | Meaning |
|---|---|---|
| `KEEPALIVE_S` | `15` | The broker marks the board offline about 25 s after it goes silent |
| `MQTT_RETRY_MS` | `5000` | Time between broker connection attempts |
| `TCP_TIMEOUT_MS` | `2000` | Longest wait for an unreachable broker |
