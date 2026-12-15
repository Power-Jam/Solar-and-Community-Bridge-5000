#include "pin_service.h"

#include "app_start.h"

#include <Arduino.h>
#include <Preferences.h>
#include <esp_random.h>
#include <mbedtls/pkcs5.h>

#include <cstring>

namespace
{
constexpr uint8_t RecordVersion = 1;
constexpr uint32_t Iterations = 10000;  // about a tenth of a second per try on the P4
constexpr uint8_t FreeTries = 5;
constexpr uint32_t FirstWaitMs = 30 * 1000;
constexpr uint32_t LongestWaitMs = 15 * 60 * 1000;

struct PinRecord {
    uint8_t version;
    uint8_t salt[16];
    uint8_t hash[32];
};

Preferences preferences;
bool storage_ready = false;
bool record_loaded = false;
PinRecord record{};
uint8_t failures = 0;
uint32_t wait_from_ms = 0;
uint32_t wait_ms = 0;

bool valid_pin(const char *pin)
{
    const size_t length = strlen(pin);
    return length >= PinMinLength && length <= PinMaxLength && strspn(pin, "0123456789") == length;
}

bool derive(const char *pin, const uint8_t salt[16], uint8_t hash[32])
{
    return mbedtls_pkcs5_pbkdf2_hmac_ext(MBEDTLS_MD_SHA256, reinterpret_cast<const unsigned char *>(pin),
                                         strlen(pin), salt, 16, Iterations, 32, hash) == 0;
}

// Compares every byte, so the time taken does not show how much matched.
bool same(const uint8_t *a, const uint8_t *b, size_t size)
{
    uint8_t difference = 0;
    for (size_t i = 0; i < size; ++i) {
        difference |= a[i] ^ b[i];
    }
    return difference == 0;
}

void start_wait()
{
    if (failures < FreeTries) {
        wait_ms = 0;
        return;
    }
    const uint8_t extra = failures - FreeTries;
    wait_ms = extra >= 5 ? LongestWaitMs : FirstWaitMs << extra;
    if (wait_ms > LongestWaitMs) {
        wait_ms = LongestWaitMs;
    }
    wait_from_ms = millis();
}
}

void pin_service_init()
{
    storage_ready = preferences.begin("dash-pin", false);
    if (!storage_ready) {
        Serial.println("[PIN] NVS unavailable; the dashboards cannot be unlocked");
        return;
    }
#if RESET_DASHBOARD_PIN
    preferences.clear();
    Serial.println("[PIN] RESET_DASHBOARD_PIN: the dashboard PIN is forgotten; choose a new one");
#endif
    record_loaded = preferences.getBytes("record", &record, sizeof(record)) == sizeof(record) &&
                    record.version == RecordVersion;
    failures = preferences.getUChar("failures", 0);
    start_wait();  // a restart does not skip a wait
}

bool pin_is_set()
{
    return record_loaded;
}

uint32_t pin_wait_seconds()
{
    const uint32_t waited = millis() - wait_from_ms;
    return waited >= wait_ms ? 0 : (wait_ms - waited + 999) / 1000;
}

bool pin_check(const char *pin)
{
    if (!record_loaded || pin_wait_seconds() > 0) {
        return false;
    }
    uint8_t hash[32];
    const bool right = valid_pin(pin) && derive(pin, record.salt, hash) && same(hash, record.hash, sizeof(hash));
    memset(hash, 0, sizeof(hash));
    const uint8_t now = right ? 0 : (failures < 255 ? failures + 1 : 255);
    if (now != failures) {
        failures = now;
        preferences.putUChar("failures", failures);
    }
    start_wait();
    return right;
}

bool pin_set(const char *pin)
{
    if (!storage_ready || !valid_pin(pin)) {
        return false;
    }
    PinRecord fresh{};
    fresh.version = RecordVersion;
    esp_fill_random(fresh.salt, sizeof(fresh.salt));
    if (!derive(pin, fresh.salt, fresh.hash) || preferences.putBytes("record", &fresh, sizeof(fresh)) != sizeof(fresh)) {
        return false;
    }
    record = fresh;
    record_loaded = true;
    failures = 0;
    preferences.putUChar("failures", 0);
    start_wait();
    return true;
}
