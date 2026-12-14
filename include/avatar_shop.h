#pragma once

/** Hook up the avatar shop (its 12 cards and the Buy & wear popup) and the profile's dress-up
 * figure and outfit preview. Call after users_init(). */
void avatar_shop_init();
/** Show the dress-up figure's layers as they finish loading. Call from the LVGL task, after users_tick(). */
void avatar_shop_tick();
