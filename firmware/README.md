# Firmware

ESP32 firmware for Live Bench. It reads temperature (DHT22), light (LDR) and room presence (PIR), and for now prints one line per reading over USB serial. Wi-Fi and MQTT publishing come next.

```
[    10s] temp=29.4 C  light=63 % (raw 2520)  presence=true
```

## Hardware

- 38-pin ESP32 DevKit (classic ESP32, USB-C, CP2102 USB-serial chip)
- DHT22 temperature module
- HC-SR501 PIR motion sensor
- GL5528 LDR with a 10 kΩ resistor
- 470 µF electrolytic capacitor

## Build and upload

Uses [PlatformIO](https://platformio.org): env `esp32dev`, platform `espressif32` 8.0.0 (Arduino-ESP32 core 3.3.12). Library versions are pinned in `platformio.ini`.

From this folder:

```bash
pio run                  # build
pio run -t upload        # upload over USB
pio device monitor       # serial output at 115200 baud
```

Or open this folder in VS Code with the PlatformIO IDE extension and use its Build, Upload and Serial Monitor buttons.

On this board the automatic switch into upload mode is unreliable: if an upload stops at `Connecting...`, hold the **BOOT** button until writing starts.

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

## Settings in `src/main.cpp`

| Constant | Value | Meaning |
|---|---|---|
| `REPORT_INTERVAL_MS` | `5000` | Time between readings; becomes 60 s once readings go to MQTT |
| `LDR_DARK_RAW` | `125` | Raw reading taken as 0 % light |
| `LDR_BRIGHT_RAW` | `3920` | Raw reading taken as 100 % light |