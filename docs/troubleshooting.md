# Troubleshooting

Find the symptom, check the serial log (115200 baud) for the message shown, and follow the fix. Messages are quoted as the firmware prints them.

- [Build and upload](#build-and-upload)
- [Start-up and screen](#start-up-and-screen)
- [Pictures](#pictures)
- [Touch](#touch)
- [Learners and dashboards](#learners-and-dashboards)
- [RFID and the lesson](#rfid-and-the-lesson)
- [Power sensors and battery %](#power-sensors-and-battery-)
- [Temperature](#temperature)
- [GPS and clock](#gps-and-clock)
- [WiFi](#wifi)
- [Craft shop and shop dashboard](#craft-shop-and-shop-dashboard)
- [LoRaWAN](#lorawan)
- [Memory](#memory)

---

## Build and upload

| Symptom / message | Cause | Fix |
|---|---|---|
| `patch_lvgl_gif.py: '#define MAX_WIDTH 480' not found ...; check the new LVGL version` | The LVGL version changed and the GIF patch no longer matches | Keep `lvgl/lvgl@9.5.0`, or update the script for the new LVGL source |
| `patch_lvgl_gif.py: ... AnimatedGIF.h not found; did the LVGL folder move?` | Libraries not downloaded yet, or the LVGL layout changed | Build again (PlatformIO downloads libraries first); otherwise update the path in the script |
| `'struct _objects_t' has no member named ...` | EEZ code from another branch, or a widget renamed in EEZ | Check out the matching EEZ branch and copy the generated code again; or fix the C++ that uses the old name |
| `load_env.py: LORA_APP_KEY in .env must be 32 hex digits` (or `LORA_DEV_EUI ... 16 hex digits`) | A LoRaWAN value in `.env` is too short, too long or has a non-hex character | Copy the value again from ChirpStack; EUIs are 16 hex digits, keys 32 |
| `load_env.py: .env line N has no '='` | A line in `.env` is not `NAME=value` | Fix or remove that line; comments start with `#` |
| `load_env.py: no .env found; LoRaWAN is off` | No `.env` file in the project folder | Not an error: the build works without LoRaWAN. Copy `.env.example` to `.env` and fill it in to use LoRaWAN |
| `uploadfs` fails with a size error | `sd/` is larger than the ~9.9 MB partition | Shrink or remove files |
| Upload cannot connect | Wrong port, or board not in download mode | Use the USB-C UART port; hold BOOT while pressing RESET; close any open serial monitor |
| First build is very slow | PlatformIO downloads the platform and libraries | Normal, only the first time |

## Start-up and screen

| Symptom / message | Cause | Fix |
|---|---|---|
| Black screen, `[Display] CrowPanel DSI display startup failed` | Panel did not start | Check the display ribbon cable; power-cycle |
| `[Display] LVGL partial draw-buffer allocation failed` | Not enough internal RAM | Something new uses too much internal RAM; move it to PSRAM |
| Splash stays for about 60 s | It waits for the craft shop's first load (server slow or photos many), or a picture hangs | Normal on a slow network. `[Splash] Done after N ms` shows the time. Check the `[API]` and `[SD]` lines. |
| Device opens on the dashboard instead of the app | `DEVELOPER_MODE=1` | Set it to `0` and rebuild |
| Screen goes dimmer after a while | Normal: dims to 80 % after 10 min without touch | First touch wakes it (that touch is ignored on purpose) |
| `[LVGL] Failed to create LVGL task` | Out of memory at start-up | Check what was added recently |

## Pictures

| Symptom / message | Cause | Fix |
|---|---|---|
| Screens have no pictures, `[Storage] No pictures in flash / run 'pio run -t uploadfs' once` | Picture partition empty | `pio run -t uploadfs` |
| One picture missing, `[SD] Could not load background S:/assets/...` | File missing, wrong name, progressive JPG, or > 4 MB | Check the file and its registration in `screen_backgrounds.cpp`; save as baseline JPG |
| Picture from an old version still shows | `sd/` changed but not uploaded | `pio run -t uploadfs` |
| With `ASSETS_ON_SD_CARD=1`: `[SD] Mount failed: ...` | No card, wrong format, bad contact | FAT32 card, files at `/assets/...` on the card root; reseat the card. Five attempts are made. |
| Tutorial screen shows a still image instead of animation | GIF could not be opened (too wide without the patch, or no memory) | Make sure the GIF patch ran during the build; check LVGL memory |

## Touch

| Symptom / message | Cause | Fix |
|---|---|---|
| `[Touch] CrowPanel GT911 touch controller is unavailable` | Touch chip not answering on I2C | Check the touch ribbon; power-cycle |
| `[I2C] I2C initialization failed; touch may be unavailable` | I2C bus could not start | Check for a short on SDA/SCL (GPIO 45/46), for example from a sensor wired wrong |
| Touch stops for a second now and then | Repeated I2C errors: after 5 failures touch pauses 1 s | Look for a bad sensor on the same bus (INA226/INA260) |
| A button does not react to the first touch | The screen was dimmed; the first touch only wakes it | Normal |

## Learners and dashboards

| Symptom | Cause | Fix |
|---|---|---|
| Learners are gone after an update | Full flash erase, or the `nvs` partition moved | Only `pio run -t erase` or a changed `partitions.csv` does this; normal uploads keep them |
| `[Users] Storage unavailable; learners will not survive a restart` | NVS could not be opened | Flash problem; try a full erase (loses all settings) |
| Confirm is greyed out on User creation | Name or avatar missing | Type a name and pick an avatar |
| New learner not added, `[Users] Learner list is full` | 12 learners already | No delete function yet; erase NVS to start over |
| No Dashboard button on Profile / Shop | The selected learner is not an admin | Select or create an admin learner ("Admin (dashboards)" ticked) |
| "Wrong PIN, try again" | Wrong PIN | Try again; after 5 wrong tries in a row a wait starts |
| "Too many wrong tries: wait N s" | Lock-out after 5 or more wrong tries (30 s, growing to 15 min) | Wait; tries during the wait do not count. A restart does not skip it |
| PIN forgotten | – | Build once with `RESET_DASHBOARD_PIN=1`, choose a new PIN, then build again with 0 ([dashboards.md](dashboards.md#forgotten-pin)) |
| "Saving the PIN failed" or `[PIN] NVS unavailable; the dashboards cannot be unlocked` | NVS could not be written or opened | Flash problem; try a full erase (loses all settings) |

## RFID and the lesson

| Symptom / message | Cause | Fix |
|---|---|---|
| `[RFID] Reader 2: not found (SS GPIO10, version 0x00)` (or `0xFF`) | Reader not answering | Check 3V3, GND, the SS wire and the shared SCK/MOSI/MISO. Version `0x00`/`0xFF` means no chip on the bus. |
| `[RFID] Reader 1: set up again ...` | Reader came back after a power dip or re-plug | Normal; check the power supply if it happens often |
| A piece shows as "Unknown tag" | Its UID is not in `known_tags[]` | Copy the UID from the log into `rfid.cpp` |
| Piece seems to be lifted and placed again by itself | Tag at the edge of the field | Centre the piece over the reader; check the piece's tag position |
| Lesson does not react to a right piece | The side pieces are not on their readers, or the piece was already lying there when the question appeared | Lay out the whole sum; lift and place the answer again |
| Lesson stuck on "Take all the tiles off the readers!" | A piece (or unknown tag) is still on a reader | The slot in red shows which reader; remove it |
| Readers swapped (left/right) | Wiring order | Reader 1 = SS GPIO 28 = left, 2 = GPIO 10 = middle, 3 = GPIO 9 = right |

## Power sensors and battery %

| Symptom / message | Cause | Fix |
|---|---|---|
| `[INA226 solar] Not found at 0x40 / check SDA, SCL, VCC, GND and A0/A1` | Solar sensor missing or wrong address | Check wiring; A0 and A1 to GND for 0x40 |
| `[INA260 battery] Not found at 0x41 ...` | Battery sensor missing or address not set | Solder the A0 jumper closed (A0 to VS) for 0x41 |
| `[INA260 battery] Chip at 0x41 is not an INA260 (id ...)` | Another chip at that address | Check which board is wired there |
| `... / OVER RANGE` | Current above the sensor's maximum (0.8 A solar, 15 A battery) | Check the load; for the solar sensor a bigger `INA_MAX_CURRENT_A` needs a smaller shunt |
| Battery current has the wrong sign (discharging shown while charging) | INA260 Vin+ and Vin− swapped compared to what the firmware expects | The battery must be on **Vin+** and the power manager on **Vin−**; see [hardware.md](hardware.md#page-1-power-circuit) |
| Battery % shows `--%` | No reading from the INA260 yet | See above |
| Battery % seems wrong after a long time off | The gauge starts from the saved value and the voltage | It corrects itself; after a full charge it is set to 100 %. `[Battery] Start at ...` explains the start value. |
| Battery % stays at the same value while charging | By design the voltage is not used while charging; only the counted current is | Normal; it reaches 100 % when charging tapers off |

## Temperature

| Symptom / message | Cause | Fix |
|---|---|---|
| `[DS18B20] Not found on GPIO53 / check data, 3V3, GND and 4.7k pull-up` | Sensor missing or no pull-up | Add a 4.7 kΩ resistor from data to 3V3 |
| `[DS18B20] Read failed / CRC error or sensor lost` | Noisy line or long cable | Shorter cable, stronger pull-up (2.2 kΩ) |
| LoRa status "Temperature not sent / no current DS18B20 reading" | No fresh reading from the sensor | See the two rows above; no temperature uplink is sent until the sensor works |

## GPS and clock

| Symptom / message | Cause | Fix |
|---|---|---|
| `No valid NMEA / check UART and baud rate` | No data from the GPS for 10 s | GPS TX to GPIO 48; 9600 baud; power to the module |
| `No fresh fix / move antenna outdoors` | Data arrives, no position | Give the antenna a clear view of the sky; a cold start takes minutes |
| Clock shows `--:--:--`, "Waiting for GPS or WiFi" | Neither GPS nor NTP has set the time yet | Wait for a GPS fix, or connect WiFi |
| Time is 2 hours off | The display is SAST (UTC+2) by design | Change `TimeZone` in `time_service.cpp` for another zone |

## WiFi

| Symptom / message | Cause | Fix |
|---|---|---|
| `C6 unavailable / check ESP-Hosted firmware` | The ESP32-C6 does not answer | The C6 needs ESP-Hosted slave firmware compatible with the Arduino core; power-cycle |
| `Not configured / tap WiFi setup` | No saved network | Device dashboard → WiFi setup |
| `Could not connect to X / check the name and password` | Wrong password, or the network is out of reach | Try again; the network is only saved once it works |
| `No saved WiFi in range / looking again in 30 s` | No saved network visible | Move closer, or add a network |
| "Could not look for networks. Tap Refresh, or use Other network." | Scan failed | Refresh; or use "Other network..." and type the name |
| A 5 GHz network does not show | The C6 uses 2.4 GHz | Use a 2.4 GHz network |

## Craft shop and shop dashboard

| Symptom / message | Cause | Fix |
|---|---|---|
| Shop says "The shop is not available: no connection to the server." | No WiFi, no server set, or wrong login | Shop dashboard → Server tab: check the status and the terminal |
| `Not configured / set the server address` | No URL saved | Server tab → Edit |
| `Wrong email or password (HTTP 401)` | Login wrong | Server tab → Edit |
| "Type the password (needed for a new address or email)." | The password field was left empty while the URL or email changed | Type the password; an empty field only keeps the saved password for the same server and email |
| `Server not reachable (connection refused)` / `(read Timeout)` | Server down, wrong address or port, firewall, or not on the same network | Open `<url>/api/redoc` from a laptop on the same WiFi |
| `Server answered HTTP 404 / check the address` | Address points to something that is not the shop API | Use the base URL without `/api` |
| Cards without photos | Photos still downloading, 404 (no photo), or a progressive JPEG | Server tab terminal: look for `Photo of product N: ...` |
| Photo changed on the server but not on the device | Photos are cached until restart | Restart the device |
| "The server is still busy with the last change" | A request is still running | Wait a moment |
| `X has only N in stock` | Removing more units than there are | Check the count |

## LoRaWAN

See also the status table in [lorawan.md](lorawan.md#status-messages).

| Symptom / message | Cause | Fix |
|---|---|---|
| `Configure LoRaWAN DevEUI and keys in .env` | No `.env`, or it still has the zeros from `.env.example` | Fill in `.env` ([lorawan.md](lorawan.md#keys-in-env)), build and flash again |
| `LoRa radio init failed (...) / check module wiring` | SX1262 not answering | Check the HSPI pins (2–5), RESET 25, BUSY 49, IRQ 50 and 3V3 |
| `ChirpStack join failed at SF7 (...) / retrying` repeatedly | No gateway in range, wrong keys/EUI, wrong MAC version in the device profile, or old nonces | Check the gateway's live frames in ChirpStack; check the keys; device profile LoRaWAN 1.1.0 EU868; flush OTAA nonces after a full erase |
| Joins get slower and slower | Back-off doubles after each failed join (up to 24 h) | Restart the device after fixing the cause |
| `... queued / airtime limit, sending in N s` | Airtime budget used | Normal; wait, or increase `LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR` (never above 36 000) |
| ChirpStack shows `unexpected length` errors | Payload format and formatter differ | Paste the current `payload_formatter.js` into the device profile |
| No downlinks | Downlinks only come in the RX windows after an uplink | Normal for Class A |

## Memory

| Symptom / message | Cause | Fix |
|---|---|---|
| MEMORY card shows PSRAM in red (> 85 %) | Too many or too large pictures, GIFs, or a leak | Crop pictures; check the `[LVGL] free ...` line over time for a steady drop |
| `Loading: out of memory` on the Server tab | PSRAM too full to load the shop data | Same as above |
| `[LVGL] ... fragmentation` high and growing | Many create/delete cycles of large objects | Restart; look for widgets created on every tick |
| `***ERROR*** A stack overflow in task xxx` | Task stack too small | Raise the stack in its `xTaskCreate` |
