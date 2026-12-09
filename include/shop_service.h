#pragma once

/** Hook up the shop page (the craft shop's catalogue and its product popup). The cards appear once the storage task has read the craft shop's files (craft_store).
 * Call after users_init(). */
void shop_init();
/** Build the cards once the products are in and again when the dashboard changes them, and show
 * photos as they finish loading. Call from the LVGL task, after users_tick(). */
void shop_tick();
