#include "lora_service.h"

#include "board_config.h"
#include "gps_service.h"
#include "ina_service.h"
#include "memory_stats.h"
#include "temp_service.h"
#include "time_service.h"

#include <Arduino.h>
#include <Preferences.h>
#include <RadioLib.h>
#include <SPI.h>
#include <esp_random.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <algorithm>
#include <climits>
#include <cstdarg>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

namespace
{
struct StatusMessage {
    char text[160];
};

QueueHandle_t command_queue;
QueueHandle_t status_queue;
QueueHandle_t downlink_queue;

struct DownlinkMessage {
    char text[256];
};

constexpr const char *StorageNamespace = "crow-lora";

// The LoRa page's numbers, written by the radio task, read by the dashboard.
portMUX_TYPE info_lock = portMUX_INITIALIZER_UNLOCKED;
LoraInfo info{};
// Airtime per minute over the last hour, for "airtime last hour".
uint32_t airtime_bucket_ms[60];
uint32_t airtime_bucket_minute[60];

void record_airtime(uint32_t airtime_ms)
{
    const uint32_t minute = millis() / 60000;
    const size_t index = minute % 60;
    taskENTER_CRITICAL(&info_lock);
    if (airtime_bucket_minute[index] != minute) {
        airtime_bucket_minute[index] = minute;
        airtime_bucket_ms[index] = 0;
    }
    airtime_bucket_ms[index] += airtime_ms;
    taskEXIT_CRITICAL(&info_lock);
}

// The last LogLines messages, for the terminal on the dashboard's LoRa page.
constexpr size_t LogLines = 40;
constexpr size_t LogLineSize = 128;
char log_lines[LogLines][LogLineSize];
size_t log_next = 0;   // the slot the next line goes into
size_t log_count = 0;
uint32_t log_version = 0;

// Prints "[LoRa] ..." on the serial monitor and keeps the line, with the time, for the page.
void lora_log(const char *format, ...)
{
    char text[LogLineSize - 12];
    va_list args;
    va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    Serial.printf("[LoRa] %s\n", text);

    char line[LogLineSize];
    struct tm local {};
    if (time_service_now(&local)) {
        snprintf(line, sizeof(line), "%02d:%02d:%02d  %s", local.tm_hour, local.tm_min,
                 local.tm_sec, text);
    } else {
        // Before the clock is set: the time since start-up.
        const uint32_t seconds = millis() / 1000;
        snprintf(line, sizeof(line), "+%02lu:%02lu:%02lu  %s",
                 static_cast<unsigned long>(seconds / 3600),
                 static_cast<unsigned long>(seconds / 60 % 60),
                 static_cast<unsigned long>(seconds % 60), text);
    }
    taskENTER_CRITICAL(&info_lock);
    memcpy(log_lines[log_next], line, sizeof(line));
    log_next = (log_next + 1) % LogLines;
    log_count = std::min(log_count + 1, LogLines);
    ++log_version;
    taskEXIT_CRITICAL(&info_lock);
}

constexpr uint8_t AllUplinks = static_cast<uint8_t>(LoraUplink::Temperature) |
                               static_cast<uint8_t>(LoraUplink::Energy) |
                               static_cast<uint8_t>(LoraUplink::Gps) |
                               static_cast<uint8_t>(LoraUplink::Memory);

struct Uplink {
    uint8_t port;
    uint8_t length;
    uint8_t data[16];
};

const char *uplink_name(uint8_t uplink)
{
    switch (static_cast<LoraUplink>(uplink)) {
    case LoraUplink::Temperature:
        return "Temperature";
    case LoraUplink::Energy:
        return "Energy";
    case LoraUplink::Gps:
        return "GPS";
    case LoraUplink::Memory:
        return "Memory";
    }
    return "Uplink";
}

// Values are scaled to integers and sent big-endian to keep the airtime per uplink low.
template <typename T> void put(Uplink &uplink, T value)
{
    for (size_t i = sizeof(T); i-- > 0;) {
        uplink.data[uplink.length++] =
            static_cast<uint8_t>(static_cast<uint64_t>(value) >> (i * 8));
    }
}

template <typename T> T scaled(double value, double scale)
{
    const double result = std::round(value * scale);
    return static_cast<T>(std::min<double>(
        std::max<double>(result, std::numeric_limits<T>::min()),
        std::numeric_limits<T>::max()));
}

// Returns nullptr when the uplink was built, otherwise why the reading cannot be sent.
const char *build_uplink(uint8_t kind, Uplink &uplink)
{
    uplink = {};
    switch (static_cast<LoraUplink>(kind)) {
    case LoraUplink::Temperature: {
        // FPort 10: int16 temperature in 0.01 C.
        float celsius = 0;
        if (!temp_service_latest(&celsius)) {
#if TEMP_MOCK_WHEN_MISSING
            // Mock reading: 21.00 C .. 23.99 C so successive uplinks differ.
            celsius = 21.0f + static_cast<float>(esp_random() % 300) / 100.0f;
            lora_log("DS18B20 missing, sending mock temperature %.2f C", celsius);
#else
            return "no current DS18B20 reading";
#endif
        }
        uplink.port = 10;
        put(uplink, scaled<int16_t>(celsius, 100));
        return nullptr;
    }
    case LoraUplink::Energy: {
        // FPort 20, 1 byte: uint8 battery charge in %.
        InaReading battery{};
        if (!ina_service_latest(INA_BATTERY, &battery) || !battery.connected ||
            !battery.has_battery_percent) {
            return "no battery charge yet";
        }
        uplink.port = 20;
        put(uplink, battery.battery_percent);
        return nullptr;
    }
    case LoraUplink::Gps: {
        // FPort 40: int32 latitude and longitude in 1e-7 degrees, uint8 satellites (255 = unknown).
        GpsFix fix{};
        if (!gps_service_latest(&fix)) {
            return "no fresh GPS fix";
        }
        uplink.port = 40;
        put(uplink, scaled<int32_t>(fix.latitude, 10000000));
        put(uplink, scaled<int32_t>(fix.longitude, 10000000));
        put(uplink, static_cast<uint8_t>(fix.satellites_valid ? fix.satellites : 255));
        return nullptr;
    }
    case LoraUplink::Memory: {
        // FPort 50: uint16 used and total in KB for PSRAM, internal RAM, firmware (app) and
        // the pictures partition (files), in that order: 16 bytes.
        MemoryStats stats{};
        memory_stats_read(&stats);
        const size_t values[] = {stats.psram_used, stats.psram_total, stats.ram_used,
                                 stats.ram_total,  stats.app_used,    stats.app_total,
                                 stats.files_used, stats.files_total};
        uplink.port = 50;
        for (size_t bytes : values) {
            put(uplink, static_cast<uint16_t>(std::min<size_t>(bytes / 1024, UINT16_MAX)));
        }
        return nullptr;
    }
    }
    return "unknown uplink type";
}

void publish_status(const char *text)
{
    lora_log("%s", text);
    StatusMessage status{};
    strlcpy(status.text, text, sizeof(status.text));
    if (status_queue && xQueueOverwrite(status_queue, &status) != pdTRUE) {
        lora_log("Unable to publish LoRaWAN status");
    }
}

void publish_downlink(uint8_t port, const uint8_t *data, size_t length)
{
    DownlinkMessage message{};
    int used = snprintf(message.text, sizeof(message.text), "FPort %u: ", port);
    bool printable = length < sizeof(message.text) - static_cast<size_t>(used) - 1;
    for (size_t i = 0; i < length && printable; ++i) {
        printable = data[i] >= 32 && data[i] <= 126;
    }

    if (printable) {
        for (size_t i = 0; i < length; ++i) {
            message.text[used++] = static_cast<char>(data[i]);
        }
        message.text[used] = '\0';
    } else {
        for (size_t i = 0; i < length && used + 4 < sizeof(message.text); ++i) {
            used += snprintf(message.text + used, sizeof(message.text) - used,
                             "%02X ", data[i]);
        }
        if (length > (sizeof(message.text) - static_cast<size_t>(used)) / 3) {
            strlcat(message.text, "...", sizeof(message.text));
        }
    }

    lora_log("Downlink received / %s", message.text);
    if (!downlink_queue || xQueueOverwrite(downlink_queue, &message) != pdTRUE) {
        lora_log("Unable to publish LoRaWAN downlink");
    }
}

// EU868 DR0..DR5 at 125 kHz are SF12..SF7.
static_assert(LORA_SF >= 7 && LORA_SF <= 12, "LORA_SF must be 7..12");
constexpr uint8_t LoraDatarate = 12 - LORA_SF;

uint32_t airtime_delay(uint32_t airtime_ms, uint32_t allowance_ms_per_hour)
{
    if (airtime_ms == 0 || allowance_ms_per_hour == 0) {
        return 0;
    }
    const uint64_t numerator = (static_cast<uint64_t>(airtime_ms) + 1) * 3600000;
    const uint64_t interval =
        (numerator + allowance_ms_per_hour - 1) / allowance_ms_per_hour;
    return interval > INT32_MAX ? INT32_MAX : static_cast<uint32_t>(interval);
}

// EU868 with the transmit power capped at LORA_TX_POWER_MAX_DBM (see board_config.h).
const LoRaWANBand_t *capped_eu868()
{
    static LoRaWANBand_t band = EU868;
    band.powerMax = LORA_TX_POWER_MAX_DBM;
    return &band;
}

class PersistentNode : public LoRaWANNode {
public:
    PersistentNode(PhysicalLayer *physical_layer, Preferences &storage)
        : LoRaWANNode(physical_layer, capped_eu868()), storage_(storage)
    {
    }

