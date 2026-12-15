# Hardware

All pin numbers and hardware settings live in [include/board_config.h](../include/board_config.h). The display and touch settings for the panel driver are in [include/esp_panel_board_custom_conf.h](../include/esp_panel_board_custom_conf.h).

- [Overview](#overview)
- [Main board](#main-board)
- [Connected parts](#connected-parts)
- [Full pin map](#full-pin-map)
- [Buses](#buses)
- [Wiring diagrams](#wiring-diagrams)
- [Power system and measurement](#power-system-and-measurement)
- [Battery percentage](#battery-percentage)
- [LoRa radio and legal limits](#lora-radio-and-legal-limits)
- [Hardware settings reference](#hardware-settings-reference)

---

## Overview

```mermaid
flowchart LR
    subgraph Power
        PV[Solar panel] --> INA1[INA226<br/>solar sensor<br/>I2C 0x40]
        INA1 --> SPM[Waveshare Solar<br/>Power Manager D]
        BAT[LiPo 3.7 V<br/>10 500 mAh] --> INA2[INA260<br/>battery sensor<br/>I2C 0x41]
        INA2 --> SPM
        SPM --> BOARD
    end
    subgraph BOARD[CrowPanel Advanced 10.1 ESP32-P4]
        P4[ESP32-P4<br/>+ PSRAM] --- LCD[1024x600 MIPI-DSI LCD<br/>EK79007]
        P4 --- TOUCH[GT911 touch]
        P4 --- C6[ESP32-C6<br/>WiFi via ESP-Hosted]
        P4 --- FLASH[16 MB flash]
    end
    P4 -- SPI FSPI --- RFID[3x RC522<br/>RFID readers]
    P4 -- SPI HSPI --- LORA[Core1262<br/>SX1262 LoRa]
    P4 -- UART1 RX --- GPS[GPS module<br/>NMEA 9600]
    P4 -- 1-Wire --- TEMP[DS18B20]
    P4 -- I2C --- INA1
    P4 -- I2C --- INA2
    P4 -- I2S --- AMP[Amplifier + speaker]
```

## Main board

**Elecrow CrowPanel Advanced 10.1" ESP32-P4**

| Part | Details |
|---|---|
| Processor | ESP32-P4 (dual-core RISC-V) with PSRAM |
| Display | 10.1", 1024 × 600, MIPI-DSI (2 lanes, 1000 Mbps per lane), EK79007 controller, RGB565 |
| Touch | GT911 capacitive, on the shared I2C bus (address 0x5D or 0x14, both are tried) |
| Backlight | PWM on GPIO 31, 30 kHz, 10-bit |
| WiFi | ESP32-C6 co-processor, connected over SDIO with **ESP-Hosted**. The C6 must run ESP-Hosted slave firmware (factory default on this board). |
| Flash | 16 MB, see [partitions](architecture.md#flash-partitions) |
| micro-SD slot | SDMMC slot 0, used only with `ASSETS_ON_SD_CARD=1`, 1-bit mode |

### Display timing

| Setting | Value |
|---|---|
| Pixel clock | 51 MHz |
| HPW / HBP / HFP | 70 / 160 / 160 |
| VPW / VBP / VFP | 10 / 23 / 21 |
| LCD reset | GPIO 41 |
| LCD power | GPIO 29 |

### Backlight behaviour

- Normal brightness: `BLIGHT_ACTIVE_PERCENT` (100 %).
- After `BLIGHT_DIM_AFTER_MS` (600 000 ms = **10 minutes**) without a touch it dims to `BLIGHT_DIM_PERCENT` (80 %).
- The first touch on a dimmed screen only wakes it. That touch is **not** passed on to the UI, so a learner cannot press a button by accident while waking the screen.

## Connected parts

| Part | Job | Bus | Driver code |
|---|---|---|---|
| 3 × **RC522 (MFRC522)** RFID readers | Detect which game piece lies on each of the three spots | SPI (FSPI), shared SCK/MOSI/MISO, own chip select | [src/drivers/rfid.cpp](../src/drivers/rfid.cpp) |
| **INA226** + 0.1 Ω shunt | Measure solar panel voltage, current and power (max 0.8 A) | I2C 0x40 | [src/services/ina_service.cpp](../src/services/ina_service.cpp) |
| **INA260** (built-in 2 mΩ shunt) | Measure battery voltage, current and power (up to 15 A); basis for the battery % | I2C 0x41 | same |
| **DS18B20** | Temperature | 1-Wire on GPIO 53 (needs a 4.7 kΩ pull-up to 3V3) | [src/services/temp_service.cpp](../src/services/temp_service.cpp) |
| **GPS module** (NMEA) | Position and time | UART1, RX only, 9600 baud | [src/services/gps_service.cpp](../src/services/gps_service.cpp) |
| **Core1262** (SX1262) LoRa module | LoRaWAN uplinks to ChirpStack, EU868 | SPI (HSPI), its own bus | [src/services/lora_service.cpp](../src/services/lora_service.cpp) |
| **I2S amplifier** + speaker | Audio (present, not used yet) | I2S | [src/services/audio_service.cpp](../src/services/audio_service.cpp) |
| **Solar panel** 12 V, 20 W | Energy source | – | – |
| **Waveshare Solar Power Manager (D)**, Rev 2.0 | Charges the battery from the panel (to 4.2 V) and powers the system. Solar input 6–24 V, output 5 V / 3 A | – | – |
| **Latching push switch** S1 (SPST, push on / push off) | Main power switch in the 5 V line to the board | – | – |
| **LiPo pouch cell** 3.7 V, 10 500 mAh (type 1060110) | Energy storage | – | – |

### RFID game pieces

The lesson uses five physical pieces. Each holds an RFID tag with a known UID ([src/drivers/rfid.cpp](../src/drivers/rfid.cpp), `known_tags`):

| Piece | Tag UID |
|---|---|
| Solar panel | `7AAF1F3E` |
| Light bulb | `62DF203E` |
| Sun | `6BC7223E` |
| Battery | `636D213E` |
| House | `C41C213E` |

To **replace a tag**: put the new tag on a reader, read its UID from the serial log (`[RFID] Reader 1: Unknown tag placed (UID ...)`), and change the UID in `known_tags`. The device dashboard also shows the UID of whatever lies on each reader.

Readers 1, 2 and 3 are the **left, middle and right** spot of the lesson pictures. The game layout must place them in that order.

## Full pin map

| GPIO | Function | Notes |
|---|---|---|
| 2 | LoRa SCK | HSPI |
| 3 | LoRa MOSI | HSPI |
| 4 | LoRa MISO | HSPI |
| 5 | LoRa CS (NSS) | |
| 6 | RFID MOSI | FSPI, shared by the 3 readers |
| 7 | RFID SCK | FSPI, shared |
| 8 | RFID MISO | FSPI, shared |
| 9 | RFID reader 3 SS | |
| 10 | RFID reader 2 SS | |
| 14–19, 32 | WiFi (ESP32-C6, SDIO, ESP-Hosted) | `WiFi.setPins(18, 19, 17, 16, 15, 14, 32)`: CLK 18, CMD 19, D0 17, D1 16, D2 15, D3 14, C6 reset 32 |
| 21 | I2S LRCLK (word select) | |
| 22 | I2S BCLK | |
| 23 | I2S DOUT | |
| 25 | LoRa RESET | |
| 28 | RFID reader 1 SS | |
| 29 | LCD power | |
| 30 | Audio amplifier enable | Active **LOW** (`AUDIO_AMP_ON_LEVEL`) |
| 31 | LCD backlight PWM | |
| 39 | SD card D0 | SDMMC slot 0 |
| 40 | Touch reset | Also SD D1, which is why the SD card runs in 1-bit mode |
| 41 | LCD reset | Also SD D2 |
| 42 | Touch interrupt | Also SD D3 |
| 43 | SD card CLK | |
| 44 | SD card CMD | |
| 45 | I2C SDA | Touch, INA226, INA260 |
| 46 | I2C SCL | |
| 48 | GPS TX → ESP RX | UART1; the ESP's TX is not used |
| 49 | LoRa BUSY | |
| 50 | LoRa IRQ (DIO1) | |
| 51 | LoRa RX enable | Core1262 RF switch |
| 52 | LoRa TX enable | Core1262 RF switch |
| 53 | DS18B20 data | Open drain, needs an external 4.7 kΩ pull-up |

The RFID readers have no reset pin (`RFID_RST_PIN = 0xFF`).

## Buses

| Bus | Speed | Devices | Used from |
|---|---|---|---|
| I2C (`Wire`, SDA 45 / SCL 46) | 100 kHz, 20 ms timeout | GT911 touch, INA226 0x40, INA260 0x41 | LVGL task (touch), `ina226` task |
| SPI FSPI (global `SPI`) | MFRC522 default | 3 RFID readers | Arduino `loop()` task |
| SPI HSPI (own `SPIClass`) | 2 MHz | SX1262 | `lora` task |
| UART1 | 9600 baud | GPS | `gps` task |
| SDMMC slot 0 | High speed, 1-bit | micro-SD (optional) and, separately, the C6 WiFi link | `sd-media` task, `wifi` task |
| I2S | 48 kHz, 16-bit stereo | Amplifier | `audio` task |

The LoRa radio has **its own SPI bus** on purpose. The RFID readers are polled from `loop()` on the global SPI bus all the time, and sharing it with the radio's timing-critical transfers would cause conflicts.

## Wiring diagrams

There are two drawings:

- The electrical drawing by Levi de Pruyssenaere de la Woestijne and Luuk Steusfij: **[electrical-scheme.pdf](images/electrical-scheme.pdf)** (A4, 2 pages, drawn in draw.io): the power circuit and the RFID board. Both pages are below as pictures.
- A picture of the CrowPanel with the GPS, INA226 and LoRa module wired to its connectors: [module wiring on the CrowPanel](#module-wiring-on-the-crowpanel).

### Page 1: power circuit

![Electrical power circuit: solar panel, INA226, Solar Power Manager, battery, INA260 and the power switch](images/electrical-scheme-power.png)

| From | To | Notes |
|---|---|---|
| Solar panel − (SP1:1) | Power manager SOLAR IN − | |
| Solar panel + (SP1:2) | INA226 screw terminal **IN+** | The INA226 sits in the **plus** line (high side) |
| INA226 screw terminal **IN−** | Power manager SOLAR IN + | |
| INA226 header IN− | INA226 header VBS | Bridged: the bus voltage is measured on the power manager side of the shunt |
| Power manager Bat+ | INA260 screw terminal **Vin+** | |
| INA260 screw terminal **Vin−** | Battery + (BAT1:1) | |
| Battery − (BAT1:2) | Power manager Bat− | |
| Power manager 5 V OUT | Switch S1 pin 1; S1 pin 2 → 5 V to the board | S1 switches only the plus line |
| Power manager GND | 0 V to the board | |

The I2C wires of the sensors go to two connectors, **PS1** and **PS2**, and from there to the shared I2C bus of the board (SDA GPIO 45, SCL GPIO 46, see [Full pin map](#full-pin-map)):

| Connector pin | Signal | Sensor |
|---|---|---|
| PS1-5 | SDA | INA260 (battery) |
| PS1-6 | SCL | INA260 |
| PS1-7 | GND | INA260 |
| PS1-8 | Vcc | INA260 |
| PS2-3 | SCL | INA226 (solar) |
| PS2-4 | SDA | INA226 |
| PS2-5 | GND | INA226 |
| PS2-6 | VCC | INA226 |

The ALE / Alert pins of both sensors are not connected; the firmware does not use them. Mind that **SDA and SCL are in a different order** on PS1 and PS2, and that the wire colours in the drawing differ between the two sensors.

> **Check the INA260 direction.** In the drawing, **Vin+** is on the power manager side and **Vin−** on the battery side. The INA260 counts current from Vin+ to Vin− as positive, so this would make **charging positive**. The firmware expects the opposite: **positive = the battery supplies the system, negative = charging** (see [Power system and measurement](#power-system-and-measurement)). If the dashboard shows the battery discharging while the panel is charging it, swap the two wires on the INA260 screw terminals, or correct the drawing if the device is wired the other way.

### Page 2: RFID connector board

![RFID connector board: three RC522 readers on headers J1, J2 and J3](images/electrical-scheme-rfid.png)

The three RC522 readers plug into the 8-pin headers **J1**, **J2** and **J3** on a piece of stripboard. From each header the wires `RFIDn-1` to `RFIDn-8` (n = reader 1, 2, 3) run to the board.

| Header pin | Wire | RC522 pin | ESP32-P4 GPIO |
|---|---|---|---|
| 8 | RFIDn-8 | SDA (chip select) | Reader 1: **28**, reader 2: **10**, reader 3: **9** |
| 7 | RFIDn-7 | SCK | 7 (shared) |
| 6 | RFIDn-6 | MOSI | 6 (shared) |
| 5 | RFIDn-5 | MISO | 8 (shared) |
| 4 | – | IRQ | Not connected |
| 3 | RFIDn-3 | GND | GND |
| 2 | RFIDn-2 | RST | No GPIO: the firmware has no reset pin (`RFID_RST_PIN = 0xFF`). The RC522 is switched off while RST is low, so this wire must be held at **3.3 V**. |
| 1 | RFIDn-1 | 3.3V | 3.3 V |

J1 is reader 1 (**left** spot), J2 reader 2 (**middle**), J3 reader 3 (**right**). See [RFID game pieces](#rfid-game-pieces).

### Module wiring on the CrowPanel

![CrowPanel module wiring: GPS on UART1, INA226 on I2C1, LoRa module on the J7 expansion header](images/module-wiring.png)

This picture shows where the GPS, the INA226 and the LoRa module connect to the CrowPanel's own connectors. The wires are drawn as connections, not as real cable routes, and a crossing is not a connection.

| Board connector | Pin | GPIO | Goes to |
|---|---|---|---|
| **J2** (UART1, top left) | 1 RX | 48 | GPS **TXD** |
| | 2 TX | 47 | Not used |
| | 3 3V3 | – | Not used |
| | 4 GND | – | GPS GND |
| **J13** (I2C1, beside UART1) | 1 SCL | 46 | INA226 SCL |
| | 2 SDA | 45 | INA226 SDA |
| | 3 3V3 | – | INA226 VCC |
| | 4 GND | – | INA226 GND |
| **J7** (expansion header) | 1 3V3 | – | LoRa 3V3 |
| | 2 5V | – | GPS VCC |
| | 7 GND | – | LoRa GND (all GND pads) |
| | 9 | 2 | LoRa CLK |
| | 11 | 3 | LoRa MOSI |
| | 13 | 4 | LoRa MISO |
| | 15 | 5 | LoRa CS |
| | 17 | 25 | LoRa RESET |
| | 19 | 49 | LoRa BUSY |
| | 20 | 50 | LoRa DIO1 (IRQ) |
| | 18 | 51 | LoRa RXEN |
| | 16 | 52 | LoRa TXEN |
| | 14 | 53 | DS18B20 data (with a 4.7 kΩ pull-up to 3V3) |

Notes:

- **J7 pin numbering:** odd pins (3V3, GND, IO2–IO5, IO25, IO49) are in the row toward the board edge, even pins (5V, GND, IO50–IO54) in the row toward the PCB. The picture shows both rows as seen from the back.
- **GPS on UART1, not UART3:** the UART3 input is level-shifted to 5 V, so the GPS uses J2. Only the GPS's TXD is used; RXD and PPS stay unconnected.
- **INA226:** VBS is bridged to IN−, A0 and A1 go to GND (address 0x40). The ALE pin is not used.
- **LoRa module (Waveshare Core1262-868M):** DIO2 stays unconnected. RadioLib switches RXEN and TXEN itself (receive: RXEN 1, TXEN 0; transmit: RXEN 0, TXEN 1). Connect the 868 MHz antenna with a short 50 Ω feed, and put a 100 nF and a 10 µF capacitor across 3V3 and GND close to the module.
- **WiFi** is the CrowPanel's own ESP32-C6, not a module on the wireless extension port; that port is not used.
- **Not in this picture:** the INA260 battery sensor (same I2C bus, address 0x41, through connector PS1 of the [power circuit](#page-1-power-circuit)), the [RFID readers](#page-2-rfid-connector-board) and the speaker.

The picture was adjusted to match this project: the notes now give the values from `board_config.h` and point to this document.

### Not in the drawing yet

The PDF has two pages: the power circuit and the RFID board. The draw.io file inside it has a third page, **"02 - ESP"**, which was not exported to the PDF. The cross-references on page 1 (such as `PS1-5 / 2 - 1C`, "page 2, grid square 1C") most likely point to that page. The [module wiring picture](#module-wiring-on-the-crowpanel) covers most of it. Still not drawn anywhere:

- Where PS1 (INA260) and the RFID wires (`RFIDn-1` to `RFIDn-8`) connect on the CrowPanel. The GPIOs are in the [Full pin map](#full-pin-map).
- The I2S amplifier and speaker.

On the RFID page the title block still says page **1 / 2**, and all three readers are labelled **U1**.

**To change the drawing:** the PDF contains the draw.io source, so open `docs/images/electrical-scheme.pdf` directly in [draw.io](https://app.diagrams.net/) (File → Open). After editing, export it to PDF again with "Include a copy of my diagram" ticked, replace `docs/images/electrical-scheme.pdf`, and export both pages again as `electrical-scheme-power.png` and `electrical-scheme-rfid.png`.

## Power system and measurement

```
Solar panel ──[INA226 0x40, 0.1 Ω shunt]──► Solar Power Manager (D) ◄──[INA260 0x41]── LiPo battery
 12 V / 20 W                                        │ 5 V OUT
                                                    ▼
                                           [S1 power switch]
                                                    ▼
                                         CrowPanel + all modules
```

- **Solar sensor (INA226):** between the solar panel and the power manager ("inverter module" in the code). It needs a calibration: `INA_SHUNT_OHMS = 0.1`, `INA_MAX_CURRENT_A = 0.8`. Default address 0x40 (A0 and A1 to GND).
- **Battery sensor (INA260):** between the battery and the power manager. It has a built-in shunt and needs no calibration. Its address is set to **0x41** by soldering its A0 jumper closed (A0 to VS, A1 open). At the default 0x40 it would clash with the INA226.
- Current sign on the battery sensor: **positive = the battery supplies the system, negative = it is being charged.**

The `ina226` task reads both sensors once a second. Readings are published to the dashboard and the nav bar battery pill. A reading above the sensor's maximum current is flagged "OVER RANGE".

**Fault tolerance:**
- A single failed read keeps the last good values on screen. Only after 3 failed reads in a row does the sensor count as disconnected.
- A sensor that was found before is searched for again every 5 s. One that was never found is searched for only every 30 s, because probing an empty address can upset the next I2C transfer.
- If the chip lost power and came back in its default mode, the config check notices this and configures it again.

## Battery percentage

The battery % (in the nav bar, on the dashboard and in the LoRa uplink) comes from a **gauge** in `ina_service.cpp` (`BatteryGauge`):

1. **Coulomb counting:** every reading, the charge that flowed (`current × time`) is added to or taken from the percentage, using `BATTERY_CAPACITY_MAH` (10 500 mAh). A gap between readings counts as at most 5 s, so an I2C outage cannot make it jump.
2. **Voltage correction:** the voltage is first corrected for the internal resistance (`BATTERY_INTERNAL_OHMS = 0.05 Ω × current`). It is then looked up on a typical Li-ion rest-voltage curve (3.27 V = 0 %, 4.20 V = 100 %). The count is pulled slowly towards that value:
   - never while charging (the voltage reads too high then);
   - fast (time constant 2 min) below 10 %, where the curve is steep;
   - medium (10 min) at rest (|current| < 50 mA);
   - slowly (2 h) under load.
3. **Full:** at ≥ 4.15 V with the charge current dropped under 0.25 A for a full minute, the battery counts as 100 %.
4. **Saved:** the value is saved in flash (NVS namespace `battery`) each time it changes by a whole percent.
5. **At start-up** it combines the saved value with the voltage. If the voltage says more than the saved value, the battery was charged while the device was off, and the voltage wins. If the saved value is more than 20 % above the voltage, the voltage wins too. If the device starts while charging, it keeps the saved value and lets the voltage settle it in the first 10 minutes after charging stops.

> The UI shows the battery **as a percentage only**, never as "hours left". The one exception is the "Remaining battery life" card on the energy overview screen, which is part of that design.

## LoRa radio and legal limits

The radio settings in `board_config.h` follow the EU868 rules for the 868.0–868.6 MHz sub-band:

| Setting | Value | Rule |
|---|---|---|
| `LORA_TX_POWER_MAX_DBM` | 10 dBm | Legal limit is 25 mW ERP ≈ 16 dBm EIRP **including antenna gain**. 10 dBm is legal with antennas up to 6 dBi. With a bigger antenna keep `power + antenna gain ≤ 16`, and use even numbers only. |
| `LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR` | 20 000 ms | Legal duty cycle is 1 % = 36 s per hour. **Never set it above 36 000.** The four automatic uplinks use about 13 s per hour at SF7. |
| `LORA_SF` | 7 | Spreading factor 7–12 for joins and uplinks. ADR is off, so the network cannot change it. |
| `LORA_CHANNEL_INDEX` | 1 | One fixed channel: 0 = 868.1, **1 = 868.3**, 2 = 868.5 MHz. These are the three EU868 default channels, the only ones allowed for joining. |
| `LORA_TCXO_VOLTAGE` | 1.8 V | Core1262 module's TCXO |

More in [lorawan.md](lorawan.md).

## Hardware settings reference

Everything in `include/board_config.h`:

| Define | Value | Meaning |
|---|---|---|
| `LCD_GPIO_RST`, `LCD_GPIO_POWER`, `LCD_GPIO_BLIGHT` | 41, 29, 31 | LCD pins |
| `BLIGHT_PWM_HZ`, `BLIGHT_ON_LEVEL` | 30000, 1 | Backlight PWM |
| `BLIGHT_ACTIVE_PERCENT`, `BLIGHT_DIM_PERCENT`, `BLIGHT_DIM_AFTER_MS` | 100, 80, 600000 | Dimming after 10 min idle |
| `TOUCH_GPIO_RST`, `TOUCH_GPIO_INT` | 40, 42 | GT911 |
| `I2C_GPIO_SDA`, `I2C_GPIO_SCL` | 45, 46 | Shared I2C |
| `RFID1/2/3_GPIO_SS` | 28, 10, 9 | Reader chip selects |
| `RFID_GPIO_SCK/MOSI/MISO` | 7, 6, 8 | Shared RFID SPI |
| `PANEL_WIDTH`, `PANEL_HEIGHT` | 1024, 600 | Screen size |
| `LCD_CLK_MHZ`, `LCD_H*`, `LCD_V*` | see above | DSI timing |
| `LORA_DEV_EUI`, `LORA_JOIN_EUI`, `LORA_APP_KEY`, `LORA_NWK_KEY` | 0 | LoRaWAN OTAA credentials. Not set here: they come from `.env` through `scripts/load_env.py` and default to 0 (LoRaWAN off). See [lorawan.md](lorawan.md#keys-in-env). |
| `LORA_GPIO_*` | see pin map | SX1262 pins |
| `LORA_TCXO_VOLTAGE` | 1.8 | |
| `LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR` | 20000 | Own airtime limit |
| `LORA_TX_POWER_MAX_DBM` | 10 | Max transmit power |
| `LORA_SF` | 7 | Spreading factor |
| `LORA_CHANNEL_INDEX` | 1 | 868.3 MHz |
| `LORA_AUTO_MINUTES` | 1 | Automatic uplink interval (0 = only by button) |
| `INA_ADDRESS`, `INA_SHUNT_OHMS`, `INA_MAX_CURRENT_A` | 0x40, 0.1, 0.8 | Solar INA226 |
| `INA2_ADDRESS`, `INA2_MAX_CURRENT_A` | 0x41, 15.0 | Battery INA260 |
| `BATTERY_INTERNAL_OHMS`, `BATTERY_CAPACITY_MAH` | 0.05, 10500 | Battery gauge |
| `GPS_GPIO_RX`, `GPS_BAUD` | 48, 9600 | GPS |
| `TEMP_GPIO_DATA` | 53 | DS18B20 |
| `AUDIO_FILE` | `/audio/demo.wav` | WAV file the audio test would play |
| `AUDIO_GPIO_BCLK/LRCLK/DOUT/AMP`, `AUDIO_AMP_ON_LEVEL` | 22, 21, 23, 30, LOW | I2S and amplifier |
