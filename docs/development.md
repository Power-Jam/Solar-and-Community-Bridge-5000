# Development guide

How to work on this code: the conventions it follows, step-by-step recipes for common changes, the git workflow, and the list of known gaps.

- [Code conventions](#code-conventions)
- [Recipes](#recipes)
  - [Add a background service (sensor, connection)](#add-a-background-service-sensor-connection)
  - [Show a value on the device dashboard](#show-a-value-on-the-device-dashboard)
  - [Add or change an app screen](#add-or-change-an-app-screen)
  - [Add a lesson](#add-a-lesson)
  - [Save something new per learner](#save-something-new-per-learner)
  - [Add an avatar shop item](#add-an-avatar-shop-item)
  - [Other common changes](#other-common-changes)
- [Git workflow](#git-workflow)
- [Debugging tips](#debugging-tips)
- [Known gaps and ideas](#known-gaps-and-ideas)
- [Future work](#future-work)

---

## Code conventions

The existing code is consistent. New code should look the same.

### Structure

- **One module = one `.h` in `include/<layer>/` + one `.cpp` in `src/<layer>/`.** The include paths are set in `platformio.ini`, so includes have no folder: `#include "wifi_service.h"`.
- **Public functions have the module's prefix:** `wifi_scan()`, `api_reload()`, `lora_service_info()`.
- **Everything else is in an anonymous `namespace { }`** in the `.cpp`. Nothing private leaks out.
- **A module has `xxx_init()`** (called once from `setup()`) and, if it needs the LVGL loop, **`xxx_tick()`** (called from `lvgl_task` in `main.cpp`).
- Headers use `#pragma once` (older ones use include guards) and a short `/** ... */` comment per function saying what it does and from which task it may be called.

### Naming

| Kind | Style | Example |
|---|---|---|
| Functions, variables | `snake_case` | `load_backgrounds()`, `shown_version` |
| Constants | `PascalCase` `constexpr` | `ReadIntervalMs`, `MaxUsers` |
| Types, enums | `PascalCase` | `InaReading`, `LoraUplink::Gps` |
| Hardware settings | `UPPER_CASE` `#define` in `board_config.h` | `LORA_SF` |
| Units in names | suffix | `_ms`, `Ms`, `_dbm`, `_mah`, `_percent` |

### Rules that matter

1. **Only the LVGL task touches LVGL or EEZ objects.** Background tasks publish data; the LVGL task picks it up. See [architecture.md](architecture.md#how-tasks-talk-to-each-other).
2. **Never block the LVGL task.** No `delay()`, no network, no file reads on it. Queue a command to a service task instead.
3. **Big allocations go in PSRAM** (`ps_malloc`, `heap_caps_malloc(..., MALLOC_CAP_SPIRAM)`). Internal RAM is for DMA and stacks.
4. **Fixed-size buffers** with `strlcpy` / `snprintf`, not `String`, for anything kept or shared.
5. **Fail softly.** A missing sensor, a failed mount or no WiFi must never stop the rest of the device. Show the reason on the dashboard and in the serial log, and retry later.
6. **Log with a prefix:** `Serial.printf("[Module] ...\n")`. Log changes and errors, not every loop.
7. **Comments say why**, in plain English, next to the code they explain. The code already says what.
8. **Do not edit generated EEZ files** (`src/eez/`, `include/eez/`).
9. **Keep NVS compatible.** Never change the layout of a saved struct. Add a new key instead (see [Save something new per learner](#save-something-new-per-learner)).
10. **Hardware values belong in `board_config.h`**, feature switches in `platformio.ini`.

### Thread-safe sharing, in short

```cpp
// Snapshot (the service writes, anyone reads a copy):
portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
Reading latest; bool latest_valid;

void publish(const Reading &r) {            // service task
    portENTER_CRITICAL(&lock); latest = r; latest_valid = true; portEXIT_CRITICAL(&lock);
}
bool my_service_latest(Reading *out) {      // any task
    portENTER_CRITICAL(&lock); *out = latest; bool ok = latest_valid; portEXIT_CRITICAL(&lock);
    return ok;
}
```

Keep critical sections tiny: copy, then leave. Never call `Serial`, I2C or LVGL inside one.

---

## Recipes

### Add a background service (sensor, connection)

Example: a light sensor.

1. **Pins and settings** in `include/board_config.h`:
   ```c
   #define LIGHT_GPIO_DATA 54
   ```
2. **Header** `include/services/light_service.h`:
   ```cpp
   #pragma once
   /** Start the light sensor task. */
   void light_service_init();
   /** The latest reading in lux; false while there is none. Any task. */
   bool light_service_latest(float *lux);
   ```
3. **Implementation** `src/services/light_service.cpp`: a task that reads every N seconds and publishes a snapshot (see the template above; `temp_service.cpp` is a short, complete example).
   ```cpp
   void light_service_init() {
       if (xTaskCreate(light_task, "light", 4096, nullptr, 1, nullptr) != pdPASS) {
           Serial.println("[Light] Unable to start task");
       }
   }
   ```
4. **Start it** in `setup()` in `main.cpp`, with the other background services (before `display_init()`).
5. **Show it** on the dashboard (next recipe), send it over LoRa ([lorawan.md](lorawan.md#adding-a-new-uplink-type)), or both.
6. Add it to the tables in [services.md](services.md), [hardware.md](hardware.md) and [architecture.md](architecture.md#tasks).

### Show a value on the device dashboard

In [src/dashboard/landing_screen.cpp](../src/dashboard/landing_screen.cpp):

1. Create the label in `landing_screen_init()`, on one of the cards (use `create_card()` and `add_label()` for the same look).
2. Add an `update_xxx()` function that reads the service (snapshot or mailbox) and sets the label. Limit how often it runs (once a second is plenty), like `update_temperature()`.
3. Call it from `landing_screen_tick()`.

The screen is 1024 × 600 and already full, so you may have to rearrange cards.

### Add or change an app screen

1. Design it in the **EEZ project** (see [ui-and-assets.md](ui-and-assets.md#eez-studio-workflow)), following the [design conventions](ui-and-assets.md#design-conventions): flat shapes and text in EEZ, only real pictures as cropped files, button icons as `.lay`.
2. Build and copy the generated code.
3. Register pictures in `screen_backgrounds.cpp` and put the files in `sd/assets/`.
4. If the screen needs behaviour the flows cannot do, add a module in `src/app/` (or `src/services/` if it is mostly data):
   ```cpp
   void my_screen_init() {   // call from setup() after ui_init()
       lv_obj_add_event_cb(objects.my_screen, on_load, LV_EVENT_SCREEN_LOAD_START, nullptr);
   }
   void my_screen_tick() {   // call from lvgl_task after ui_tick(), if needed
   }
   ```
5. If it has a nav bar, add its battery buttons to `indicators[]` in `battery_indicator.cpp` and its avatar images to `nav_avatars[]` in `users_service.cpp`. Add `NAV_BAR_IMAGES(screen)` in `screen_backgrounds.cpp`.
6. `pio run -t upload` and `pio run -t uploadfs`.

### Add a lesson

Lesson 1 is the model ([lesson-1.md](lesson-1.md)).

1. Build the steps as panels on the level screen in EEZ, with `currentPanel` choosing the panel and a Next button whose flow adds 1. The last step's flow completes the level (adds coins, raises `highestUnlockedLevel`).
2. Generate the picture list for its tiles (like `include/assets/lesson1_backgrounds.inc`) and add it to `screen_backgrounds.cpp`.
3. Write the logic. Either generalise `lesson_service.cpp` (the step constants, `tiles[]` and `questions[]` are the lesson-specific part), or add a `lesson2_service.cpp` that only acts when `currentLevel == 2`.
4. Reuse `lesson_effects` for the progress bar, reveal, red flash and pop-in.
5. Reuse `rfid_piece_on()`. New piece types need a tag UID in `known_tags[]` and a value in `RfidPiece`.

### Save something new per learner

Learners are saved as a fixed struct (`Store`) under the key `store`. **Do not add fields to `Store`**: its size would change, and every saved learner would fail to load.

Do what the avatar items and admin rights did: keep the new data in its **own array per learner, under its own key**.

```cpp
struct Streaks { uint16_t days[MaxUsers]; };
Streaks streaks{};
// load():
if (preferences.getBytes("streaks", &streaks, sizeof(streaks)) != sizeof(streaks)) streaks = Streaks{};
// on change:
preferences.putBytes("streaks", &streaks, sizeof(streaks));
```

Reset the learner's slot in `on_confirm()` when a new learner is created.

### Add an avatar shop item

The 12 items are fixed in [src/app/avatar_shop.cpp](../src/app/avatar_shop.cpp) and in the shop's background picture (`avatar-shop-background.jpg` has the cards baked in).

1. Add a card in the EEZ avatar shop page (`avatar_shop_item_13__card`, with its badge and label).
2. Add `SHOP_ITEM(13, Group)` to `shop_items[]` and raise `ItemCount`. Items are stored as 16-bit masks, so **16 items is the maximum** without changing the saved format.
3. Add the pictures: `shop/item-13.jpg`, `shop/item-13-outfit.jpg` and `figure/item-13.lay` (plus `-seated` or `-back` variants if needed), and register them in `screen_backgrounds.cpp`.
4. Update the background picture with the new card.

### Other common changes

| Change | Where |
|---|---|
| Dashboard PIN | On the device: **Change PIN** in the PIN dialog. Forgotten: one build with `RESET_DASHBOARD_PIN=1` ([dashboards.md](dashboards.md#forgotten-pin)) |
| LoRaWAN keys | `.env` (copy of `.env.example`), then build and flash again ([lorawan.md](lorawan.md#keys-in-env)) |
| Developer mode | `DEVELOPER_MODE` in `platformio.ini` |
| Time zone | `TimeZone` in `time_service.cpp` (POSIX format, for example `"SAST-2"`, `"CET-1CEST,M3.5.0,M10.5.0/3"`) |
| Screen dim time / brightness | `BLIGHT_*` in `board_config.h` |
| Battery size | `BATTERY_CAPACITY_MAH` in `board_config.h` |
| LoRa interval | `LORA_AUTO_MINUTES` in `board_config.h` (mind the airtime) |
| Avatar item price | `Price` in `avatar_shop.cpp` |
| Lesson reward coins | The EEZ flow of the Complete Level button (and `RewardCoins` for the reward card) |
| Max learners | `MaxUsers` in `users_service.cpp` is tied to the saved format and to 12 rows in EEZ: changing it needs a migration |
| Splash maximum | `MaxDurationMs` in `splash_screen.cpp` |
| RFID tag of a piece | `known_tags[]` in `rfid.cpp` |
| Money format | `craft_money.cpp` |

---

## Git workflow

- **`main`** is the stable branch. Work is done on a **feature branch** (for example `Feature_LoRa`, `feature-shop`, `fix-first-level`) and merged into `main` with a **pull request** on GitHub (`Power-Jam/Solar-and-Community-Bridge-5000`).
- If the screens changed, use the **same branch name** in the EEZ project repository, and merge both.
- Commit messages are short and say what changed ("add automatic messages LoRa", "change startup-sequence").
- **What goes in git:** source code, `sd/` assets, `platformio.ini`, `partitions.csv`, `.env.example`, `scripts/` (anything the build uses automatically), `chirpstack/`, `docs/`.
- **What does not go in git:** `.env` (the LoRaWAN keys), `.pio/` (build output), VS Code local files, and `tools/` (local helper scripts). See `.gitignore`.
- Before merging: build without warnings, flash a real board, check the serial log for errors, and if `sd/` changed, run `uploadfs` and look at every changed screen.
- **Before a release:** set `DEVELOPER_MODE=0`, make sure `RESET_DASHBOARD_PIN` is 0, and check that `.env` holds this device's own LoRaWAN keys (the build log says `load_env.py: LoRaWAN values loaded from .env`).

---

## Debugging tips

- **Serial log first.** Every module logs with its prefix; see [getting-started.md](getting-started.md#serial-monitor) and [troubleshooting.md](troubleshooting.md).
- **Crash with a backtrace:** install the ESP Exception Decoder extension, or run `pio device monitor --filter esp32_exception_decoder`. A core dump is also stored in the `coredump` partition.
- **Stack overflow** (`***ERROR*** A stack overflow in task xxx`): raise that task's stack in its `xTaskCreate`. The LVGL task prints its stack high-water mark once at start-up.
- **Out of memory:** watch `[LVGL] free ... largest block ...` every 30 s, and the MEMORY card. Big new pictures and GIFs are the usual cause.
- **UI looks frozen:** something is blocking the LVGL task. Look for a network call, a long loop, or a `delay()` in a tick or event callback.
- **Developer mode** (`DEVELOPER_MODE=1`) opens straight on the device dashboard: the fastest way to see every sensor, the readers and LoRa at once.
- **RFID:** put a piece on a reader and watch `[RFID] Reader 2: Sun placed (UID 6BC7223E)`. The dashboard shows the same.
- **API:** the shop dashboard's Server tab shows every request with status and time.
- **LoRa:** the LoRa page shows the last 40 messages; ChirpStack's device "LoRaWAN frames" tab shows what arrived.

---

## Known gaps and ideas

| Area | Gap |
|---|---|
| Lessons | Only Lesson 1 has logic; Level 2 is an empty screen; the other chapters have no lessons |
| Energy overview | **Not yet connected to the AI dashboard.** The chart values, "Sessions possible" and "Remaining battery life" come from the EEZ design, not from real data. They should come from the AI dashboard as a **downlink over LoRa** (see [Future work](#future-work)). |
| Learners | No way to delete or rename a learner, or to change admin rights, on the device; at most 12 |
| Audio | Driver and playback path exist, but no screen plays a sound and there is no `/audio/demo.wav` in `sd/` |
| Over-the-air updates | A second app partition (`app1`) exists, but there is no OTA code yet |
| Security | WiFi and shop passwords are stored unencrypted in NVS (NVS encryption is off); the shop API uses plain HTTP with Basic auth. (The LoRaWAN keys are in `.env`, outside git; the dashboard PIN is hashed and has a lock-out.) |
| Shop | Editing a product with a description over 511 characters shortens it on the server; product photos only refresh after a restart |

---

## Future work

### Downlink from the AI dashboard for the energy overview

The energy overview is not yet connected to the AI dashboard. The plan is that the AI dashboard sends its prediction to the device as a **LoRaWAN downlink**, so the screen shows real values instead of the values from the design.

What exists now:

- The device sends battery %, temperature, GPS and memory to ChirpStack as uplinks ([lorawan.md](lorawan.md#uplinks)). The AI dashboard can use these as its input.
- Downlinks already arrive on the device, but it only shows them on the device dashboard and the LoRa page; it does nothing with them ([lorawan.md](lorawan.md#downlinks)).
- The energy overview's time axis is live, but the chart line and the cards **Sessions possible** and **Remaining battery life** come from the EEZ design (flow variables `sessionsPossible` and `remainingBatteryLife`).

What still has to be built:

1. **Choose a payload format** for the prediction: for example a battery % for each hour ahead, the number of sessions possible and the remaining battery life. Keep it small: at SF7 in EU868 a downlink can carry roughly 220 bytes, and fewer bytes means less airtime.
2. **AI dashboard:** send the prediction through ChirpStack as a downlink on its own FPort, using ChirpStack's API (queue a downlink for the device). Add a decoder for it in [chirpstack/payload_formatter.js](../chirpstack/payload_formatter.js) (`encodeDownlink`) if you want to queue it as JSON.
3. **Device, `lora_service`:** recognise that FPort, check the length, and publish the decoded values in a thread-safe way, like the other mailboxes and snapshots ([architecture.md](architecture.md#how-tasks-talk-to-each-other)). Never touch LVGL from the LoRa task.
4. **Device, `energy_overview`:** in the LVGL task, read the latest prediction and fill the chart and the two cards. Show something sensible when no prediction has arrived yet, or when it is old.
5. **Timing:** the device is Class A, so a downlink only arrives right after one of its uplinks. With the automatic uplinks every `LORA_AUTO_MINUTES` minutes, a queued prediction reaches the device within one interval.
6. **Docs:** describe the new FPort and payload in [lorawan.md](lorawan.md#payload-formats), and update this section, the energy overview in [user-guide.md](user-guide.md#energy-overview) and the status table in the [README](../README.md).

