#pragma once

#include <stddef.h>
#include <stdint.h>

// The shop's items, read from assets/shop/items.csv on the picture storage (see that file for
// its format), so items are added, removed or renamed without changing the firmware.

constexpr size_t ShopMaxItems = 32;     // ids 1 to 32: one bit each in a learner's owned/worn items
constexpr size_t ShopNameSize = 24;
constexpr size_t ShopPathSize = 44;
constexpr int32_t ShopMaxPrice = 500;
constexpr size_t ShopMaxFiles = ShopMaxItems * 5;  // see shop_catalog_read()
constexpr const char *const ShopPlaceNames[] = {"head", "neck", "back", "top", "scarf", "feet"};

// Where an item is worn: wearing one takes off the others in the same place.
enum ShopPlace : uint8_t { PlaceHead, PlaceNeck, PlaceBack, PlaceTop, PlaceScarf, PlaceFeet, ShopPlaceCount };

struct ShopItemInfo {
    uint8_t id;
    ShopPlace place;
    int16_t price;  // from the file; the shop dashboard can override it
    char name[ShopNameSize];
};

struct ShopCatalog {
    size_t count;
    ShopItemInfo items[ShopMaxItems];
    // The items' pictures as "S:/assets/..." paths, loaded after the fixed pictures.
    size_t file_count;
    char files[ShopMaxFiles][ShopPathSize];
};

/** Read and check items.csv from the mounted storage; without the file, an empty catalog (nullptr
 * only when out of memory). Bad lines are skipped with a message on the serial port. For the
 * storage task. */
const ShopCatalog *shop_catalog_read();
/** Replace items.csv on the storage with these items, in this order. False if it could not be
 * written; the old file is then kept. */
bool shop_catalog_write(const ShopItemInfo *items, size_t count);
/** Delete every picture of the item with this id from the storage. */
void shop_catalog_delete_pictures(uint8_t id);
/** Make the catalog available to every task. It is never freed or changed afterwards; the shop
 * keeps its own copy of the items to change. */
void shop_catalog_publish(const ShopCatalog *catalog);
/** The catalog once the storage task has read it, or nullptr until then. */
const ShopCatalog *shop_catalog();
