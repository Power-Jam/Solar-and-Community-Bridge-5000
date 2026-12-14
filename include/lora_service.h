#ifndef LORA_SERVICE_H
#define LORA_SERVICE_H

#include <stddef.h>
#include <stdint.h>

// Each uplink type has its own FPort; chirpstack/payload_formatter.js decodes them on ChirpStack.
enum class LoraUplink : uint8_t {
    Temperature = 1 << 0, // FPort 10
    Energy = 1 << 1,      // FPort 20
    Gps = 1 << 2,         // FPort 40
    Memory = 1 << 3,      // FPort 50
};

// What the dashboard's LoRa page shows. Times are millis() values.
struct LoraInfo {
    bool joined;
    uint32_t uplinks_sent;        // since start-up
    bool has_uplink;
    const char *last_uplink_name; // "Temperature", "GPS", ...
    uint32_t last_uplink_ms;
    uint32_t last_airtime_ms;     // time on air of the last uplink
    uint32_t frame_counter;       // FCnt of the last uplink
    int16_t last_power_dbm;       // transmit power of the last uplink
    float last_frequency_mhz;
    uint32_t airtime_last_hour_ms; // joins included
    uint32_t wait_ms;             // until the airtime limit allows the next send
    uint32_t downlinks_received;
    bool has_downlink;
    uint32_t last_downlink_ms;
    float downlink_rssi_dbm;
    float downlink_snr_db;
};

void lora_service_init();
bool lora_service_request_uplink(LoraUplink uplink);
bool lora_service_read_status(char *destination, size_t capacity);
bool lora_service_read_downlink(char *destination, size_t capacity);
void lora_service_info(LoraInfo *info);
// The last 40 LoRa messages (as on the serial monitor, with the time), oldest first, one per
// line. Returns false and leaves destination alone when nothing changed since *version.
bool lora_service_read_log(char *destination, size_t capacity, uint32_t *version);

#endif
