# Live Bench

An ESP32 in a living room publishes temperature, light and presence over MQTT; a FastAPI backend stores it; a Next.js site shows it live.

That Next.js site is also my portfolio: [saikham.vercel.app](https://saikham.vercel.app)

## Status

| Tier      | State                                    |
|-----------|------------------------------------------|
| Web       | Deployed on Vercel, running on mock data |
| Firmware  | Reads DHT22, LDR and PIR over serial     |
| Backend   | Local MQTT broker + fake device          |

## Repository layout

| Folder      | What's in it                                                    |
|-------------|-----------------------------------------------------------------|
| `web/`      | Next.js (App Router, TypeScript) portfolio site and live widget |
| `firmware/` | ESP32 code (PlatformIO, C++)                                    |
| `backend/`  | FastAPI, MQTT subscriber, TimescaleDB                           |
| `docs/`     | [API contract](docs/api-contract.md) shared by all three tiers  |
| `infra/`    | Config for local services started by `compose.yaml` (Mosquitto) |

Design decisions and their reasons: [DECISIONS.md](DECISIONS.md)

## Run the website locally

```bash
cd web
cp .env.example .env.local
pnpm install
pnpm dev
```

Then open [http://localhost:3000](http://localhost:3000) in the browser.

## Run the MQTT broker and fake device locally

Needs Docker Desktop and Python 3.10+.

The broker asks every client for a username and password. Set them up once:

```bash
cp backend/.env.example backend/.env    # gitignored
# Put a password for each user into backend/.env, from: openssl rand -hex 16
set -a; source backend/.env; set +a     # load them into this terminal

# Write the broker's password file (hashed, gitignored)
docker compose run --rm -T -e MQTT_DEVICE_PASSWORD mosquitto \
 sh -c 'mosquitto_passwd -c -b - bench-01 "$MQTT_DEVICE_PASSWORD"' > infra/mosquitto/passwd
docker compose run --rm -T -e MQTT_BACKEND_PASSWORD mosquitto \
 sh -c 'mosquitto_passwd -c -b - backend "$MQTT_BACKEND_PASSWORD"' >> infra/mosquitto/passwd

```

| User | May | Used by |
|---|---|---|
| `bench-01` | write `devices/bench-01/telemetry` and `devices/bench-01/status` | the ESP32 and the fake device |
| `backend` | read `devices/+/telemetry` and `devices/+/status` | watching, and the backend later |


Start the broker and the fake device:

```bash
docker compose up -d                 # from the repo root: starts Mosquitto on 127.0.0.1:1883

cd backend
python -m venv .venv
source .venv/Scripts/activate        # Git Bash on Windows (macOS/Linux: .venv/bin/activate)
pip install -r requirements-dev.txt
python -m pytest                     # the fake device's payloads match the API contract
python tools/fake_device.py --interval 5
```

Watch the messages in a second terminal (load `backend/.env` there too):

```bash
docker compose exec mosquitto mosquitto_sub -u backend -P "$MQTT_BACKEND_PASSWORD" -t 'devices/#' -v 
```

The broker listens on every network interface so the ESP32 can reach it over Wi-Fi. Allow TCP port 1883 in the computer's firewall for private networks only.

## Build the firmware

See [firmware/README.md](firmware/README.md) for wiring, Wi-Fi and broker settings, upload steps and light calibration.