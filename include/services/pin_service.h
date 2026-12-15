#pragma once

#include <stddef.h>
#include <stdint.h>

// The dashboard PIN. It is chosen on the board the first time a dashboard is opened; only a salted
// PBKDF2 hash of it is saved (NVS namespace "dash-pin"), never the PIN itself. After a few wrong
// tries, the next try has to wait, longer after each further wrong one (also across restarts).
// Forgotten PIN: build once with RESET_DASHBOARD_PIN=1 (see app_start.h).

constexpr size_t PinMinLength = 4;
constexpr size_t PinMaxLength = 8;

/** Opens the saved PIN; with RESET_DASHBOARD_PIN, forgets it. Call once at start-up. */
void pin_service_init();
/** Whether a PIN has been chosen. */
bool pin_is_set();
/** Seconds before the next try is allowed (0: now). */
uint32_t pin_wait_seconds();
/** Checks the PIN. False when it is wrong, when there is none, or when a try is not allowed yet. */
bool pin_check(const char *pin);
/** Saves a new PIN (PinMinLength to PinMaxLength digits). False if it is not valid or not saved. */
bool pin_set(const char *pin);
