#pragma once

/** Play each tutorial screen's GIF while that screen is shown. Only one GIF exists at a time: each
 * needs a 663x388 frame buffer in LVGL's heap. Call from the LVGL task, after ui_init(). */
void tutorial_init();
