# LoRaWAN and ChirpStack

The device sends its battery %, temperature, GPS position and memory use over **LoRaWAN** to a **ChirpStack** network server. This works without WiFi or internet at the device: only a LoRaWAN gateway within range is needed.

*Code: [src/services/lora_service.cpp](../src/services/lora_service.cpp) · decoder: [chirpstack/payload_formatter.js](../chirpstack/payload_formatter.js) · settings: [include/board_config.h](../include/board_config.h) · keys: `.env` ([.env.example](../.env.example), [scripts/load_env.py](../scripts/load_env.py))*

- [Radio settings](#radio-settings)
- [Setting up ChirpStack](#setting-up-chirpstack)
- [Joining](#joining)
- [Uplinks](#uplinks)
- [Payload formats](#payload-formats)
- [The payload formatter](#the-payload-formatter)
- [Airtime and duty cycle](#airtime-and-duty-cycle)
- [Downlinks](#downlinks)
- [Nonces and a full erase](#nonces-and-a-full-erase)
- [Status messages](#status-messages)
- [Adding a new uplink type](#adding-a-new-uplink-type)

---

## Radio settings

| Setting | Value | Where |
|---|---|---|
| Module | Core1262 (Semtech SX1262), TCXO 1.8 V | `LORA_TCXO_VOLTAGE` |
| Library | RadioLib 7.8.1 | `platformio.ini` |
| LoRaWAN version | **1.1**, OTAA, Class A | `beginOTAA` with both NwkKey and AppKey |
| Region | EU868, transmit power capped | `capped_eu868()` |
| Max transmit power | 10 dBm | `LORA_TX_POWER_MAX_DBM` |
| Spreading factor | SF7 (DR5), fixed, for joins and uplinks | `LORA_SF` |
| ADR | **Off** | `node.setADR(false)` |
| Channel | **One** channel: 868.3 MHz | `LORA_CHANNEL_INDEX = 1` |
| RX1 | Same frequency as the uplink | |
| Own airtime limit | 20 s per hour | `LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR` |
| Automatic uplinks | Every 1 minute, all four types | `LORA_AUTO_MINUTES` |

**Why one channel?** Every channel except the chosen EU868 default channel is removed **before every join and every uplink**. That includes the extra channels ChirpStack sends in the join accept (CFList) or later with MAC commands. The device therefore always transmits on 868.3 MHz. This suits a single-channel gateway or a gateway listening on few channels.

**Why ADR off?** The gateway is close (RSSI about −60 dBm), so SF7 always works, and a fixed SF keeps the airtime predictable. ChirpStack cannot move the device to a slower SF. The data rate is set again before every uplink in case a MAC command changed it.

The legal background for the power and airtime limits is in [hardware.md](hardware.md#lora-radio-and-legal-limits).

## Setting up ChirpStack

The formatter is written for **ChirpStack v4**.

1. **Device profile**
   - Region: **EU868**
   - MAC version: **LoRaWAN 1.1.0**
   - Regional parameters revision: the one ChirpStack offers for LoRaWAN 1.1.0
   - Supports OTAA: **yes**; Class B/C: no
   - ADR algorithm: any (the device ignores ADR)
   - **Codec → JavaScript functions:** paste the contents of [chirpstack/payload_formatter.js](../chirpstack/payload_formatter.js)
2. **Application** → **Add device**
   - Device EUI: the value of `LORA_DEV_EUI`
   - Join EUI: the value of `LORA_JOIN_EUI` (all zeros is allowed)
   - Device profile: the one from step 1
3. **OTAA keys** of the device:
   - **Application key** = `LORA_APP_KEY`
   - **Network key** = `LORA_NWK_KEY`
4. Make sure a gateway on EU868 can hear 868.3 MHz at SF7 and is connected to this ChirpStack.

### Keys in `.env`

The DevEUI, JoinEUI and the two keys are **not** in the repository. They live in a file called `.env` in the project root, which git ignores. The pre-build script [scripts/load_env.py](../scripts/load_env.py) reads it on every build and passes the values to the compiler as `LORA_DEV_EUI`, `LORA_JOIN_EUI`, `LORA_APP_KEY` and `LORA_NWK_KEY`.

1. Copy the template: `cp .env.example .env` (or copy it in Explorer).
2. In ChirpStack, generate or copy the DevEUI and the two 128-bit keys of the device (see [Setting up ChirpStack](#setting-up-chirpstack)).
3. Fill them in:
   ```
   # 16 hex digits each
   LORA_DEV_EUI=70B3D57ED0079BC7
   LORA_JOIN_EUI=0000000000000000
   # 32 hex digits each
   LORA_APP_KEY=<application key from ChirpStack>
   LORA_NWK_KEY=<network key from ChirpStack>
   ```
4. Build and flash. The values are compiled in, so after changing `.env` you must build and upload again.

Rules the script checks:

| Field | Length | Notes |
|---|---|---|
| `LORA_DEV_EUI`, `LORA_JOIN_EUI` | 16 hex digits (8 bytes) | MSB first, as ChirpStack shows them |
| `LORA_APP_KEY`, `LORA_NWK_KEY` | 32 hex digits (16 bytes) | MSB first |

- Spaces, colons, dashes, quotes and a `0x` prefix are allowed and removed, so you can paste a key straight from ChirpStack.
- Empty lines and lines starting with `#` are ignored.
- A wrong length, a non-hex character or a line without `=` **stops the build** with a message such as `load_env.py: LORA_APP_KEY in .env must be 32 hex digits`.
- Without a `.env` file the build still works, prints `load_env.py: no .env found; LoRaWAN is off (copy .env.example to .env)`, and all keys are 0.

If the DevEUI or a key is all zeros (no `.env`, or the template values), the LoRa task stops with "Configure LoRaWAN DevEUI and keys in .env". The rest of the device works normally.

> **Never commit `.env`.** Anyone with these keys can pretend to be this device on your ChirpStack. Give every device its own keys; one `.env` per device you flash.

## Joining

```mermaid
sequenceDiagram
    participant D as Device (lora task)
    participant N as NVS (crow-lora)
    participant C as ChirpStack
    D->>N: save DevNonce + 1 (before sending)
    D->>C: Join request (SF7, 868.3 MHz)
    alt join accept
        C->>D: Join accept
        D->>N: save nonces
        D->>D: "Connected to ChirpStack / LoRaWAN 1.1 / SF7"
        D->>C: first automatic uplinks right away
    else no answer / rejected
        D->>D: wait 60 s + random 0–60 s, doubling, max 24 h
    end
```

- The nonce is saved **before** the join is sent, so even a power cut in the middle never reuses a DevNonce. If saving fails, the radio stops (`healthy = false`).
- Join retries back off: 60 s, 120 s, 240 s ... up to 24 hours, each with up to 60 s of random jitter. After a successful join the back-off resets.
- The airtime limit also applies to joins.

## Uplinks

| Type | FPort | When |
|---|---|---|
| Energy (battery %) | 20 | Automatically + **Energy** button |
| Temperature | 10 | Automatically + **Temp** button |
| GPS | 40 | Automatically + **GPS** button |
| Memory | 50 | Automatically + **Memory** button |

- **Automatic:** each type is due every `LORA_AUTO_MINUTES`, counted from the join and from every send of that type (a button press too). The first round goes right after joining. Set `LORA_AUTO_MINUTES 0` for buttons only.
- **Buttons** on the device dashboard's CHIRPSTACK card queue an uplink. Several requests merge into a set and are sent one by one, lowest bit first (Temperature, Energy, GPS, Memory), as airtime allows.
- **Nothing to send:**
  - **GPS:** no fresh fix → "GPS not sent / no fresh GPS fix".
  - **Energy:** no battery % yet → "Energy not sent / no battery charge yet".
  - **Temperature:** no fresh DS18B20 reading → "Temperature not sent / no current DS18B20 reading". No made-up value is ever sent.

  A skipped type is tried again at its next interval.
- **Confirmed uplinks:** no; all uplinks are unconfirmed.

## Payload formats

All values are integers, **big-endian**, scaled to keep packets small.

### FPort 10: temperature (2 bytes)

| Bytes | Type | Value |
|---|---|---|
| 0–1 | int16 | Temperature × 100 (°C) |

Example: 23.45 °C → `09 29`

### FPort 20: battery (1 byte)

| Bytes | Type | Value |
|---|---|---|
| 0 | uint8 | Battery charge, 0–100 % |

Example: 87 % → `57`

### FPort 40: GPS (9 bytes)

| Bytes | Type | Value |
|---|---|---|
| 0–3 | int32 | Latitude × 10 000 000 |
| 4–7 | int32 | Longitude × 10 000 000 |
| 8 | uint8 | Satellites in use; **255 = unknown** |

Example: −25.746, 28.188, 7 satellites → `F0 A7 78 E0 10 CD 25 C0 07`

### FPort 50: memory (16 bytes)

Eight uint16 values in KB, in this order:

| Bytes | Value |
|---|---|
| 0–1, 2–3 | PSRAM used, total |
| 4–5, 6–7 | Internal RAM used, total |
| 8–9, 10–11 | Firmware (app) size, app partition size |
| 12–13, 14–15 | Pictures partition (LittleFS) used, total |

Example: `23 28 80 00 01 5E 02 00 06 72 0C 00 1E DC 27 80`

A total of 0 means that memory is not there (for example the pictures partition is not mounted).

## The payload formatter

[chirpstack/payload_formatter.js](../chirpstack/payload_formatter.js) is a ChirpStack v4 codec (`decodeUplink`). Every result includes `schema_version: 1` and `device_type: "solar"`, which a downstream dashboard (an MQTT dashboard "solar" profile) expects.

| FPort | Decoded |
|---|---|
| 10 | `{"temperature_c": 23.45}` |
| 20 | `{"battery_percent": 87}` |
| 40 | `{"gps": {"fix": true, "latitude": -25.746, "longitude": 28.188, "satellites": 7}}` (no `satellites` when 255) |
| 50 | `{"memory": {"psram": {"used_kb": 9000, "total_kb": 32768, "used_percent": 27.5}, "ram": {...}, "app": {...}, "files": {...}}}` |

A wrong length gives `{"errors": ["unexpected length 2 on FPort 20"]}`, and an unknown port `{"errors": ["unknown FPort 99"]}`.

> If you change a payload in `lora_service.cpp`, change the formatter **in the same commit** and paste the new version into ChirpStack.

## Airtime and duty cycle

After every transmission (join or uplink), the device computes how long it must wait so that, on average, it stays within its allowance:

```
wait = (time on air + 1 ms) × 3 600 000 / allowance_per_hour
```

- The allowance is the **smallest** of: the band's duty cycle, the network's duty cycle (if ChirpStack set one), and `LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR` (20 000 ms).
- With 20 s per hour, a 50 ms uplink means waiting about 9 s before the next one.
- At SF7 a round of four uplinks takes about 46 + 46 + 57 + 67 ms. Once a minute that is ≈ 13 s per hour, well within both the own limit (20 s) and the legal limit (36 s).
- The LoRa page shows "Airtime last hour" (a sliding 60-minute sum) and "Next send: in N s (airtime limit)".
- RadioLib's own duty-cycle check is switched off (`setDutyCycle(false)`); the code above replaces it.

## Downlinks

Downlinks arrive in the RX windows after an uplink (Class A). The device does not act on them. It only shows them:

- on the device dashboard's CHIRPSTACK card ("FPort 5: hello" as text if every byte is printable, otherwise as hex);
- on the LoRa page with count, RSSI and SNR;
- in the log as "Downlink received / ...".

**Planned:** the AI dashboard should send its energy prediction as a downlink, for the energy overview screen. This is not built yet; see [development.md](development.md#downlink-from-the-ai-dashboard-for-the-energy-overview).

## Nonces and a full erase

LoRaWAN 1.1 requires that a device never reuses a DevNonce. The nonces are stored in NVS (`crow-lora/nonces`) and survive firmware updates and `uploadfs`.

After a **full flash erase** (`pio run -t erase`) the device starts counting from 0 again, and ChirpStack rejects its joins as replays. Fix: in ChirpStack, open the device and **flush the OTAA device nonces**. Or delete the device and add it again.

## Status messages

What the CHIRPSTACK card and the log can say:

| Message | Meaning |
|---|---|
| `Starting LoRaWAN...` | Task starting |
| `Joining ChirpStack / LoRaWAN 1.1 / SF7...` | Join request sent |
| `Connected to ChirpStack / LoRaWAN 1.1 / SF7` | Joined |
| `ChirpStack join failed at SF7 (<code>) / retrying` | No join accept; will retry with back-off. `<code>` is a RadioLib status code. |
| `Energy queued / waiting for ChirpStack join` | Button pressed before joining |
| `GPS queued / airtime limit, sending in 8 s` | Waiting for airtime |
| `Sending Memory / waiting for RX windows...` | Transmitting |
| `Memory sent / fPort 50 / RX status 0` | Sent (status > 0 means a downlink came back) |
| `Temperature uplink failed (<code>) / retry with button` | RadioLib error; look up `<code>` in RadioLib's `TypeDef.h` |
| `GPS not sent / no fresh GPS fix` | Nothing to send (Energy and Temperature have similar messages) |
| `Configure LoRaWAN DevEUI and keys in .env` | Keys missing (no `.env` or all zeros); **radio stopped** |
| `LoRa radio init failed (<code>) / check module wiring` | SX1262 not answering; **radio stopped** |
| `LoRaWAN NVS unavailable; radio stopped` | Flash problem |
| `Saved LoRaWAN nonces invalid / radio stopped` | Corrupt nonce data; erase NVS and flush nonces in ChirpStack |
| `LoRaWAN 1.1 / NVS check failed; radio stopped` | Network is not 1.1, or the nonce could not be saved |

A "radio stopped" message needs a fix and a restart.

## Adding a new uplink type

1. Add a value to `LoraUplink` in `lora_service.h`, using the next free bit (`1 << 4`), and add it to `AllUplinks`.
2. Give it a name in `uplink_name()`.
3. Build its payload in `build_uplink()` with a **new FPort** (for example 60). Use `put(uplink, scaled<int16_t>(value, 100))` and keep it small (≤ 16 bytes, the `Uplink` buffer size).
4. Add it to the `schedule[]` list in `radio_task()` if it should go automatically. Every automatic uplink adds airtime: check the airtime sum against `LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR`.
5. Optionally add a button on the dashboard (`uplink_labels[]` / `uplinks[]` in `landing_screen.cpp`).
6. Add a `case` for the new FPort to `payload_formatter.js` and paste it into ChirpStack.
