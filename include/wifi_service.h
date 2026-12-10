#pragma once

#include <stddef.h>
#include <stdint.h>

// WiFi on the C6 (ESP-Hosted). Up to WifiMaxSaved networks are kept in flash, the most recently
// used first. At start-up, and whenever the connection is lost for a while, the device scans and
// connects to the saved network with the strongest signal, then tries the others; when none is in
// range it tries again every 30 s. A network is saved (or moved to the front) once it connected.

constexpr size_t WifiMaxSaved = 5;
constexpr size_t WifiSsidSize = 33;
constexpr size_t WifiMaxScan = 24;

// One network in range, from the latest scan.
struct WifiNetwork {
    char ssid[WifiSsidSize];
    int8_t rssi;   // dBm: -50 is strong, -85 weak
    bool secured;  // needs a password
};

// on_host_ready runs once WiFi has set up the SDMMC host that the SD card shares.
void wifi_init(void (*on_host_ready)());
/** Connect to a new network (or a saved one with a new password); saved once it connects. */
bool wifi_submit_credentials(const char *ssid, const char *password);
/** Connect to a saved network, with its saved password. */
bool wifi_connect_saved(const char *ssid);
/** Remove a saved network; if it is the one in use, another saved one is looked for. */
bool wifi_forget(const char *ssid);
bool wifi_read_status(char *output, size_t output_size);

/** The saved networks' names, most recently used first. Returns how many there are. */
size_t wifi_saved_networks(char names[][WifiSsidSize], size_t max);
/** The network in use, or "" while not connected. */
void wifi_current_ssid(char *output, size_t output_size);
/** Changes when the saved list or the network in use changes. */
uint32_t wifi_saved_version();

/** Look for networks in range (takes a few seconds; while connecting it waits for that first). */
bool wifi_scan();
/** The networks of the latest scan, strongest first, each name once. scanning: a scan is running;
 * failed: the latest scan did not work. Returns how many there are. */
size_t wifi_scan_results(WifiNetwork *networks, size_t max, bool *scanning, bool *failed);
/** Changes when a scan starts or ends. */
uint32_t wifi_scan_version();
