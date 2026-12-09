#pragma once

#include "shop_catalog.h"

#include <stddef.h>
#include <stdint.h>

/** Hook up the shop page and the Buy & wear popup. The cards appear once the storage task has read
 * assets/shop/items.csv. Call after users_init(). */
void shop_init();
/** Build the cards once the product list is in, and show pictures as they finish loading. Call from
 * the LVGL task, after users_tick(). */
void shop_tick();
/** Whether the product list has been read from items.csv; until then it cannot be changed. */
bool shop_items_loaded();
/** The shop's products, in the order of the shop. */
const ShopItemInfo *shop_items(size_t *count);
/** Make the shop's products these, in this order, and write them to items.csv. A product with id 0
 * is new and gets a free id. Products left out are deleted: their pictures are deleted from the
 * storage and no learner owns them any more. False, with nothing changed, if items.csv could not
 * be written. */
bool shop_replace_items(const ShopItemInfo *items, size_t count);
