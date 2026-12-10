#include "wifi_service.h"

#include "time_service.h"

#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

#include <cstring>

namespace
{
constexpr uint32_t ConnectTimeoutMs = 15000;   // per network, before the next one is tried
constexpr uint32_t LostTimeoutMs = 15000;      // a lost connection: the C6 tries this long itself
constexpr uint32_t RetryAfterMs = 30000;       // nothing in range: scan again after this
constexpr uint32_t ManualFailShownMs = 5000;   // a failed new login is shown this long

struct Network {
    char ssid[WifiSsidSize];
    char password[65];
};

// In flash under "networks"; the most recently used first.
struct SavedNetworks {
    uint8_t count;
    Network items[WifiMaxSaved];
};

enum class CommandType : uint8_t { Connect, ConnectSaved, Forget, Scan };

struct WifiCommand {
    CommandType type;
    Network network;
};

struct WifiStatus {
    char text[160];
};

enum class Phase : uint8_t { Idle, Connecting, Connected, Waiting };

QueueHandle_t commands;
QueueHandle_t statuses;
void (*host_ready_callback)();

// Shared with the LVGL task: the saved names and the network in use.
SemaphoreHandle_t shared_lock;
char shared_names[WifiMaxSaved][WifiSsidSize];
size_t shared_count = 0;
char shared_current[WifiSsidSize] = "";
volatile uint32_t shared_version = 0;
WifiNetwork shared_scan[WifiMaxScan];
size_t shared_scan_count = 0;
bool shared_scanning = false;
bool shared_scan_failed = false;
volatile uint32_t scan_version = 0;

// The WiFi task's own state.
Preferences preferences;
bool storage_ready = false;
SavedNetworks saved{};
Network candidates[WifiMaxSaved];
size_t candidate_count = 0;
size_t candidate_index = 0;
bool manual = false;  // connecting to a login typed in: saved only once it works
Network manual_network{};
Phase phase = Phase::Idle;
uint32_t phase_at = 0;
uint32_t wait_ms = 0;
char note[160] = "";
WifiNetwork scan_results[WifiMaxScan];  // the WiFi task's copy of the latest scan
size_t scan_count = 0;
bool scan_wanted = false;  // asked for while connecting: done once that is over

void publish_status(const char *text)
{
    WifiStatus status{};
    strlcpy(status.text, text, sizeof(status.text));
    if (statuses && xQueueOverwrite(statuses, &status) != pdTRUE) {
        Serial.println("[WiFi] Unable to publish WiFi status");
    }
}

void share(const char *current)
{
    xSemaphoreTake(shared_lock, portMAX_DELAY);
    shared_count = saved.count;
    for (size_t i = 0; i < saved.count; ++i) {
        strlcpy(shared_names[i], saved.items[i].ssid, WifiSsidSize);
    }
    strlcpy(shared_current, current, sizeof(shared_current));
    ++shared_version;
    xSemaphoreGive(shared_lock);
}

void save_list()
{
    if (storage_ready && preferences.putBytes("networks", &saved, sizeof(saved)) != sizeof(saved)) {
        Serial.println("[WiFi] Saving the networks failed");
    }
}

int find_saved(const char *ssid)
{
    for (size_t i = 0; i < saved.count; ++i) {
        if (strcmp(saved.items[i].ssid, ssid) == 0) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// To the front of the list (added, or with its new password); the oldest drops off a full list.
void remember(const Network &network)
{
    const int found = find_saved(network.ssid);
    if (found == 0 && strcmp(saved.items[0].password, network.password) == 0) {
        return;  // already first, nothing to write
    }
    size_t last = found >= 0 ? static_cast<size_t>(found)
                             : (saved.count < WifiMaxSaved ? saved.count : WifiMaxSaved - 1);
    for (size_t i = last; i > 0; --i) {
        saved.items[i] = saved.items[i - 1];
    }
    saved.items[0] = network;
    if (found < 0 && saved.count < WifiMaxSaved) {
        ++saved.count;
    }
    save_list();
}

void forget(const char *ssid)
{
    const int found = find_saved(ssid);
    if (found < 0) {
        return;
    }
    for (size_t i = static_cast<size_t>(found); i + 1 < saved.count; ++i) {
        saved.items[i] = saved.items[i + 1];
    }
    --saved.count;
    saved.items[saved.count] = Network{};
    save_list();
}

void load_list()
{
    saved = SavedNetworks{};
    if (!storage_ready) {
        return;
    }
    if (preferences.getBytes("networks", &saved, sizeof(saved)) == sizeof(saved) && saved.count <= WifiMaxSaved) {
        for (size_t i = 0; i < saved.count; ++i) {
            if (saved.items[i].ssid[WifiSsidSize - 1] || saved.items[i].password[sizeof(Network::password) - 1]) {
                saved = SavedNetworks{};
                break;
            }
        }
        return;
    }
    saved = SavedNetworks{};
    // The single login from before there was a list becomes its first entry.
    Network old{};
    if (preferences.getBytes("credentials", &old, sizeof(old)) == sizeof(old) && old.ssid[0] &&
        !old.ssid[WifiSsidSize - 1] && !old.password[sizeof(old.password) - 1]) {
        saved.items[0] = old;
        saved.count = 1;
        save_list();
        preferences.remove("credentials");
        Serial.printf("[WiFi] Moved the saved login for %s into the list\n", old.ssid);
    }
}

void enter(Phase next)
{
    phase = next;
    phase_at = millis();
}

void wait(uint32_t ms, const char *text)
{
    strlcpy(note, text, sizeof(note));
    wait_ms = ms;
    enter(Phase::Waiting);
}

void connect_to(const Network &network)
{
    Serial.printf("[WiFi] Connecting to %s\n", network.ssid);
    WiFi.disconnect(false);
    WiFi.begin(network.ssid, network.password);
    enter(Phase::Connecting);
}

void share_scan(bool scanning, bool failed)
{
    xSemaphoreTake(shared_lock, portMAX_DELAY);
    memcpy(shared_scan, scan_results, sizeof(shared_scan));
    shared_scan_count = scan_count;
    shared_scanning = scanning;
    shared_scan_failed = failed;
    ++scan_version;
    xSemaphoreGive(shared_lock);
}

// Scan into scan_results (each name once, at its strongest, strongest first) and share them.
// Returns false when the scan did not work; no networks at all is taken as that too.
bool scan()
{
    share_scan(true, false);
    const int found = WiFi.scanNetworks(false, false);
    scan_count = 0;
    for (int n = 0; n < found; ++n) {
        const String ssid = WiFi.SSID(n);
        if (!ssid.length() || ssid.length() >= WifiSsidSize) {
            continue;  // hidden networks have no name
        }
        const int8_t rssi = static_cast<int8_t>(WiFi.RSSI(n));
        size_t at = 0;
        while (at < scan_count && strcmp(scan_results[at].ssid, ssid.c_str()) != 0) {
            ++at;
        }
        if (at < scan_count) {
            if (rssi <= scan_results[at].rssi) {
                continue;
            }
            // Stronger than before: taken out, and sorted in again below.
            for (size_t i = at; i + 1 < scan_count; ++i) {
                scan_results[i] = scan_results[i + 1];
            }
            --scan_count;
        } else if (scan_count == WifiMaxScan && rssi <= scan_results[scan_count - 1].rssi) {
            continue;
        }
        WifiNetwork network{};
        strlcpy(network.ssid, ssid.c_str(), sizeof(network.ssid));
        network.rssi = rssi;
        network.secured = WiFi.encryptionType(n) != WIFI_AUTH_OPEN;
        size_t place = scan_count < WifiMaxScan ? scan_count++ : WifiMaxScan - 1;
        while (place > 0 && scan_results[place - 1].rssi < rssi) {
            scan_results[place] = scan_results[place - 1];
            --place;
        }
        scan_results[place] = network;
    }
    WiFi.scanDelete();
    const bool ok = found > 0;
    Serial.printf("[WiFi] Scan: %d results, %u networks\n", found, static_cast<unsigned>(scan_count));
    share_scan(false, !ok);
    return ok;
}

// The saved networks in range, strongest first. Without a scan (it failed): all of them, in order.
void choose_candidates()
{
    candidate_count = 0;
    candidate_index = 0;
    publish_status("Looking for saved WiFi...");
    if (!scan()) {
        Serial.println("[WiFi] Scan failed or empty: trying every saved network");
        for (size_t i = 0; i < saved.count; ++i) {
            candidates[candidate_count++] = saved.items[i];
        }
        return;
    }
    // scan_results is strongest first, so the candidates are too.
    for (size_t n = 0; n < scan_count; ++n) {
        const int found = find_saved(scan_results[n].ssid);
        if (found >= 0) {
            candidates[candidate_count++] = saved.items[found];
        }
    }
    Serial.printf("[WiFi] %u saved networks in range\n", static_cast<unsigned>(candidate_count));
}

// Look for a saved network and connect to the best one.
void start_auto()
{
    manual = false;
    if (!saved.count) {
        enter(Phase::Idle);
        return;
    }
    choose_candidates();
    if (!candidate_count) {
        wait(RetryAfterMs, "No saved WiFi in range / looking again in 30 s");
        return;
    }
    connect_to(candidates[0]);
}

bool connected()
{
    return WiFi.STA.connected() && WiFi.STA.hasIP();
}

void handle(const WifiCommand &command)
{
    if (command.type == CommandType::Scan) {
        // A scan while connecting could upset the connection: it waits until that is over.
        if (phase == Phase::Connecting) {
            scan_wanted = true;
        } else {
            scan();
        }
    } else if (command.type == CommandType::Connect) {
        manual = true;
        manual_network = command.network;
        candidate_count = 0;
        connect_to(manual_network);
    } else if (command.type == CommandType::ConnectSaved) {
        const int found = find_saved(command.network.ssid);
        if (found >= 0) {
            manual = false;
            candidates[0] = saved.items[found];
            candidate_count = 1;
            candidate_index = 0;
            connect_to(candidates[0]);
        }
    } else {
        const bool in_use = connected() && WiFi.SSID() == command.network.ssid;
        forget(command.network.ssid);
        share(connected() && !in_use ? WiFi.SSID().c_str() : "");
        if (in_use) {
            WiFi.disconnect(false);
            start_auto();
        } else if (!saved.count && !manual && phase != Phase::Connected) {
            // Nothing left to look for (a login being typed in still gets its chance).
            WiFi.disconnect(false);
            enter(Phase::Idle);
        }
    }
}

// Every 100 ms: move on when a connection works, fails or is lost.
void step()
{
    const uint32_t in_phase = millis() - phase_at;
    switch (phase) {
    case Phase::Connecting:
        if (connected()) {
            const String ssid = WiFi.SSID();
            if (manual) {
                remember(manual_network);
                manual = false;
            } else {
                const int found = find_saved(ssid.c_str());
                if (found >= 0) {
                    remember(saved.items[found]);  // most recently used first
                }
            }
            time_service_start_ntp();  // only once, inside
            share(ssid.c_str());
            enter(Phase::Connected);
        } else if (in_phase > ConnectTimeoutMs) {
            if (manual) {
                char text[160];
                snprintf(text, sizeof(text), "Could not connect to %s / check the name and password",
                         manual_network.ssid);
                manual = false;
                wait(ManualFailShownMs, text);
            } else if (++candidate_index < candidate_count) {
                connect_to(candidates[candidate_index]);
            } else {
                wait(RetryAfterMs, "No saved WiFi connected / trying again in 30 s");
            }
        }
        break;
    case Phase::Connected:
        if (connected()) {
            phase_at = millis();
        } else if (in_phase > LostTimeoutMs) {
            Serial.println("[WiFi] Connection lost: looking for another saved network");
            share("");
            start_auto();
        }
        break;
    case Phase::Waiting:
        if (connected()) {
            share(WiFi.SSID().c_str());
            enter(Phase::Connected);
        } else if (in_phase > wait_ms) {
            start_auto();
        }
        break;
    case Phase::Idle:
        break;
    }
}

void report()
{
    char text[160];
    if (phase == Phase::Connected && connected()) {
        snprintf(text, sizeof(text), "%s / %s", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
    } else if (phase == Phase::Connected) {
        strlcpy(text, "Connection lost / reconnecting...", sizeof(text));
    } else if (phase == Phase::Connecting) {
        const char *ssid = manual ? manual_network.ssid : candidates[candidate_index].ssid;
        snprintf(text, sizeof(text), "Connecting to %s...", ssid);
    } else if (phase == Phase::Waiting) {
        strlcpy(text, note, sizeof(text));
    } else {
        strlcpy(text, "Not configured / tap WiFi setup", sizeof(text));
    }
    publish_status(text);
}

void wifi_task(void *)
{
    storage_ready = preferences.begin("crow-wifi", false);
    load_list();

    WiFi.setPins(18, 19, 17, 16, 15, 14, 32);
    const bool wifi_available = WiFi.mode(WIFI_STA);
    host_ready_callback();
    share("");
    if (!storage_ready) {
        publish_status("WiFi settings storage unavailable");
    }
    if (!wifi_available) {
        publish_status("C6 unavailable / check ESP-Hosted firmware");
    } else {
        start_auto();
    }

    uint32_t report_at = 0;
    for (;;) {
        WifiCommand command{};
        if (xQueueReceive(commands, &command, pdMS_TO_TICKS(100)) == pdTRUE && wifi_available) {
            handle(command);
            report_at = 0;
        }
        if (!wifi_available) {
            if (millis() - report_at >= 2000) {
                publish_status("C6 unavailable / check firmware and restart");
                report_at = millis();
            }
            continue;
        }
        step();
        if (scan_wanted && phase != Phase::Connecting) {
            scan_wanted = false;
            scan();
        }
        if (millis() - report_at >= 2000) {
            report();
            report_at = millis();
        }
    }
}

bool send(const WifiCommand &command)
{
    return commands && xQueueSend(commands, &command, 0) == pdTRUE;
}
}

void wifi_init(void (*on_host_ready)())
{
    host_ready_callback = on_host_ready;
    commands = xQueueCreate(4, sizeof(WifiCommand));
    statuses = xQueueCreate(1, sizeof(WifiStatus));
    shared_lock = xSemaphoreCreateMutex();
    if (!commands || !statuses || !shared_lock) {
        Serial.println("[WiFi] Unable to create WiFi queues");
        on_host_ready();
        return;
    }

    const BaseType_t created = xTaskCreate(wifi_task, "wifi", 8192, nullptr, 1, nullptr);
    if (created != pdPASS) {
        Serial.println("[WiFi] Unable to start WiFi task");
        on_host_ready();
        vQueueDelete(commands);
        vQueueDelete(statuses);
        commands = nullptr;
        statuses = nullptr;
    }
}

bool wifi_submit_credentials(const char *ssid, const char *password)
{
    if (!ssid || !password || !*ssid || strlen(ssid) >= WifiSsidSize ||
        strlen(password) >= sizeof(Network::password)) {
        return false;
    }
    WifiCommand command{};
    command.type = CommandType::Connect;
    strlcpy(command.network.ssid, ssid, sizeof(command.network.ssid));
    strlcpy(command.network.password, password, sizeof(command.network.password));
    return send(command);
}

bool wifi_connect_saved(const char *ssid)
{
    if (!ssid || strlen(ssid) >= WifiSsidSize) {
        return false;
    }
    WifiCommand command{};
    command.type = CommandType::ConnectSaved;
    strlcpy(command.network.ssid, ssid, sizeof(command.network.ssid));
    return send(command);
}

bool wifi_forget(const char *ssid)
{
    if (!ssid || strlen(ssid) >= WifiSsidSize) {
        return false;
    }
    WifiCommand command{};
    command.type = CommandType::Forget;
    strlcpy(command.network.ssid, ssid, sizeof(command.network.ssid));
    return send(command);
}

bool wifi_read_status(char *output, size_t output_size)
{
    if (!statuses || !output || output_size == 0) {
        return false;
    }

    WifiStatus status{};
    if (xQueueReceive(statuses, &status, 0) != pdTRUE) {
        return false;
    }
    strlcpy(output, status.text, output_size);
    return true;
}

size_t wifi_saved_networks(char names[][WifiSsidSize], size_t max)
{
    if (!shared_lock) {
        return 0;
    }
    xSemaphoreTake(shared_lock, portMAX_DELAY);
    const size_t count = shared_count < max ? shared_count : max;
    for (size_t i = 0; i < count; ++i) {
        strlcpy(names[i], shared_names[i], WifiSsidSize);
    }
    xSemaphoreGive(shared_lock);
    return count;
}

void wifi_current_ssid(char *output, size_t output_size)
{
    if (!output || !output_size) {
        return;
    }
    output[0] = '\0';
    if (!shared_lock) {
        return;
    }
    xSemaphoreTake(shared_lock, portMAX_DELAY);
    strlcpy(output, shared_current, output_size);
    xSemaphoreGive(shared_lock);
}

uint32_t wifi_saved_version()
{
    return shared_version;
}

bool wifi_scan()
{
    WifiCommand command{};
    command.type = CommandType::Scan;
    return send(command);
}

size_t wifi_scan_results(WifiNetwork *networks, size_t max, bool *scanning, bool *failed)
{
    if (!shared_lock) {
        *scanning = false;
        *failed = false;
        return 0;
    }
    xSemaphoreTake(shared_lock, portMAX_DELAY);
    const size_t count = shared_scan_count < max ? shared_scan_count : max;
    memcpy(networks, shared_scan, count * sizeof(WifiNetwork));
    *scanning = shared_scanning;
    *failed = shared_scan_failed;
    xSemaphoreGive(shared_lock);
    return count;
}

uint32_t wifi_scan_version()
{
    return scan_version;
}
