#pragma once

/** Hook up the shop page (the craft shop's catalogue and its product popup). The cards show the products from the shop's web server (api_service).
 * Call after users_init(). */
void shop_init();
/** Build the cards again for every new load from the server, and show
 * photos as they finish loading. Call from the LVGL task, after users_tick(). */
void shop_tick();
