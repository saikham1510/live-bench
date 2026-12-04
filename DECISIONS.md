# Why Next.js and Tailwind for Front-end

## Lighting Fast Performance
- Next.js handles server-side rendering (SSR) and static generation out of the box.
- Tailwind CSS is a utility-first CSS framework that allows for rapid styling without writing custom CSS.
- These technologies together ensure that the front-end is optimized for speed and performance, leading to better user experience and SEO.

## Developer Experience
- Next.js provides a great developer experience with features like hot reloading, API routes, and built-in routing.
- Tailwind CSS allows developers to style components directly in the markup, reducing context switching and improving productivity.
- The combination of Next.js and Tailwind CSS leads to a more efficient development process, allowing developers to focus on building features rather than dealing with complex configurations.

## Rendering Strategy (Oct 2026)
- Pages (home, case studies, 404) are static server components. Content changes ship by redploying.
- Interactive pieces are small client components ("use client" as low in the tree as possible): WidgetDemo, TimeAgo, LiveWidgetContainer, CopyEmailButton.
- Live data is fetched in the browser, so pages stay static. Possible later: a server-side first reading with revalidate: 60 and a null fallback if the API is down at build time.
- API base URL comes from NEXT_PUBLIC_API_BASE_URL (public by design; it's called from the browser). Set it in Vercel before the first deploy.

## Hosting the website (Oct 2026)
- Vercel Hobby, project `saikham` -> https://saikham.vercel.app. Root Directory: `web`.
- Production deploys from `main`; every PR gets a preview deployment.
- `NEXT_PUBLIC_API_BASE_URL` = `https://api.saikham.invalid/v1` until the backend exists, so the widget fails cleanly instead of calling the visitor's localhost
- `/lab` ships to production: unlinked, noindex, labelled as mock data.
- Repo renamed `live-bench-project` → `live-bench` before anything linked to it.

## Styling foundations (Stage A · S1, Oct 2026)

- Tailwind v4, CSS-first: all tokens live in `web/app/globals.css`.
- Tokens are named by their job (canvas, surface, ink, muted, accent, line), not by colour, so dark mode only redefines values.
- The scaffold's dark-mode block was removed until we have a dark-mode design.
- Fonts: IBM Plex Sans (300–600) and IBM Plex Mono (400–500), self-hosted via next/font.
- Header: sticky; desktop nav from `lg` (1024px). Below that, a menu button (aria-expanded) opens a panel that closes on link tap and Esc. No focus trap: it's a panel, not a modal.
- `scroll-padding-top` keeps `/#section` targets clear of the sticky header.
- Name and links live in `web/content/site.ts`.
- Class names are always written in full (no `bg-${x}`)
- Deferred: underline "Work" as the current page on case-study pages.

## Home sections (Stage A · S2, Nov 2026)

- Interim hero: the bench photo with a caption saying live readings replace it in December. No fake numbers.
  In December the live widget swaps in for the `<figure>`; nothing else in the hero changes.
- On phones the hero buttons come before the photo (the wireframe's panel-first order was for live data).
- Signal path: one data list, shown as a `<details>` fold-out (closed) below `lg` and as four cards from `lg`.
- All home page copy lives in `web/content/home.ts`; components only do layout.
- Skills list only real skills I can do; tools get added once a project uses them.
- Contact ships without a form until the submit target is decided; email, copy button, LinkedIn, GitHub and resume cover it.
- About ships without a portrait until there's a real photo.
- Sections share `components/home/Section.tsx` (id, title, intro, tone) so spacing and headings match.

## Project cards (Stage A · S3, Nov 2026)

- The data decides the card: featured + shipped -> case-study card (whole card clickable via a stretched title link); featured + writeup-pending -> pending card with a write-up note; not featured -> compact card with optional links.
- Covers stay honest: Live Bench shows its real status and signal chain until the live feed exists (no fake readings); other featured cards show three factual lines until there's image.
- Project data stays in `web/content/projects.ts`; it moves to markdown only when long case studies are written.
- The home page shows at most 6 projects (3 featured + 3 compact). A /projects index comes only beyond that.
- Company work is described only briefly.
- Slugs are descriptive because they become URLs; rename only before a page exists.
- Data shape changes follow expand -> migrate -> contract, so every commit builds.
- External links open in the same tab.

## Case study page (Stage A · S4, Nov 2026)
- Case-study content lives in `web/content/case-studies.ts`, separate from card data in `projects.ts`. Sections are lists of typed blocks (text, rows, flow, decisions, code, stats, placeholder); the page picks a layout per block kind.
- One section list drives both the numbered headings and "On this page".
- "On this page": sticky list from `lg` with the current section highlighted (small client component); a closed `<details>` on phones.
- Header "Work" gets `aria-current="page"` on `/projects/*`, read from the pathname in small client components; the underline is styled from that attribute.
- The hero photo is labelled as a stand-in until I have my own board; the footer doesn't claim a running ESP32 yet.

## Live widget states (Stage A · S5, Nov 2026)
- Six states from the v2 wireframe: Loading, Live, Delayed, Offline, No readings yet, Can't connect; plus "one sensor failed" inside a state.
- One pure function, `getWidgetState(latest, failed, now)`, decides the stae; the widget only draws it. The clock is passed in, so /lab freezes time and shows every state.
- Delayed is frontend-only: online, but no reading for 2 x publish_interval_s before the backend's 180 s offline rule.
- Can't connect keeps the last good reading (dimmed) and retries every 60s; "Try again now" re-runs the request.
- Times always show in SGT (fixed time zone), so nothing jumps when the state changes. The chart slot is a labelled placeholder until /history exists.
- Not yet: SSE stream, 24 h chart, value-change highlight. The widget stays off the public pages until the device sends real data.
- The old Primer widget components were removed; lint is at 0 warnings.

## Accessibility and phone pass (Stage A · S6, Nov 2026)
- Checked with axe and Lighthouse (mobile) on a production build, before and after: axe now reports 0 issues on every page; Ligthouse accessibility score is 100.
- Links inside sentences are always underlined, not just colours.
- Tap targets are at least 44px high.
- Scrollable code blocks are keyboard-focusable.
- "Dimmed" widget values use grey text, nver opacity, so they pass colour contrast (4.5:1).
- The widget body is keyed by state, so changing state never moves old elements (CLS 0 on /lab).
- Widgets are named articles, not landmarks, so pages with several widgets don't repeat the same landmark.
- /lab stays noindexx; its SEO score and the console error from the not-yet-existing API are expected.

## Local broker and fake device (Stage C · C1, Nov 2026)
- Mosquitto 2.1.2 runs in Docker Compose (`compose.yaml` at the repo root). Firmware and backend share this one broker. TimescaleDB joins the same file in later stages.
- The image tag is pinned, so the broker doesn't change version under me.
- The port is published on 127.0.0.1 only, so anonymous access is safe for now. Before the ESP32 connects: passwords and per-device ACLs as in the contract, then open the port to the hotspot network.
- Retained messages live on a named Docker volume, so `devices/bench-01/status` survives a broker restart.
- The fake device lives in `backend/tools/`: the backend gets tested without hardware this way, now and later. It follows the contract's MQTT section, and a pytest file checks that.
- Status: `online` (retained) on every connect and reconnect; `offline` as the last will. On a clean exit the script publishes `offline` itself.
- The script waits for the broker's CONNACK before publishing, so `online` always arrives before the first reading.
- Keepalive 15 s on the fake device, so a frozen device shows as offline within about 25 s (1.5 x keepalive, plus the broker's check delay). The firmware's value is decided in B2.
- QoS 1 on both topics. paho holds QoS 1 messages in memory while the broker is down and sends them, with their original timestamps, after it reconnects.

## Firmware basics (Stage B · B1, Nov 2026)
- PlatformIO with the official `espressif32` platform pinned at 8.0.0 (Arduino-ESP32 core 3.3.12). PlatformIO added core 3 support in October 2026, so the community pioarduino fork isn't needed. Libraries are pinned too.
- Breadboards: a 38-pin ESP32 is too wide for one breadboard, so it sits across two: top pins in row g of the top one, the other pins in row d of the bottom one. That leaves one free hole per pin (row f). Every pin in use is in the top row (V5, GND, 27, 26, 34, 3V3), so all wiring stays on the top breadboard: long runs go along its upper half and hop the groove with a short jumper.
- Parts sit on the breadboard where they can: the DHT22 stands at the far end, away from the ESP32's metal can (it warms up with Wi-Fi); the LDR and resistor plug straight into the rails. The PIR hangs off on three jumpers because its pins come out beside its tall parts.
- A 470 µF capacitor sits across the 3.3 V rails from the start, to steady the supply when Wi-Fi transmissions is up and running.
- Pins: DHT22 on GPIO 26, PIR on GPIO 27, LDR on GPIO 34. The DHT22 uses GPIO 26 instead of GPIO 4 so it's in the same pin row as everything else. The LDR uses an ADC1 pin; GPIO 26 and 27 are used as digital pins. Wiring table in `firmware/README.md`.
- Power: DHT22 and LDR on 3.3 V; the PIR on V5 because the HC-SR501 needs at least 4.5 V. Its output is 3.3 V, so it's safe for the ESP32.
- `loop()` never blocks: a `millis()` schedule instead of `delay()`, so the PIR is checked thousands of times a second.
- Presence is latched: `true` if the PIR fired at any time since the last report, as the contract defines it. The PIR is set to repeat trigger with the shortest hold; the firmware does the remembering. The on-board LED copies the PIR for debugging.
- Light: average of 16 samples, mapped to 0–100 between measured dark and bright values and clamped. The raw value is printed for calibration only and never leaves the device.
- A failed DHT22 read prints `null`, never 0.
- `now - lastReportMs >= interval` (unsigned subtraction) keeps working when `millis()` wraps after 49.7 days.
- Reports every 5 s while testing; the contract's 60 s comes when Wi-Fi and MQTT are ready.


## Wi-Fi and MQTT (Stage B · B2, Nov 2026)
- MQTT library: arduino-mqtt (`256dpi/MQTT`) 2.6.0. The contract needs QoS 1 publishes and a last will; PubSubClient only publishes QoS 0. arduino-mqtt does both over the normal `WiFiClient`, and its calls wait for the broker: `connect()` returns after the CONNACK, and a QoS 1 `publish()` returns `true` only after the PUBACK. Also looked at: ESP-IDF's built-in esp-mqtt (own task, auto-reconnect, outbox, but a C config struct and callbacks on another task) and espMqttClient (async, needs AsyncTCP).
- JSON with ArduinoJson 7.4.3. Temperature is rounded as a double, so 29.4 goes out as `29.4`, not `29.39999962`. A whole number goes out as `29` (no `.0`), which is still a JSON number.
- Three source files: `main.cpp` (sensors, schedule), `telemetry.cpp` (JSON only, no hardware calls, so it can be tested on a PC), `connection.cpp` (Wi-Fi, NTP, MQTT).
- Wi-Fi and MQTT secrets live in `include/secrets.h` (gitignored); `include/secrets.example.h` is the tracked template. The build stops with a clear error if `secrets.h` is missing.
- Status: retained `online` on every connect and reconnect; retained `offline` as the last will, both QoS 1, same as the fake device. When Wi-Fi drops, the firmware closes its socket without an MQTT DISCONNECT, so the broker still publishes the last will (a clean DISCONNECT cancels it and would leave `online` stuck).
- Keepalive 15 s, same as the fake device: an unplugged board shows `offline` about 25 s later.
- While Wi-Fi is down, serial shows the reason every 10 s (`network not found`, `connect failed`, …). Added after the first real run failed silently: the phone hotspot's name had a curly apostrophe (`’`), so the SSID in `secrets.h` didn't match.
- Broker retry every 5 s, with a 2 s TCP timeout. A failed attempt can pause `loop()` for up to 2 s; the PIR's output stays high for longer than that, so a motion pulse isn't missed.
- No buffering yet: a reading taken while Wi-Fi or the broker is down is dropped and serial says `NOT sent`. Buffering comes next.
- Timestamps from NTP (`sg.pool.ntp.org`, `pool.ntp.org`, `time.google.com`), in UTC. The field is left out until the clock is past 1 Jan 2026, as the contract says.
- `uptime_s` comes from the 64-bit `esp_timer`, not `millis()`, so it doesn't wrap after 49.7 days.
- PIR warm-up: `presence` is `null` for report windows that start in the first 60 s after power-up, instead of a guess.
- Two PlatformIO environments: `esp32dev` (60 s) and `esp32dev_fast` (5 s, `-D LIVE_BENCH_FAST`). `default_envs` builds only `esp32dev`.
- Local broker: anonymous access off. Mosquitto 2.1's `password-file` and `acl-file` plugins, because 2.1 deprecates the old `password_file` / `acl_file` options. `bench-01` may only write its own two topics; `backend` may only read `devices/+/telemetry` and `devices/+/status`. The password file is gitignored; the ACL file has no secrets and is tracked.
- The broker's port is published on all interfaces so the ESP32 on the hotspot can reach the laptop. The laptop's firewall allows TCP 1883 on private networks only. No TLS on the local bench; TLS and per-device credentials come with the hosted broker.
- The fake device logs in as its device id (`bench-01`) with the password from `MQTT_DEVICE_PASSWORD` in `backend/.env` (gitignored).