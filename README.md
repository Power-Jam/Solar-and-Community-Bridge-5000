# Solar & Community Bridge 5000

Firmware for the **Solar & Community Bridge 5000 (SCB-5000)**: a solar-powered, touch-screen learning station for a community. It runs on an Elecrow CrowPanel Advanced 10.1" (ESP32-P4) and does three jobs:

1. **Teaches children about solar energy.** Learners choose an avatar and play lessons by putting physical game pieces (with RFID tags) on three readers. They earn coins and spend them on avatar clothes.
2. **Shows the community's craft shop.** A browse-only catalogue of local craft products, with photos, prices and stock taken live from the shop's web server. Admins also get a stock, product and order dashboard.
3. **Monitors itself.** It measures solar and battery power, temperature, GPS position and memory use, shows them on a device dashboard, and sends them over LoRaWAN to a ChirpStack server.

```
           ┌──────────────── CrowPanel 10.1" ESP32-P4 ────────────────┐
 Solar ──► │ INA226 (solar)   INA260 (battery)   DS18B20   GPS        │ ──LoRaWAN──► ChirpStack
 Battery ► │ 3× RC522 RFID readers   SX1262 LoRa   ESP32-C6 WiFi      │ ──WiFi─────► Shop web API
           │ 1024×600 touch screen · LVGL 9 + EEZ Studio UI            │ ──NTP──────► time
           └───────────────────────────────────────────────────────────┘
```

## Quick start

```bash
# 1. Install VS Code + the PlatformIO extension, then open this folder.
#    For LoRaWAN: copy .env.example to .env and fill in the keys from ChirpStack.
# 2. Put the pictures in the board's flash (only needed once, or when sd/ changes):
pio run -t uploadfs
# 3. Build and flash the firmware:
pio run -t upload
# 4. Watch the serial log:
pio device monitor -b 115200
```

On first boot, set up WiFi and the shop server from the dashboards. Before that you need an admin learner; the first time a dashboard is opened, you choose the dashboard PIN on the device. The steps are in [docs/getting-started.md](docs/getting-started.md).

## Documentation

| Document | What it covers |
|---|---|
| [Getting started](docs/getting-started.md) | Tools, building, flashing, uploading pictures, build flags, first-time setup |
| [Hardware](docs/hardware.md) | Board, every connected part, the full pin map, buses, wiring diagrams, power measurement, radio limits |
| [Architecture](docs/architecture.md) | Folder layout, start-up sequence, FreeRTOS tasks, how tasks talk to each other, memory, flash partitions, saved settings |
| [User guide](docs/user-guide.md) | Every screen for learners and admins, and how to move between them |
| [Lesson 1](docs/lesson-1.md) | The first lesson step by step: RFID game pieces, questions, stories, reward |
| [Services reference](docs/services.md) | Every service module (sensors, WiFi, LoRa, storage, API, learners, shop, lessons): what it does and its API |
| [Dashboards](docs/dashboards.md) | The device dashboard, WiFi screen, LoRa page and the shop dashboard; the PIN |
| [UI and assets](docs/ui-and-assets.md) | The EEZ Studio workflow, generated code, flow variables, the picture pipeline, `.lay` files, fonts, GIFs |
| [LoRaWAN and ChirpStack](docs/lorawan.md) | Joining, uplink formats, the payload formatter, airtime and legal limits |
| [Shop web API](docs/shop-api.md) | The REST endpoints the device uses, the JSON fields, how photos are fetched |
| [Development guide](docs/development.md) | Code conventions, how to add a screen, picture, sensor or uplink, git workflow |
| [Troubleshooting](docs/troubleshooting.md) | Serial log messages and what to do about them |

## Project status

| Part | Status |
|---|---|
| Display, touch, backlight dimming | Working |
| Learners (create, choose, search, admin rights) | Working, up to 12 learners |
| Lesson 1 with RFID pieces | Working |
| Lesson 2 and later | Screen exists in EEZ, no lesson logic yet |
| Avatar shop (12 items, coins) | Working |
| Craft shop catalogue + shop dashboard | Working, needs the shop web server |
| Energy overview | Date and time axis are live; chart values and forecast cards come from the EEZ design. **Still to do:** connect it to the AI dashboard with a downlink over LoRa |
| Solar/battery measurement and battery % | Working |
| Temperature, GPS, clock (GPS + NTP) | Working |
| LoRaWAN uplinks to ChirpStack | Working |
| WiFi with up to 5 saved networks | Working |
| Audio (I2S) | Driver present, nothing plays a sound yet |

## Repository layout (short)

```
platformio.ini        build settings and feature flags
.env.example          template for .env (LoRaWAN keys; .env stays out of git)
partitions.csv        flash layout (2 app slots + ~10 MB for pictures)
include/ src/         firmware (drivers, services, app, dashboard, generated EEZ UI)
sd/                   pictures and GIFs that go into the board's flash
chirpstack/           JavaScript payload decoder for ChirpStack
scripts/              build-time scripts run by PlatformIO (keys from .env, LVGL GIF patch)
docs/                 this documentation
eez-studio-project/   the EEZ Studio project with the screens (see its README)
```

The full layout is in [docs/architecture.md](docs/architecture.md#folder-structure).
