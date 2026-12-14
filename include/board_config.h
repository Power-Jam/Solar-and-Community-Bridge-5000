#pragma once

#include <stdint.h>

#define LCD_GPIO_RST 41
#define LCD_GPIO_POWER 29
#define LCD_GPIO_BLIGHT 31
#define BLIGHT_PWM_HZ 30000
#define BLIGHT_ON_LEVEL 1
// Backlight brightness in percent: normal use, and after BLIGHT_DIM_AFTER_MS without a touch.
#define BLIGHT_ACTIVE_PERCENT 100
#define BLIGHT_DIM_PERCENT 80
#define BLIGHT_DIM_AFTER_MS 600000

#define TOUCH_GPIO_RST 40
#define TOUCH_GPIO_INT 42
#define I2C_GPIO_SCL 46
#define I2C_GPIO_SDA 45

#define RFID1_GPIO_SS 28
#define RFID2_GPIO_SS 10
#define RFID3_GPIO_SS 9
#define RFID_GPIO_SCK 7
#define RFID_GPIO_MOSI 6
#define RFID_GPIO_MISO 8

#define PANEL_WIDTH 1024
#define PANEL_HEIGHT 600
#define LCD_CLK_MHZ 51
#define LCD_HPW 70
#define LCD_HBP 160
#define LCD_HFP 160
#define LCD_VPW 10
#define LCD_VBP 23
#define LCD_VFP 21

// LoRaWAN OTAA credentials; replace these placeholders with the ChirpStack device values.
#define LORA_DEV_EUI UINT64_C(0x70B3D57ED0079BC7)
#define LORA_JOIN_EUI UINT64_C(0x0000000000000000)
#define LORA_APP_KEY {0x5A, 0xE4, 0x45, 0xD1, 0x84, 0xE3, 0x2A, 0x0C, 0xEB, 0x27, 0xBB, 0x69, 0x83, 0x05, 0xC0, 0xF9}
#define LORA_NWK_KEY {0x73, 0xBF, 0xAC, 0x43, 0xE1, 0x52, 0xBF, 0xA0, 0x0E, 0x1B, 0x64, 0x35, 0xBF, 0xC9, 0x76, 0x87}

#define LORA_GPIO_SCK 2
#define LORA_GPIO_MOSI 3
#define LORA_GPIO_MISO 4
#define LORA_GPIO_CS 5
#define LORA_GPIO_RESET 25
#define LORA_GPIO_BUSY 49
#define LORA_GPIO_IRQ 50
#define LORA_GPIO_RX_ENABLE 51
#define LORA_GPIO_TX_ENABLE 52

#define LORA_TCXO_VOLTAGE 1.8f
// Airtime per hour. Legal limit (1% duty cycle in 868.0-868.6 MHz) is 36 s per hour: never set
// it above 36000. The four automatic uplinks every minute use about 13 s per hour at SF7
// (about 46 + 46 + 57 + 67 ms each round); 20000 gives them room and leaves margin for joins.
// Our own ChirpStack server has no fair use limit; only the legal one counts.
#define LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR 20000

// Highest transmit power in dBm (radio output). Legal limit in 868.0-868.6 MHz is 25 mW ERP,
// about 16 dBm EIRP, antenna gain included: 10 dBm is legal with antennas up to 6 dBi.
// The gateway is close (RSSI about -60 dBm), so this leaves plenty of signal.
// Bigger antenna: keep LORA_TX_POWER_MAX_DBM + antenna gain (dBi) <= 16, even numbers only.
#define LORA_TX_POWER_MAX_DBM 10

// Spreading factor for every join attempt and every uplink (7..12). A failed join is tried
// again on the same SF after the wait time. ADR is off, so ChirpStack cannot change it.
#define LORA_SF 7

// The only uplink frequency, one of the three EU868 default channels (the only ones allowed
// for joining): 0 = 868.1 MHz, 1 = 868.3 MHz, 2 = 868.5 MHz.
#define LORA_CHANNEL_INDEX 1

// Automatic uplinks: every reading (battery, temperature, GPS, memory) goes every
// LORA_AUTO_MINUTES (0 = only with the dashboard buttons). Counted from joining, and again from
// every send of that type (a button press too). When there is nothing to send yet (no GPS fix, no battery reading) it is
// tried again at the next interval. At 1 minute the airtime limit spaces the four sends out
// within the minute (about 13 s on air per hour).
#define LORA_AUTO_MINUTES 1

// First INA226, between the solar panel and the inverter module, at its default 0x40
// (A0 and A1 to GND).
#define INA_ADDRESS 0x40
#define INA_SHUNT_OHMS 0.1f
#define INA_MAX_CURRENT_A 0.8f

// Second sensor, between the battery and the inverter module: an INA260 (built-in 2 mOhm
// shunt, up to 15 A, no calibration), at 0x41: its A0 jumper soldered closed (A0 to VS),
// A1 left open (GND). At its default 0x40 it clashes with the INA226 above.
#define INA2_ADDRESS 0x41
#define INA2_MAX_CURRENT_A 15.0f

// Battery: one 3.7 V LiPo pouch cell, 10500 mAh (1060110), charged to 4.2 V by the Waveshare
// Solar Power Manager (D). Its charge is counted from the INA260 current and corrected by the
// voltage (after taking out the drop over the internal resistance at the measured current).
#define BATTERY_INTERNAL_OHMS 0.05f
#define BATTERY_CAPACITY_MAH 10500.0f

#define GPS_GPIO_RX 48
#define GPS_BAUD 9600

#define TEMP_GPIO_DATA 53
// 1 = send a mock temperature over LoRa when the DS18B20 has no fresh reading (sensor broken/missing).
#define TEMP_MOCK_WHEN_MISSING 1

#define AUDIO_FILE "/audio/demo.wav"
#define AUDIO_GPIO_BCLK 22
#define AUDIO_GPIO_LRCLK 21
#define AUDIO_GPIO_DOUT 23
#define AUDIO_GPIO_AMP 30
#define AUDIO_AMP_ON_LEVEL LOW
