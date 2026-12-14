#pragma once

#include <lvgl.h>

// The device dashboard's WiFi screen, laid out like a phone's: the networks in range with their
// signal, whether they need a password and whether they are saved or in use. Tapping one connects
// to it (an open or saved network), asks for its password, or offers Connect / Forget for a saved
// one. "Other network..." is for a network that does not show its name. The list looks again every
// 15 s while the screen is open; Refresh looks at once.

/** Build the screen; Close goes back to back_screen. Call once, from the LVGL task. */
void wifi_screen_create(lv_obj_t *back_screen);
/** Show the screen and look for networks. */
void wifi_screen_open();
/** The WiFi status text (from wifi_read_status), for the screen's header. */
void wifi_screen_status(const char *text);
/** Keep the list up to date while the screen shows. Call from the LVGL task. */
void wifi_screen_tick();
