#pragma once

#include <lvgl.h>

// The one on-screen keyboard of the device, as the shop dashboard introduced it: LVGL's own
// keyboard in the default theme, across the bottom of the screen. Every screen that types text
// uses this, so they all look and work the same.

constexpr int32_t AppKeyboardHeight = 270;

/** A keyboard across the bottom of parent, not yet attached to a text field. */
lv_obj_t *app_keyboard_create(lv_obj_t *parent, int32_t height = AppKeyboardHeight);