    bool healthy = true;

    bool can_transmit() const
    {
        return static_cast<int32_t>(millis() - allowed_at_) >= 0;
    }

    uint32_t wait_ms() const
    {
        const int32_t remaining = static_cast<int32_t>(allowed_at_ - millis());
        return remaining > 0 ? static_cast<uint32_t>(remaining) : 0;
    }

    void defer(uint64_t delay_ms, uint32_t jitter_ms = 0)
    {
        const uint32_t now = millis();
        const int32_t remaining = static_cast<int32_t>(allowed_at_ - now);
        const uint64_t wait_ms = std::max<uint64_t>(
            delay_ms, remaining > 0 ? static_cast<uint32_t>(remaining) : 0U);
        allowed_at_ = now + static_cast<uint32_t>(
            std::min<uint64_t>(INT32_MAX, wait_ms + jitter_ms));
    }

    int16_t activateOTAA(LoRaWANJoinEvent_t *event) override
    {
        if (devNonce >= UINT16_MAX || !healthy) {
            healthy = false;
            return RADIOLIB_ERR_UNKNOWN;
        }

        const uint16_t next_nonce = devNonce + 1;
        hton<uint16_t>(&bufferNonces[RADIOLIB_LORAWAN_NONCES_DEV_NONCE],
                       next_nonce);
        healthy = storage_.putBytes("nonces", getBufferNonces(),
                                    RADIOLIB_LORAWAN_NONCES_BUF_SIZE) ==
                  RADIOLIB_LORAWAN_NONCES_BUF_SIZE;
        hton<uint16_t>(&bufferNonces[RADIOLIB_LORAWAN_NONCES_DEV_NONCE],
                       devNonce);
        getBufferNonces();
        if (!healthy) {
            return RADIOLIB_ERR_UNKNOWN;
        }

        scheduleTransmission(millis());
        pin_channel();
        const int16_t result = LoRaWANNode::activateOTAA(event);
        account_airtime();

        devNonce = std::max(devNonce, next_nonce);
        hton<uint16_t>(&bufferNonces[RADIOLIB_LORAWAN_NONCES_DEV_NONCE],
                       devNonce);
        healthy = storage_.putBytes("nonces", getBufferNonces(),
                                    RADIOLIB_LORAWAN_NONCES_BUF_SIZE) ==
                  RADIOLIB_LORAWAN_NONCES_BUF_SIZE;
        return result;
    }

