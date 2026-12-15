# Getting started

This guide takes you from an empty computer to a working device. It also explains every build flag.

- [What you need](#what-you-need)
- [Building and flashing](#building-and-flashing)
- [Uploading the pictures](#uploading-the-pictures)
- [Build flags](#build-flags)
- [First-time setup on the device](#first-time-setup-on-the-device)
- [Serial monitor](#serial-monitor)
- [Updating the device later](#updating-the-device-later)

---

## What you need

### Software

| Tool | Why |
|---|---|
| [VS Code](https://code.visualstudio.com/) | Editor |
| **PlatformIO IDE** extension (`platformio.platformio-ide`) | Build, flash, upload pictures, serial monitor. `.vscode/extensions.json` recommends it. |
| **ESP Exception Decoder** extension (`Jason2866.esp-decoder`) | Optional. Turns a crash backtrace into file and line numbers. |
| Git | Source control |
| [EEZ Studio](https://www.envox.eu/studio/studio-introduction/) | Only if you change the screens (see [ui-and-assets.md](ui-and-assets.md)) |

You do not need to install the ESP32 toolchain or the libraries yourself. PlatformIO downloads them on the first build:

| Package | Version | Used for |
|---|---|---|
| pioarduino `platform-espressif32` | 55.03.312 | ESP32-P4 support (Arduino core 3.x on ESP-IDF 5.x) |
| `lvgl/lvgl` | 9.5.0 | Graphics library |
| `moononournation/GFX Library for Arduino` | 1.6.9 | MIPI-DSI display driver |
| `miguelbalboa/MFRC522` | ^1.4.12 | RFID readers |
| `bitbank2/JPEGDEC` | 1.8.4 | Decoding JPG pictures and product photos |
| `bblanchon/ArduinoJson` | ^7.2.0 | Shop API JSON |
| `jgromes/RadioLib` | 7.8.1 | SX1262 radio and the LoRaWAN stack |
| `mikalhart/TinyGPSPlus` | 1.0.3 | Reading GPS NMEA sentences |
| `robtillaart/INA226` | 0.6.6 | Solar current/voltage sensor |
| Arduino `WiFi` (symlinked from the core) | – | WiFi through the ESP32-C6 co-processor |

> The first build takes several minutes because PlatformIO downloads the platform and all libraries. Later builds are much faster.

### Hardware

- Elecrow **CrowPanel Advanced 10.1" ESP32-P4** (with its ESP32-C6 for WiFi)
- A USB-C cable for the board's programming/UART port
- The connected parts from [hardware.md](hardware.md). The firmware also starts without them: a missing sensor shows as "not found" on the dashboard.

---

## Building and flashing

From VS Code, use the PlatformIO toolbar (✓ build, → upload, 🔌 monitor). From a terminal:

```bash
pio run                          # build only
pio run -t upload                # build and flash the firmware
pio run -t uploadfs              # build and flash the pictures (the sd/ folder)
pio device monitor -b 115200     # serial log
```

There is one environment, `crowpanel_p4`, and it is the default, so you never need `-e`.

### The LoRaWAN keys (`.env`)

The LoRaWAN keys are **not** in the repository. They are read at build time from a file called `.env` in the project folder, which git ignores.

1. Copy `.env.example` to `.env`.
2. Fill in the four values of this board's device in ChirpStack, as hex digits without `0x`:
   ```ini
   LORA_DEV_EUI=70B3D57ED0079BC7
   LORA_JOIN_EUI=0000000000000000
   LORA_APP_KEY=<32 hex digits>
   LORA_NWK_KEY=<32 hex digits>
   ```
   Spaces, colons and dashes (as ChirpStack may show them) and a `0x` prefix are allowed and removed.
3. Build as usual.

Without `.env` the firmware still builds, but LoRaWAN stays off: the build prints `load_env.py: no .env found; LoRaWAN is off`, and the dashboard says "Configure LoRaWAN DevEUI and keys in .env". A value with the wrong number of hex digits **stops the build**. Never commit `.env`. More in [lorawan.md](lorawan.md#keys-in-env).

### What happens during a build

1. Two pre-build scripts run first (`extra_scripts` in `platformio.ini`):
   - `scripts/patch_lvgl_gif.py` raises LVGL's GIF width limit from 480 to 1024 px in the downloaded LVGL library, because the tutorial GIFs are 663 px wide. If it cannot find the line to patch, it **stops the build** on purpose. Without the patch the tutorials would fail later, while the device runs.
   - `scripts/load_env.py` reads the LoRaWAN keys from `.env` and passes them to the compiler as `LORA_DEV_EUI`, `LORA_JOIN_EUI`, `LORA_APP_KEY` and `LORA_NWK_KEY`.
2. Everything in `src/` is compiled. The include paths `include/`, `include/eez`, `include/services`, `include/drivers`, `include/dashboard`, `include/app` and `include/assets` are all on the search path, so a file can say `#include "wifi_service.h"` without a folder.
3. The firmware is linked into a 3 MB app slot (see [partitions](architecture.md#flash-partitions)).

---

## Uploading the pictures

All pictures, avatar layers and tutorial GIFs live in the `sd/` folder (about 8 MB). They are **not** compiled into the firmware. They go into a separate ~10 MB LittleFS partition in the board's flash:

```bash
pio run -t uploadfs
```

- You need this **once** on a new board, and again whenever a file in `sd/` changes.
- It does not erase your learners, WiFi networks or other settings. Those are in the `nvs` partition, which `uploadfs` leaves alone.
- If you forget it, the device still starts, but the screens have no pictures. The serial log then says `[Storage] No pictures in flash / run 'pio run -t uploadfs' once`.

### Using an SD card instead

Set `-D ASSETS_ON_SD_CARD=1` in `platformio.ini` and copy the **contents** of `sd/` to the root of a FAT-formatted micro-SD card, so the card holds `/assets/...`. Both kinds of storage are mounted at `/sdcard`, so no other code changes. The SD card shares its SDMMC host with the WiFi chip, so the firmware waits until WiFi has set that host up before it mounts the card. See [architecture.md](architecture.md#start-up-sequence).

---

## Build flags

All feature switches are `-D` flags in `platformio.ini` under `build_flags`. Change them there and rebuild.

### Feature flags

| Flag | Default | Meaning |
|---|---|---|
| `ASSETS_ON_SD_CARD` | `0` | `0`: pictures come from the board's flash (LittleFS, filled with `uploadfs`). `1`: pictures come from a micro-SD card. |
| `DEVELOPER_MODE` | `0` | `1`: after the splash screen the **device dashboard** opens, and the Dashboard buttons open without a PIN for every learner. `0`: the app opens straight away; the Dashboard buttons are shown only to **admin learners** and ask for the dashboard PIN. |
| `RESET_DASHBOARD_PIN` | `0` (not in `platformio.ini`) | `1`: forget the saved dashboard PIN at start-up. Only for a forgotten PIN: flash such a build once, then flash a normal build again. See [dashboards.md](dashboards.md#forgotten-pin). |
| `ENERGY_OVERVIEW_FIRST` | `0` | `1`: the energy overview comes before choosing a learner (at start-up, and when going back to the learner choice). `0`: start on choosing a learner. The nav bar's battery button always opens the energy overview. |

### LVGL and memory flags (change with care)

| Flag | Value | Why |
|---|---|---|
| `LV_CONF_SKIP`, `LV_KCONFIG_IGNORE` | – | LVGL is configured only with these `-D` flags; there is no `lv_conf.h`. |
| `LV_COLOR_DEPTH` | `16` | The panel is RGB565. |
| `LV_MEM_SIZE` | `2097152` (2 MB) | LVGL's own heap. A playing tutorial GIF needs a ~0.5 MB frame buffer from it. |
| `LV_MEM_POOL_ALLOC=ps_malloc` | – | LVGL's heap is in **PSRAM**. Internal RAM is kept free for DMA (SD card, WiFi). |
| `LV_USE_LOG`, `LV_LOG_LEVEL_WARN` | – | LVGL warnings go to the serial log as `[LVGL] ...`. |
| `LV_FONT_MONTSERRAT_16/20/24/28/48` | – | Built-in fonts used by screens made in code (dashboards, shop cards). |
| `LV_FONT_UNSCII_8` | – | Monospace font for the terminals on the dashboards. |
| `LV_USE_FS_POSIX`, `LV_FS_POSIX_LETTER=83`, `LV_FS_POSIX_PATH="/sdcard"` | – | Lets LVGL open `S:/assets/...` (83 is the letter `S`), which maps to `/sdcard/assets/...`. |
| `LV_USE_TJPGD` | – | LVGL's JPG decoder, a fallback for pictures not yet in PSRAM. |
| `LV_USE_GIF` | – | Tutorial animations. |

### Settings in `include/board_config.h`

Hardware and radio settings are `#define`s in [include/board_config.h](../include/board_config.h), not build flags. They include the pins, backlight timing, LoRaWAN limits, sensor addresses and battery size. The LoRaWAN keys are the exception: they come from `.env` (see above). Every setting is listed in [hardware.md](hardware.md).

---

## First-time setup on the device

With the default flags (`DEVELOPER_MODE=0`, `ENERGY_OVERVIEW_FIRST=0`):

1. **Power on.** The splash screen shows the logo and a loading bar. It waits for the pictures, and for the craft shop if a server is already set up. It closes after at most 60 seconds.
2. **Create the first learner.** With no learners saved, the home page goes straight to **User creation**. Type a name, pick one of the 9 avatars, **tick "Admin (dashboards)"** and press Confirm. Only admin learners can open the dashboards.
3. **Connect to WiFi.**
   1. Open the learner's **Profile** (the user icon in the nav bar) and press **Dashboard**.
   2. **Choose the dashboard PIN.** There is no PIN yet, so the dialog asks "Choose a new PIN": type 4 to 8 digits, then the same PIN again. From now on every admin uses this PIN. Write it down somewhere safe: only a hash of it is stored, so nobody can read it back from the device.
   3. On the device dashboard, press the **WiFi** button. Pick your network, type the password and press Connect. The network is saved once it connects. Up to 5 networks are remembered.
4. **Connect the craft shop server** (optional, only if you run the shop web API).
   1. Go to the **Shop** page and press its **Dashboard** button, then enter the PIN.
   2. Open the **Server** tab and press **Edit**.
   3. Fill in the address (for example `http://192.168.1.10:8000`), the login email and the password, then Save. The device logs in, loads the products and starts downloading the photos.
5. **LoRaWAN.** Nothing to do on the device if the firmware was built with a `.env` whose keys match a device on your ChirpStack server. It joins by itself. See [lorawan.md](lorawan.md).
6. **Clock.** Nothing to do either. The clock is set from GPS (works offline) or from NTP once WiFi is up, and shown in South African time (SAST, UTC+2).

> **Tip:** while you develop, set `DEVELOPER_MODE=1`. The device then opens on the device dashboard, and the Dashboard buttons work without a PIN, even for learners who are not admins.

---

## Serial monitor

Open it at **115200 baud**. Every module writes lines with its own prefix, so you can filter:

| Prefix | Module |
|---|---|
| `[LVGL]` | LVGL task start-up, LVGL warnings, a memory report every 30 s |
| `[UI]` | UI ready, with the Arduino and LVGL versions |
| `[Display]`, `[Touch]` | Screen, backlight dimming, touches |
| `[RFID]` | Readers found, pieces placed and lifted (with tag UID) |
| `[I2C]` | I2C bus problems |
| `[INA226 solar]`, `[INA260 battery]`, `[Battery]` | Power readings every 5 s, battery % start value |
| `[DS18B20]` | Temperature every 5 s |
| `[GPS]` | NMEA statistics and fix every 5 s |
| `[Time]` | Clock set from GPS or NTP |
| `[WiFi]` | Scans, connecting, lost connections |
| `[LoRa]` | Join, uplinks, downlinks, airtime waits |
| `[API]` | Every HTTP request to the shop server, with status code, size and time |
| `[SD]`, `[Storage]` | Mounting the storage, each picture loaded and its decode time |
| `[Users]` | Learners loaded and saved |
| `[Splash]` | When the splash screen closed |
| `[PIN]` | Dashboard PIN storage problems, PIN reset |
| `[Audio]` | I2S output |

[troubleshooting.md](troubleshooting.md) explains the most important messages.

---

## Updating the device later

| You changed | Run |
|---|---|
| C/C++ code, `platformio.ini`, `board_config.h` | `pio run -t upload` |
| Anything in `sd/` | `pio run -t uploadfs` |
| Screens in EEZ Studio | Copy the generated code (see [ui-and-assets.md](ui-and-assets.md#eez-studio-workflow)), then `pio run -t upload` |
| `.env` (LoRaWAN keys) | `pio run -t upload` |
| Both code and pictures | Both commands |

Saved data (learners, coins, avatar items, WiFi networks, shop server login, dashboard PIN, battery %, LoRaWAN nonces) lives in the `nvs` partition and **survives** both commands. Only a full flash erase (`pio run -t erase`) removes it.

> After a full erase the LoRaWAN join nonces are gone too. ChirpStack may then reject the joins as replays until you reset the device's nonces in ChirpStack. See [lorawan.md](lorawan.md#nonces-and-a-full-erase).
