# Services reference

Every module in `src/services/`, plus the drivers and app modules other code calls. For each: what it does, which task it runs on, its public functions, and how it behaves when things go wrong.

The patterns used to share data between tasks (mailbox, snapshot, command queue, version counter, hand-over) are explained in [architecture.md](architecture.md#how-tasks-talk-to-each-other).

**Background services** (own task, never touch LVGL):
[wifi](#wifi_service) · [api](#api_service) · [pin](#pin_service) · [lora](#lora_service) · [sd](#sd_service) · [ina](#ina_service) · [temp](#temp_service) · [gps](#gps_service) · [time](#time_service) · [audio](#audio_service)

**UI services** (LVGL task):
[users](#users_service) · [shop](#shop_service) · [lesson](#lesson_service) · [tutorial](#tutorial_service)

**Drivers and helpers:**
[rfid](#rfid-driver) · [display](#display-driver) · [touch](#touch-driver) · [screen_backgrounds](#screen_backgrounds) · [product_images](#product_images) · [memory_stats](#memory_stats) · [craft_money](#craft_money) · [app_keyboard](#app_keyboard)

---

## wifi_service

*[include/services/wifi_service.h](../include/services/wifi_service.h) · [src/services/wifi_service.cpp](../src/services/wifi_service.cpp) · task `wifi`, 8 KB, priority 1*

WiFi runs on the **ESP32-C6** co-processor through ESP-Hosted. This service keeps a list of up to **5 saved networks** in flash, most recently used first, and connects by itself.

### Behaviour

```mermaid
stateDiagram-v2
    [*] --> Idle: no saved networks
    [*] --> Connecting: scan, saved network in range
    [*] --> Waiting: no saved network in range
    Connecting --> Connected: connected + IP
    Connecting --> Connecting: 15 s timeout → next saved network in range
    Connecting --> Waiting: all failed (retry in 30 s)
    Connected --> Connecting: lost > 15 s → scan again
    Waiting --> Connecting: after 30 s
    Idle --> Connecting: user connects
```

- **At start-up** and **after losing the connection for 15 s**, it scans and tries the saved networks that are in range, **strongest first**. If the scan fails, it tries all saved networks in order.
- Each attempt gets **15 s**. When all fail, it waits **30 s** and tries again.
- **A new network** (typed in on the WiFi screen) is saved **only once it connects**. A failed login shows "Could not connect to X / check the name and password" for 5 s.
- **A saved network** that connects moves to the front of the list. A full list drops the oldest.
- **On connect** it starts NTP (once) through `time_service_start_ntp()`.
- A **scan** asked for while connecting waits until the attempt is over, so it does not disturb it.
- Scan results: hidden networks are skipped, each name appears once (at its strongest), sorted strongest first, at most 24.
- Old firmware saved one network under the key `credentials`. It is moved into the list automatically.
- `wifi_init()` takes a callback that runs once the WiFi chip has set up the SDMMC host. `main.cpp` uses it to start the SD card loader when `ASSETS_ON_SD_CARD=1`.

### API

| Function | Thread | Does |
|---|---|---|
| `wifi_init(on_host_ready)` | setup | Start the task |
| `wifi_submit_credentials(ssid, password)` | any | Connect to a new network (or a saved one with a new password). SSID ≤ 32, password ≤ 64 chars. |
| `wifi_connect_saved(ssid)` | any | Connect to a saved network with its saved password |
| `wifi_forget(ssid)` | any | Remove a saved network; if it was in use, look for another |
| `wifi_scan()` | any | Start a scan (takes a few seconds) |
| `wifi_read_status(out, size)` | any | Mailbox: status text, published every 2 s ("MyNet / 192.168.1.20", "Connecting to MyNet...", "Not configured / tap WiFi setup", ...) |
| `wifi_saved_networks(names, max)` | any | Saved names, most recent first |
| `wifi_current_ssid(out, size)` | any | Network in use, or "" |
| `wifi_saved_version()` | any | Version counter for the saved list / current network |
| `wifi_scan_results(list, max, &scanning, &failed)` | any | Latest scan |
| `wifi_scan_version()` | any | Version counter for scans |

NVS: namespace `crow-wifi`, key `networks`.

---

## api_service

*[include/services/api_service.h](../include/services/api_service.h) · [src/services/api_service.cpp](../src/services/api_service.cpp) · task `api`, 12 KB, priority 1*

The client for the **craft shop's web API** (a FastAPI server). It loads products, orders and categories, changes stock, products and order status, and downloads product photos. The endpoints and JSON are documented in [shop-api.md](shop-api.md).

### Behaviour

- **Settings** (URL, email, password) are saved in NVS (`shop-api/settings`) and set on the shop dashboard's Server tab. The URL is stored without a trailing slash.
- **The password never goes back to the screen.** `api_settings()` returns the URL and email with an empty password; `api_has_password()` only says whether one is saved. When `api_save_and_test()` gets an empty password, the saved one is kept.
- **Authentication:** HTTP Basic with the email and password, on every request.
- **Timeouts:** 8 s connect and 8 s response.
- **Start-up:** the task waits 3 s, then for WiFi. As soon as WiFi has an IP and a login is set, it tests the login (`GET /api/login`), loads everything, then downloads the photos. The splash screen follows this through `api_startup()`:

  | `ApiStartup` | Meaning |
  |---|---|
  | `WaitingForWifi` | A server is set, WiFi not up yet |
  | `Loading` | Logging in and loading the products |
  | `Photos` | Products loaded, photos downloading |
  | `Done` | All loaded, or nothing to wait for (no server, no saved WiFi, no WiFi within 20 s, the server failed, or a user request came first) |

- **Requests are queued** (6 deep) and run one at a time. After every change the task **reloads everything**, so screens always show what the server now has.
- **Photos** are downloaded one at a time **between** requests, every 20 ms while any are waiting. A change on the dashboard therefore never waits behind a long list of photos.
- **Stock changes** first fetch the product's latest version, change only the stock, and send the whole product back (`PUT`). A change that would make stock negative is refused ("X has only N in stock").
- **Saving a product** keeps the server's own stock, in case it changed while the form was open.
- **Errors** are turned into short messages: "server not reachable (...)", "wrong email or password (HTTP 401)", or FastAPI's `detail` text.
- **All JSON and response bodies are in PSRAM** (custom ArduinoJson allocator and a `Body` stream).
- **Log:** the last 80 lines (time, method, path, status, size, duration) are kept for the terminal on the Server tab, with warnings and errors coloured. Every line also goes to serial as `[API] ...`.

### Limits

| Constant | Value |
|---|---|
| `ApiMaxProducts` | 200 |
| `ApiMaxOrders` | 300 |
| `ApiMaxOrderItems` | 1500 (all orders together) |
| `ApiMaxCategories` | 24 |
| Product description | 511 chars |

Items beyond these limits are silently left out.

### API

| Function | Thread | Does |
|---|---|---|
| `api_init()` | setup | Load settings, start the task |
| `api_settings(&s)` | any | The saved URL and email; the password is always left empty |
| `api_has_password()` | any | Whether a password is saved |
| `api_save_and_test(s)` | any | Save, test, then load everything. An empty password keeps the saved one. |
| `api_test()` | any | Test the saved login again |
| `api_status(out, size)`, `api_connected()`, `api_status_version()` | any | Connection status ("Connected as Thandi (thandi@...)") |
| `api_startup()`, `api_startup_progress(&done, &total)` | any | First load, for the splash bar |
| `api_reload()` | LVGL | Queue a full reload |
| `api_add_stock(id, change)` | LVGL | Add (positive) or remove (negative) stock |
| `api_set_stock(id, stock)` | LVGL | Set stock to a counted number |
| `api_save_product(product)` | LVGL | Add (`id 0`) or change a product |
| `api_set_order_status(id, status)` | LVGL | `Pending`, `Completed`, `Returned`, `Cancelled` |
| `api_busy()` | any | Requests waiting or running |
| `api_take_data()` | LVGL | Take newly loaded data; the old data is freed |
| `api_data()`, `api_data_version()`, `api_find_product(id)` | LVGL | The current data |
| `api_result(out, size, &ok)`, `api_result_version()` | any | Outcome of the latest request |
| `api_log/api_warn/api_error(fmt, ...)` | any | Add a log line |
| `api_log_text(out, size, warn_color, error_color)`, `api_log_version()` | any | The log, with LVGL recolour commands |

> Money is always in **cents** (`int32_t`). The server sends prices as strings like `"581.50"`; `cents()` converts them.

---

## pin_service

*[include/services/pin_service.h](../include/services/pin_service.h) · [src/services/pin_service.cpp](../src/services/pin_service.cpp) · no task (called from the LVGL task)*

The **dashboard PIN** that protects the device and shop dashboards. The PIN is chosen on the device the first time someone opens a dashboard; how that looks on screen is in [dashboards.md](dashboards.md#getting-in-dashboard-buttons-and-the-pin).

### Behaviour

- **Storage:** NVS namespace `dash-pin`. Key `record` holds a version byte, a 16-byte random salt and a 32-byte **PBKDF2-HMAC-SHA256** hash (10 000 rounds, about 0.1 s per try). The PIN itself is never saved. Key `failures` counts wrong tries in a row.
- **Valid PIN:** 4 to 8 digits (`PinMinLength`, `PinMaxLength`), digits only.
- **Comparison** goes over every byte, so the time taken does not give away how much of the hash matched.
- **Lock-out:** the first 5 wrong tries in a row are free. After that, each next try has to wait:

  | Wrong tries in a row | Wait before the next try |
  |---|---|
  | 1–4 | none |
  | 5 | 30 s |
  | 6 | 1 min |
  | 7 | 2 min |
  | 8 | 4 min |
  | 9 | 8 min |
  | 10 and more | 15 min |

  A try during a wait is refused and **not** counted. The count is saved, and after a restart the full wait starts again, so pulling the power does not skip it. A right PIN, or choosing a new PIN, sets the count back to 0.
- **Forgotten PIN:** build and flash once with `RESET_DASHBOARD_PIN=1`. `pin_service_init()` then clears the namespace and logs `[PIN] RESET_DASHBOARD_PIN: ...`. Flash again with `0` afterwards, otherwise the PIN is forgotten on every start.
- **NVS not available:** logs `[PIN] NVS unavailable; the dashboards cannot be unlocked`; no PIN can be chosen or checked.

### API

| Function | Thread | Does |
|---|---|---|
| `pin_service_init()` | setup | Open `dash-pin`, load the hash and the failure count; with `RESET_DASHBOARD_PIN`, forget the PIN |
| `pin_is_set()` | LVGL | Whether a PIN has been chosen |
| `pin_wait_seconds()` | LVGL | Seconds before the next try is allowed (0 = now) |
| `pin_check(pin)` | LVGL | True only for the right PIN. False when wrong, when none is set, or during a wait |
| `pin_set(pin)` | LVGL | Save a new PIN with a fresh salt. False when not 4–8 digits or not saved |

---

## lora_service

*[include/services/lora_service.h](../include/services/lora_service.h) · [src/services/lora_service.cpp](../src/services/lora_service.cpp) · task `lora`, 12 KB, priority 2*

LoRaWAN 1.1 over the SX1262, with RadioLib. Joins ChirpStack (OTAA), sends four kinds of uplinks automatically, and respects a strict airtime budget. Everything about the radio side and the payload formats is in [lorawan.md](lorawan.md).

### Uplink types

| `LoraUplink` | FPort | Payload |
|---|---|---|
| `Temperature` | 10 | int16, 0.01 °C |
| `Energy` | 20 | uint8, battery % |
| `Gps` | 40 | int32 lat, int32 lon (1e-7°), uint8 satellites |
| `Memory` | 50 | 8 × uint16 KB: PSRAM, RAM, app, files (used/total) |

### Behaviour

- **Join** at `LORA_SF` on the one fixed channel. A failed join is retried after 60 s plus up to 60 s of random jitter, doubling each time, up to 24 hours.
- **Automatic uplinks:** every `LORA_AUTO_MINUTES` minutes per type. The first ones go right after joining. A type with nothing to send (no GPS fix yet, no battery reading) is skipped until the next interval.
- **Manual uplinks:** the buttons on the device dashboard call `lora_service_request_uplink()`. Requests are merged into a "pending" set and sent one at a time, lowest bit first, as airtime allows.
- **Airtime:** after every transmission, the next one is held back long enough to stay within `LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR`.
- **Nonces** are saved to NVS before and after every join, so ChirpStack never sees a reused DevNonce.
- **Downlinks** are shown on the dashboard: as text if printable, else as hex.
- **The task stops itself** (`vTaskSuspend`) on errors that need a person: keys not configured, NVS unavailable, radio init failed, saved nonces invalid, or not LoRaWAN 1.1. The dashboard then shows why.
- **Log:** the last 40 messages are kept for the LoRa page, timestamped with the clock (or `+hh:mm:ss` since start-up).

### API

| Function | Thread | Does |
|---|---|---|
| `lora_service_init()` | setup | Start the task |
| `lora_service_request_uplink(kind)` | any | Queue an uplink |
| `lora_service_read_status(out, size)` | any | Mailbox: status ("Connected to ChirpStack / LoRaWAN 1.1 / SF7", "Energy sent / fPort 20 / RX status 0", ...) |
| `lora_service_read_downlink(out, size)` | any | Mailbox: last downlink |
| `lora_service_info(&info)` | any | Snapshot for the LoRa page: joined, uplinks sent, last uplink, airtime, frame counter, power, frequency, downlinks, RSSI, SNR, wait time |
| `lora_service_read_log(out, size, &version)` | any | The log, only when it changed |

---

## sd_service

*[include/services/sd_service.h](../include/services/sd_service.h) · [src/services/sd_service.cpp](../src/services/sd_service.cpp) · task `sd-media`, 12 KB, priority 1*

Mounts the picture storage (flash LittleFS, or the SD card with `ASSETS_ON_SD_CARD=1`) at `/sdcard` and **decodes every registered picture into PSRAM** once, at start-up.

### Behaviour

- **Mount:** up to 5 attempts, 0.5 s apart (an SD card can fail the first exchange while powering up).
- **Files** are loaded in the order they were registered (`sd_service_set_backgrounds`), so what the user sees first should be first in the list.
- **JPG:** baseline only, at most 4 MB. Decoded to RGB565 with JPEGDEC. Larger than 1024 × 600 is scaled down by 1/2, 1/4 or 1/8 until it fits.
- **`.lay`:** read straight into memory; no decoding (format in [ui-and-assets.md](ui-and-assets.md#the-lay-layer-format)).
- Each decoded picture is sent to the LVGL task through a queue. **The receiver owns the pixel buffer.**
- **Retry** (`SdCommand::Retry`) mounts again and reloads all pictures.
- **PlayAudio** loads `/audio/demo.wav` (48 kHz, 16-bit, stereo PCM, ≤ 4 MB) and hands it to the audio service. Nothing sends this command at the moment.

### API

| Function | Does |
|---|---|
| `sd_service_init()` | Create queues (before WiFi starts) |
| `sd_service_set_backgrounds(paths, count)` | Register the file list (before start) |
| `sd_service_start()` | Start the loader task |
| `sd_service_request(cmd)` | `Retry` or `PlayAudio` |
| `sd_service_take_background(&bg)` | Next decoded picture, with its index in the list |
| `sd_service_load_progress(&done, &total)` | Progress; `true` once the load has finished (also if the mount failed) |
| `sd_service_read_status(out, size)` | Mailbox: "Flash ready", "No pictures in flash / run pio run -t uploadfs", ... |

---

## ina_service

*[include/services/ina_service.h](../include/services/ina_service.h) · [src/services/ina_service.cpp](../src/services/ina_service.cpp) · task `ina226`, 8 KB, priority 1*

Reads the solar sensor (INA226) and battery sensor (INA260) every second and runs the battery gauge. Hardware details, fault tolerance and the battery % algorithm are in [hardware.md](hardware.md#power-system-and-measurement).

```cpp
struct InaReading {
    bool connected;      // sensor answered
    bool over_range;     // |current| above the sensor's max
    float voltage;       // V
    float current;       // A (battery: + discharging, − charging)
    float power;         // W
    bool has_battery_percent;  // battery sensor only
    uint8_t battery_percent;   // 0–100
};
```

| Function | Does |
|---|---|
| `ina_service_init(i2c_ok)` | Start the task (does nothing if the I2C bus failed) |
| `ina_service_read(INA_SOLAR / INA_BATTERY, &r)` | Mailbox: newest reading (consumes it) |
| `ina_service_latest(sensor, &r)` | Snapshot: newest reading (does not consume it) |

The dashboard uses `ina_service_read`. The nav bar battery pill and the LoRa energy uplink use `ina_service_latest`.

---

## temp_service

*[src/services/temp_service.cpp](../src/services/temp_service.cpp) · task `ds18b20`, 8 KB, priority 1*

Reads a single DS18B20 every 5 s. The usual OneWire library does not compile for the ESP32-P4, so the 1-Wire protocol is **bit-banged** with exact microsecond timing inside critical sections. Only one sensor on the bus is supported (it uses Skip ROM).

- Conversion takes 750 ms. The scratchpad is CRC-checked.
- A data line stuck low is caught, so it does not pass as a valid "all zeros" reading.
- A reading counts as fresh for 3 cycles (~17 s). After that, `temp_service_latest()` returns `false`.

| Function | Does |
|---|---|
| `temp_service_init()` | Start the task |
| `temp_service_latest(&celsius)` | `true` if the reading is fresh |

---

## gps_service

*[include/services/gps_service.h](../include/services/gps_service.h) · [src/services/gps_service.cpp](../src/services/gps_service.cpp) · task `gps`, 8 KB, priority 1*

Parses NMEA from UART1 (9600 baud, 4 KB receive buffer) with TinyGPS++ and publishes a fix every second.

- A fix counts while the location is less than 10 s old.
- With a valid date (year ≥ 2020) and a time less than 1.5 s old, it **sets the clock** through `time_service_set_from_gps()`.
- Status text: `"-25.746000, 28.188000 | 7 sats"`, `"No fresh fix / move antenna outdoors"` (sentences arrive but no fix) or `"No valid NMEA / check UART and baud rate"` (nothing for 10 s).

| Function | Does |
|---|---|
| `gps_service_init()` | Start the task |
| `gps_service_latest(&fix)` | Snapshot: `true` with a fresh fix |
| `gps_service_read_status(out, size)` | Mailbox: status text |

---

## time_service

*[include/services/time_service.h](../include/services/time_service.h) · [src/services/time_service.cpp](../src/services/time_service.cpp) · no task*

One clock for the whole device, shown in **South African Standard Time** (`SAST-2`, UTC+2, no daylight saving).

- **GPS** sets the clock when it is unknown or more than 2 s off. Works offline.
- **NTP** (`pool.ntp.org`, `time.google.com`) starts once WiFi has an IP.
- Whichever set it last is the `TimeSource` shown on the dashboard.
- Any time before 2024-01-01 counts as "not set".

| Function | Does |
|---|---|
| `time_service_init()` | Set the time zone (first thing in `setup()`) |
| `time_service_start_ntp()` | Start NTP (called by the WiFi task; later calls do nothing) |
| `time_service_set_from_gps(y, m, d, h, min, s)` | UTC from the GPS |
| `time_service_now(&tm)` | Local time; `false` while not set |
| `time_service_source()` | `None`, `Gps` or `Wifi` |

---

## audio_service

*[src/services/audio_service.cpp](../src/services/audio_service.cpp) · task `audio`, 6 KB, priority 2*

Plays a PCM buffer over I2S (48 kHz, 16-bit, stereo) and switches the amplifier on (GPIO 30 LOW) only while playing.

| Function | Does |
|---|---|
| `audio_service_init()` | Set up I2S and start the task |
| `audio_service_submit(pcm, size)` | Play a `malloc`/`ps_malloc` buffer; the service frees it afterwards |
| `audio_service_read_status(out, size)` | Mailbox: status |

> **Not used yet.** No screen plays a sound, and `/audio/demo.wav` is not in `sd/`. The path from storage to speaker works: `sd_service_request(SdCommand::PlayAudio)`.

---

## users_service

*[include/services/users_service.h](../include/services/users_service.h) · [src/services/users_service.cpp](../src/services/users_service.cpp) · LVGL task*

Manages the **learners**: up to 12, each with a name, avatar, coins, highest unlocked level, owned and worn avatar items, and admin rights. Hooks up the Home carousel, the user list with search, and the user creation screen.

### The bridge to the EEZ flows

The EEZ flows only know **one** learner, through global variables. This service keeps them in sync:

- **Selecting** a learner copies their coins and level **into** `currentCoins` and `highestUnlockedLevel`.
- **Every tick** it reads those variables back. If a flow changed them (coins earned, level unlocked), the learner is updated and saved.

### API

| Function | Does |
|---|---|
| `users_init()` | Load learners, create keyboards and the admin checkbox, hook up widgets |
| `users_tick()` | Save changed coins/level, redirect to user creation when there are no learners, refresh avatars as they load |
| `users_current_avatar()` | 1–9, or 0 without a learner |
| `users_owned_items()`, `users_worn_items()` | 16-bit masks (bit *n* = item *n*+1) |
| `users_set_items(owned, worn)` | Store and save |
| `users_current_is_admin()` | Admin rights of the selected learner |

NVS: namespace `users`, keys `store`, `items`, `admins`. The three are kept separate so learners saved by older firmware still load.

---

## shop_service

*[include/services/shop_service.h](../include/services/shop_service.h) · [src/services/shop_service.cpp](../src/services/shop_service.cpp) · LVGL task*

Builds the **craft shop page** from `api_data()`: one card per active product, five per row, and the product popup. See [user-guide.md](user-guide.md#craft-shop).

- `shop_tick()` calls `api_take_data()`. On a new data version it rebuilds all cards and refreshes the open popup (or closes it if the product disappeared).
- Photos are refreshed when `product_images_version()` changes.
- Opening the page reloads from the server, at most once a minute, and only if nothing else is running.

The flag `showOverlay` opens the popup. The avatar shop uses the same flag, so each shop closes the popup when its page opens.

---

## lesson_service

*[src/services/lesson_service.cpp](../src/services/lesson_service.cpp) · LVGL task*

All of Lesson 1's logic. Documented step by step in [lesson-1.md](lesson-1.md).

| Function | Does |
|---|---|
| `lesson_init()` | Set up effects, make tiles non-clickable, hook the Next button |
| `lesson_tick()` | Follow the step, judge the readers, run timers, progress bar |

---

## tutorial_service

*[src/services/tutorial_service.cpp](../src/services/tutorial_service.cpp) · LVGL task*

Creates the tutorial GIF when a tutorial screen starts loading (`LV_EVENT_SCREEN_LOAD_START`) and deletes it when the screen unloads. LVGL sends the unload to the old screen before the load to the new one, so two GIFs never exist at once. GIFs are decoded as RGB565 to halve their memory.

---

## rfid driver

*[include/drivers/rfid.h](../include/drivers/rfid.h) · [src/drivers/rfid.cpp](../src/drivers/rfid.cpp) · Arduino `loop()` task*

| Function | Does |
|---|---|
| `rfid_init()` | Start SPI, look for the three readers |
| `rfid_poll()` | Called every 50 ms: check connections (once a second per reader), look for tags |
| `rfid_piece_on(1..3)` | Which `RfidPiece` lies on a reader (thread-safe) |
| `rfid_reader_status(1..3, &s)` | Connected, chip version, SS pin, piece, UID (thread-safe) |
| `rfid_piece_name(piece)`, `rfid_chip_name(version)` | Text for the dashboard |

- Uses **WUPA** (not REQA) so a tag that stays on the reader answers every poll, and a lifted tag stops answering.
- Lifted after **3** missed polls.
- A reader that comes back (re-plugged, or reset by a power dip with its antenna off) is initialised again automatically.
- A reader that reads `0x00` or `0xFF` as its version is treated as missing.
- Known chips: MFRC522 v1 (0x91) and v2 (0x92), FM17522 (0x88, 0x89, 0xB2), an RC522 clone (0x12).

---

## display driver

*[src/drivers/display.cpp](../src/drivers/display.cpp)*

| Function | Does |
|---|---|
| `display_init()` | Power and start the DSI panel, backlight PWM, LVGL with two 20-row partial draw buffers in internal RAM |
| `display_backlight_tick(display)` | Dim after 10 min of no touch |
| `display_backlight_wake(display)` | Back to full brightness; `true` if it was dimmed (that touch is swallowed) |

## touch driver

*[src/drivers/touch.cpp](../src/drivers/touch.cpp)*

Reads the GT911 directly over I2C (registers 0x814E status, 0x814F first point). After 5 failed reads it pauses for 1 s, so a broken bus does not slow down the UI. A touch that wakes the dimmed screen is held back from LVGL until the finger lifts.

## screen_backgrounds

*[include/assets/screen_backgrounds.h](../include/assets/screen_backgrounds.h) · [src/assets/screen_backgrounds.cpp](../src/assets/screen_backgrounds.cpp) · LVGL task*

The **registry of all pictures**: which file goes on which EEZ widget, and the PSRAM cache.

| Function | Does |
|---|---|
| `screen_backgrounds_init()` | Register all files with `sd_service` (splash logo first), and answer EEZ flow image lookups for `S:/...` paths |
| `screen_backgrounds_tick()` | Take decoded pictures from `sd_service` and put them on their widgets |
| `screen_backgrounds_image(path)` | The PSRAM image descriptor for a file, or `nullptr` while not loaded |
| `screen_backgrounds_layer(path, &x, &y)` | Same for a `.lay`, with its position on its canvas |
| `screen_backgrounds_forget(path)` | Free a file's pixels (every widget using it must get another source first) |
| `screen_backgrounds_version()` | Version counter: changes with every loaded file |

Widgets that share a file share its pixels. A file that is not in PSRAM yet falls back to LVGL decoding it from storage.

## product_images

*[include/app/product_images.h](../include/app/product_images.h) · [src/app/product_images.cpp](../src/app/product_images.cpp) · API task + LVGL task*

Downloads each product's JPEG once, decodes it at the smallest JPEGDEC scale that is still large enough, and makes two **cover-cropped** versions with area averaging: the card photo (77 × 96) and the popup photo (108 × 133). A failed download is tried up to 3 times per load; a 404 (no photo) is not retried. Photos stay in PSRAM until restart.

## memory_stats

*[src/dashboard/memory_stats.cpp](../src/dashboard/memory_stats.cpp) · any task*

`memory_stats_read(&stats)` fills used and total bytes for PSRAM, internal RAM, the running firmware (vs. its partition) and the LittleFS partition. Used by the dashboard and the memory uplink.

## craft_money

*[src/app/craft_money.cpp](../src/app/craft_money.cpp)*

| Function | Example |
|---|---|
| `craft_format_money(cents, ...)` | `120000` → `R 1 200`, `58150` → `R 581.50` |
| `craft_format_amount(cents, ...)` | `58150` → `581.50` (for form fields) |
| `craft_parse_money(text, &cents)` | `"581.50"`, `"581,5"` or `"581"` → cents; `false` for anything else |

## app_keyboard

*[src/app/app_keyboard.cpp](../src/app/app_keyboard.cpp)*

`app_keyboard_create(parent, height = 270)` makes the one on-screen keyboard style used everywhere: LVGL's keyboard, full width, at the bottom of the screen. User creation and user search use a height of 260.
