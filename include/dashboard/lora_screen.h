#pragma once

#include <lvgl.h>

// The device dashboard's LoRa page, opened with the Info button on the dashboard's LoRa card:
// everything the radio knows (connection, channel, power, airtime, downlinks) and the LoRa
// messages from the serial monitor.

/** Build the page; Back goes to back_screen. Call once, from the LVGL task. */
void lora_screen_create(lv_obj_t *back_screen);
/** Show the page. */
void lora_screen_open();
/** Keep the page up to date while it shows. Call from the LVGL task. */
void lora_screen_tick();