    // Only one uplink frequency: every channel but the chosen EU868 default channel is removed,
    // also the extra ones ChirpStack adds in the join accept (CFList) or with MAC commands later.
    // Called before every join and every uplink. RX1 answers on the same frequency.
    void pin_channel()
    {
        static_assert(LORA_CHANNEL_INDEX <= 2, "LORA_CHANNEL_INDEX must be 0..2");
        const LoRaWANChannel_t none = RADIOLIB_LORAWAN_CHANNEL_NONE;
        for (size_t i = 0; i < RADIOLIB_LORAWAN_MAX_NUM_DYNAMIC_CHANNELS; ++i) {
            const LoRaWANChannel_t channel =
                i == LORA_CHANNEL_INDEX ? band->txFreqs[LORA_CHANNEL_INDEX] : none;
            dynamicChannels[RADIOLIB_LORAWAN_UPLINK][i] = channel;
            dynamicChannels[RADIOLIB_LORAWAN_DOWNLINK][i] = channel;
        }
        channelMasks[0] = 1U << LORA_CHANNEL_INDEX;
        channelFlags[0] = 1U << LORA_CHANNEL_INDEX;
    }

    void account_airtime()
    {
        const uint32_t airtime = getLastToA();
        record_airtime(airtime);
        const uint32_t allowance = std::min<uint32_t>(
            band->dutyCycle, dutyCycle ? dutyCycle : band->dutyCycle);
        const uint32_t public_allowance =
            std::min<uint32_t>(allowance, LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR);
        defer(static_cast<uint64_t>(airtime_delay(airtime, public_allowance)) +
              airtime);
    }

private:
    Preferences &storage_;
    uint32_t allowed_at_ = 0;
};

void radio_task(void *)
{
    const uint8_t app_key[16] = LORA_APP_KEY;
    const uint8_t network_key[16] = LORA_NWK_KEY;
    uint8_t any_app_key = 0;
    uint8_t any_network_key = 0;
    for (size_t i = 0; i < sizeof(app_key); ++i) {
        any_app_key |= app_key[i];
        any_network_key |= network_key[i];
    }

    // An all-zero JoinEUI is valid on ChirpStack, so only the DevEUI and keys are checked.
    if (LORA_DEV_EUI == 0 || any_app_key == 0 || any_network_key == 0) {
        publish_status("Configure LoRaWAN DevEUI and keys in board_config.h");
        vTaskSuspend(nullptr);
    }

    // The RFID readers poll the global SPI (FSPI) from loop(), so LoRa needs its own bus.
    SPIClass spi(HSPI);
    spi.begin(LORA_GPIO_SCK, LORA_GPIO_MISO, LORA_GPIO_MOSI, LORA_GPIO_CS);
    Module module(LORA_GPIO_CS, LORA_GPIO_IRQ, LORA_GPIO_RESET,
                  LORA_GPIO_BUSY, spi,
                  SPISettings(2000000, MSBFIRST, SPI_MODE0));
    SX1262 radio(&module);
    Preferences storage;
    if (!storage.begin(StorageNamespace, false)) {
        publish_status("LoRaWAN NVS unavailable; radio stopped");
        vTaskSuspend(nullptr);
    }

    int16_t result = radio.begin(
        868.3, 125, 7, 5, RADIOLIB_SX126X_SYNC_WORD_PUBLIC,
        14, 8, LORA_TCXO_VOLTAGE);
    // Core1262 switch logic is inverted: RXEN=0/TXEN=1 receives, RXEN=1/TXEN=0 transmits.
    radio.setRfSwitchPins(LORA_GPIO_RX_ENABLE, LORA_GPIO_TX_ENABLE);
    if (result == RADIOLIB_ERR_NONE) {
        result = radio.setDio2AsRfSwitch(false);
    }
    if (result != RADIOLIB_ERR_NONE) {
        char status[160];
        snprintf(status, sizeof(status),
                 "LoRa radio init failed (%d) / check module wiring", result);
        publish_status(status);
        vTaskSuspend(nullptr);
    }

    PersistentNode node(&radio, storage);
    result = node.beginOTAA(LORA_JOIN_EUI, LORA_DEV_EUI,
                            network_key, app_key);
    if (result == RADIOLIB_ERR_NONE && storage.isKey("nonces")) {
        uint8_t nonces[RADIOLIB_LORAWAN_NONCES_BUF_SIZE] = {};
        const bool loaded =
            storage.getBytes("nonces", nonces, sizeof(nonces)) == sizeof(nonces) &&
            node.setBufferNonces(nonces) == RADIOLIB_ERR_NONE;
        if (!loaded) {
            publish_status("Saved LoRaWAN nonces invalid / radio stopped");
            vTaskSuspend(nullptr);
        }
    }
    if (result != RADIOLIB_ERR_NONE) {
        char status[160];
        snprintf(status, sizeof(status),
                 "LoRaWAN configuration failed (%d)", result);
        publish_status(status);
        vTaskSuspend(nullptr);
    }

    node.setDutyCycle(false);
    // Fixed SF: no ADR, so the network cannot move the uplinks to a slower SF.
    node.setADR(false);
    node.scanGuard = 50;

    uint32_t join_retry_ms = 60000;
    uint8_t pending = 0;

    // Automatic uplinks: each type is queued when its time has come, and the airtime limit
    // spaces them out like button presses. The first ones go right after joining ChirpStack.
    struct AutoUplink {
        uint8_t kind;
        uint32_t interval_ms;
        uint32_t due_ms;
        bool started;
    };
    constexpr uint32_t start_interval_ms = LORA_AUTO_MINUTES * 60000UL;
    AutoUplink schedule[] = {
        {static_cast<uint8_t>(LoraUplink::Energy), start_interval_ms},
        {static_cast<uint8_t>(LoraUplink::Temperature), start_interval_ms},
        {static_cast<uint8_t>(LoraUplink::Gps), start_interval_ms},
        {static_cast<uint8_t>(LoraUplink::Memory), start_interval_ms},
    };
    // The next one is due one interval later, also when there was nothing to send (no fix,
    // no reading).
    auto reschedule = [&](uint8_t kind) {
        for (AutoUplink &entry : schedule) {
            if (entry.kind == kind && entry.interval_ms) {
                entry.due_ms = millis() + entry.interval_ms;
                entry.started = true;
            }
        }
    };

    for (;;) {
        taskENTER_CRITICAL(&info_lock);
        info.joined = node.isActivated();
        info.wait_ms = node.wait_ms();
        taskEXIT_CRITICAL(&info_lock);

        if (node.isActivated()) {
            const uint32_t now = millis();
            for (AutoUplink &entry : schedule) {
                if (entry.interval_ms &&
                    (!entry.started || static_cast<int32_t>(now - entry.due_ms) >= 0)) {
                    entry.started = true;
                    // Pushed back here so it is not queued again every loop while it waits
                    // for airtime; set properly once it has been sent.
                    entry.due_ms = now + entry.interval_ms;
                    if (!(pending & entry.kind)) {
                        lora_log("Automatic %s uplink", uplink_name(entry.kind));
                    }
                    pending |= entry.kind;
                }
            }
        }

        if (!node.isActivated() && node.can_transmit()) {
            const unsigned join_sf = LORA_SF;
            char join_status[160];
            snprintf(join_status, sizeof(join_status),
                     "Joining ChirpStack / LoRaWAN 1.1 / SF%u...", join_sf);
            publish_status(join_status);
            result = node.setDatarate(LoraDatarate);
            if (result == RADIOLIB_ERR_NONE) {
                LoRaWANJoinEvent_t event{};
                result = node.activateOTAA(&event);
                const bool joined = result == RADIOLIB_LORAWAN_NEW_SESSION &&
                                    node.getVersionMajor() == 1;
                if (!node.healthy ||
                    (result == RADIOLIB_LORAWAN_NEW_SESSION &&
                     node.getVersionMajor() != 1)) {
                    publish_status("LoRaWAN 1.1 / NVS check failed; radio stopped");
                    vTaskSuspend(nullptr);
                }
                if (joined) {
                    join_retry_ms = 60000;
                    snprintf(join_status, sizeof(join_status),
                             "Connected to ChirpStack / LoRaWAN 1.1 / SF%u", join_sf);
                    publish_status(join_status);
                } else {
                    snprintf(join_status, sizeof(join_status),
                             "ChirpStack join failed at SF%u (%d) / retrying", join_sf, result);
                    publish_status(join_status);
                    node.defer(join_retry_ms, esp_random() % 60001U);
                    join_retry_ms =
                        std::min<uint32_t>(join_retry_ms * 2, 86400000);
                    node.clearSession();
                }
            } else {
                publish_status("LoRaWAN datarate setup failed");
                node.defer(join_retry_ms);
            }
        }

        uint8_t command = 0;
        while (xQueueReceive(command_queue, &command, 0) == pdTRUE) {
            command &= AllUplinks;
            lora_log("%s uplink requested (%s)",
                          uplink_name(command),
                          node.isActivated() ? "joined" : "not joined yet");
            if (!node.isActivated() || !node.can_transmit()) {
                char status[160];
                if (!node.isActivated()) {
                    snprintf(status, sizeof(status),
                             "%s queued / waiting for ChirpStack join",
                             uplink_name(command));
                } else {
                    snprintf(status, sizeof(status),
                             "%s queued / airtime limit, sending in %lu s",
                             uplink_name(command),
                             static_cast<unsigned long>(node.wait_ms() / 1000 + 1));
                }
                publish_status(status);
            }
            pending |= command;
        }
        if (pending && node.isActivated() && node.can_transmit()) {
            // Send the queued types one at a time, lowest bit first, as airtime allows.
            const uint8_t kind = pending & static_cast<uint8_t>(-pending);
            pending &= static_cast<uint8_t>(~kind);

            Uplink uplink{};
            const char *error = build_uplink(kind, uplink);
            reschedule(kind);
            if (error) {
                char status[160];
                snprintf(status, sizeof(status), "%s not sent / %s",
                         uplink_name(kind), error);
                publish_status(status);
                continue;
            }

            uint8_t downlink[255] = {};
            size_t downlink_length = sizeof(downlink);
            LoRaWANEvent_t uplink_event{}, downlink_event{};
            char status[160];
            snprintf(status, sizeof(status),
                     "Sending %s / waiting for RX windows...", uplink_name(kind));
            publish_status(status);
            node.scheduleTransmission(millis());
            // Set again before every uplink, in case a MAC command from ChirpStack changed it.
            node.setDatarate(LoraDatarate);
            node.pin_channel();
            result = node.sendReceive(uplink.data, uplink.length, uplink.port,
                                      downlink, &downlink_length, false,
                                      &uplink_event, &downlink_event);
            node.account_airtime();
            if (result > 0) {
                publish_downlink(downlink_event.fPort, downlink,
                                downlink_length);
            }

            taskENTER_CRITICAL(&info_lock);
            if (result >= 0) {
                ++info.uplinks_sent;
                info.has_uplink = true;
                info.last_uplink_name = uplink_name(kind);
                info.last_uplink_ms = millis();
                info.last_airtime_ms = node.getLastToA();
                info.frame_counter = uplink_event.fCnt;
                info.last_power_dbm = uplink_event.power;
                info.last_frequency_mhz = uplink_event.freq;
            }
            if (result > 0) {
                // For a downlink, RadioLib puts the RSSI in the event's power field.
                ++info.downlinks_received;
                info.has_downlink = true;
                info.last_downlink_ms = millis();
                info.downlink_rssi_dbm = downlink_event.power;
                info.downlink_snr_db = radio.getSNR();
            }
            taskEXIT_CRITICAL(&info_lock);
            if (!node.healthy) {
                publish_status("LoRaWAN NVS write failed; radio stopped");
                vTaskSuspend(nullptr);
            }

            if (uplink_event.fPort == uplink.port && result >= 0) {
                snprintf(status, sizeof(status),
                         "%s sent / fPort %u / RX status %d",
                         uplink_name(kind), uplink.port, result);
            } else {
                snprintf(status, sizeof(status),
                         "%s uplink failed (%d) / retry with button",
                         uplink_name(kind), result);
            }
            publish_status(status);
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
}

void lora_service_init()
{
    // Buffers button presses while a send blocks the task; it merges them into a pending set.
    command_queue = xQueueCreate(8, sizeof(uint8_t));
    status_queue = xQueueCreate(1, sizeof(StatusMessage));
    downlink_queue = xQueueCreate(1, sizeof(DownlinkMessage));
    if (!command_queue || !status_queue || !downlink_queue) {
        lora_log("Unable to create LoRaWAN queues");
        if (command_queue) {
            vQueueDelete(command_queue);
            command_queue = nullptr;
        }
        if (status_queue) {
            vQueueDelete(status_queue);
            status_queue = nullptr;
        }
        if (downlink_queue) {
            vQueueDelete(downlink_queue);
            downlink_queue = nullptr;
        }
        return;
    }

    publish_status("Starting LoRaWAN...");
    if (xTaskCreate(radio_task, "lora", 12288, nullptr, 2, nullptr) != pdPASS) {
        lora_log("Unable to start LoRaWAN task");
        vQueueDelete(command_queue);
        vQueueDelete(status_queue);
        vQueueDelete(downlink_queue);
        command_queue = nullptr;
        status_queue = nullptr;
        downlink_queue = nullptr;
    }
}

bool lora_service_request_uplink(LoraUplink uplink)
{
    const uint8_t request = static_cast<uint8_t>(uplink);
    return command_queue && xQueueSend(command_queue, &request, 0) == pdTRUE;
}

bool lora_service_read_status(char *destination, size_t capacity)
{
    if (!status_queue || !destination || capacity == 0) {
        return false;
    }

    StatusMessage status{};
    if (xQueueReceive(status_queue, &status, 0) != pdTRUE) {
        return false;
    }
    strlcpy(destination, status.text, capacity);
    return true;
}

bool lora_service_read_downlink(char *destination, size_t capacity)
{
    if (!downlink_queue || !destination || capacity == 0) {
        return false;
    }

    DownlinkMessage message{};
    if (xQueueReceive(downlink_queue, &message, 0) != pdTRUE) {
        return false;
    }
    strlcpy(destination, message.text, capacity);
    return true;
}

void lora_service_info(LoraInfo *destination)
{
    if (!destination) {
        return;
    }
    const uint32_t minute = millis() / 60000;
    uint32_t last_hour_ms = 0;
    taskENTER_CRITICAL(&info_lock);
    *destination = info;
    for (size_t i = 0; i < 60; ++i) {
        if (airtime_bucket_ms[i] && minute - airtime_bucket_minute[i] < 60) {
            last_hour_ms += airtime_bucket_ms[i];
        }
    }
    taskEXIT_CRITICAL(&info_lock);
    destination->airtime_last_hour_ms = last_hour_ms;
}

bool lora_service_read_log(char *destination, size_t capacity, uint32_t *version)
{
    if (!destination || capacity == 0 || !version) {
        return false;
    }
    static char copy[LogLines][LogLineSize];
    taskENTER_CRITICAL(&info_lock);
    const uint32_t current = log_version;
    const size_t count = log_count;
    const size_t first = (log_next + LogLines - count) % LogLines;
    if (current != *version) {
        memcpy(copy, log_lines, sizeof(copy));
    }
    taskEXIT_CRITICAL(&info_lock);
    if (current == *version) {
        return false;
    }
    *version = current;
    destination[0] = '\0';
    for (size_t i = 0; i < count; ++i) {
        if (i) {
            strlcat(destination, "\n", capacity);
        }
        strlcat(destination, copy[(first + i) % LogLines], capacity);
    }
    return true;
}
