#pragma once

#include <stddef.h>
#include <stdint.h>

// The connection to the shop's web API (a FastAPI server, e.g. http://192.168.98.230:8000, whose
// documentation is at /api/redoc). Its address and login (HTTP Basic) are saved in flash and set on
// the shop dashboard (Server tab). Requests run in their own task, so the screen never waits for the network.

constexpr size_t ApiUrlSize = 96;
constexpr size_t ApiEmailSize = 64;
constexpr size_t ApiPasswordSize = 64;

struct ApiSettings {
    char url[ApiUrlSize];  // without a trailing slash, e.g. "http://192.168.98.230:8000"
    char email[ApiEmailSize];  // the login is an email address
    char password[ApiPasswordSize];
};

/** Load the saved settings and start the task. Once WiFi is up it tests the saved connection. */
void api_init();
/** The saved settings (the password included, for the form). */
void api_settings(ApiSettings *settings);
/** Save new settings and test them. False if they could not be queued. */
bool api_save_and_test(const ApiSettings &settings);
/** Test the saved settings again. */
bool api_test();
/** The latest connection status, such as "Connected as Thandi (thandi@...)". */
void api_status(char *output, size_t output_size);
/** Whether the latest test logged in. */
bool api_connected();
/** Changes every time the status does, so screens know when to show it again. */
uint32_t api_status_version();
