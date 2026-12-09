#include "shop_catalog.h"

#include <Arduino.h>

#include <atomic>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace
{
constexpr const char *CatalogFile = "/sdcard/assets/shop/items.csv";
constexpr const char *NewCatalogFile = "/sdcard/assets/shop/items.new";
// Kept the same as the header of sd/assets/shop/items.csv.
constexpr const char *CatalogHeader =
    "# Shop products, one per line, in the order the shop shows them. Lines starting with # are skipped.\n"
    "# The shop dashboard on the device rewrites this file when an admin adds or deletes a product or\n"
    "# changes a price; `pio run -t uploadfs` puts the version from the repository back.\n"
    "#\n"
    "# id     1 to 32, a different number for every product. It names the product's pictures; a product\n"
    "#        without them shows its name on its shop card instead:\n"
    "#          shop/item-<id>.jpg          popup picture, 108 x 133\n"
    "#          shop/item-<id>-card.jpg     shop card picture, 77 x 96 (tools/make_shop_cards.py makes it)\n"
    "#          shop/item-<id>-outfit.jpg   profile outfit preview, 52 x 64\n"
    "#          figure/item-<id>.lay        on the dress-up figure\n"
    "#          figure/item-<id>-back.lay   back only: the part behind the figure\n"
    "#          figure/item-<id>-seated.lay feet only: on the seated avatar\n"
    "# name   at most 23 characters, no commas\n"
    "# place  head, neck, back, top, scarf or feet; wearing a product takes off the others in its place\n"
    "# price  coins, 0 to 500\n"
    "#\n"
    "# id,name,place,price\n";
const char *const *const PlaceNames = ShopPlaceNames;

std::atomic<const ShopCatalog *> published{nullptr};

// Trims spaces around a field in place.
char *trim(char *text)
{
    while (isspace(static_cast<unsigned char>(*text))) {
        ++text;
    }
    char *end = text + strlen(text);
    while (end > text && isspace(static_cast<unsigned char>(end[-1]))) {
        *--end = '\0';
    }
    return text;
}

bool parse_number(const char *text, long low, long high, long *value)
{
    char *end = nullptr;
    *value = strtol(text, &end, 10);
    return *text && end && *end == '\0' && *value >= low && *value <= high;
}

void add_file(ShopCatalog &catalog, const char *format, unsigned id)
{
    snprintf(catalog.files[catalog.file_count++], ShopPathSize, format, id);
}

// One "id,name,place,price" line; false (with a message) if it is not a valid new item.
bool parse_line(ShopCatalog &catalog, char *line, unsigned line_number)
{
    char *fields[4] = {};
    size_t field_count = 0;
    for (char *field = line; field && field_count < 4; ++field_count) {
        char *comma = strchr(field, ',');
        if (comma) {
            *comma = '\0';
        }
        fields[field_count] = trim(field);
        field = comma ? comma + 1 : nullptr;
    }

    long id = 0;
    long price = 0;
    int place = -1;
    if (field_count == 4) {
        for (int p = 0; p < ShopPlaceCount; ++p) {
            if (strcasecmp(fields[2], PlaceNames[p]) == 0) {
                place = p;
            }
        }
    }
    const char *problem = nullptr;
    if (field_count != 4) {
        problem = "expected id,name,place,price";
    } else if (!parse_number(fields[0], 1, ShopMaxItems, &id)) {
        problem = "id must be 1 to 32";
    } else if (!*fields[1] || strlen(fields[1]) >= ShopNameSize) {
        problem = "name must be 1 to 23 characters";
    } else if (place < 0) {
        problem = "place must be head, neck, back, top, scarf or feet";
    } else if (!parse_number(fields[3], 0, ShopMaxPrice, &price)) {
        problem = "price must be 0 to 500";
    } else if (catalog.count == ShopMaxItems) {
        problem = "too many items";
    }
    for (size_t i = 0; !problem && i < catalog.count; ++i) {
        if (catalog.items[i].id == id) {
            problem = "id used twice";
        }
    }
    if (problem) {
        Serial.printf("[Shop] items.csv line %u skipped: %s\n", line_number, problem);
        return false;
    }

    ShopItemInfo &item = catalog.items[catalog.count++];
    item.id = static_cast<uint8_t>(id);
    item.place = static_cast<ShopPlace>(place);
    item.price = static_cast<int16_t>(price);
    strlcpy(item.name, fields[1], sizeof(item.name));

    const unsigned number = static_cast<unsigned>(id);
    add_file(catalog, "S:/assets/shop/item-%u-card.jpg", number);
    add_file(catalog, "S:/assets/shop/item-%u.jpg", number);
    add_file(catalog, "S:/assets/shop/item-%u-outfit.jpg", number);
    add_file(catalog, "S:/assets/figure/item-%u.lay", number);
    if (item.place == PlaceBack) {
        add_file(catalog, "S:/assets/figure/item-%u-back.lay", number);
    } else if (item.place == PlaceFeet) {
        add_file(catalog, "S:/assets/figure/item-%u-seated.lay", number);
    }
    return true;
}
}

const ShopCatalog *shop_catalog_read()
{
    auto *catalog = static_cast<ShopCatalog *>(ps_calloc(1, sizeof(ShopCatalog)));
    FILE *file = catalog ? fopen(CatalogFile, "r") : nullptr;
    if (!file) {
        // An empty shop, to which an admin can still add products.
        Serial.println("[Shop] No assets/shop/items.csv: the shop is empty");
        return catalog;
    }
    char line[128];
    unsigned line_number = 0;
    while (fgets(line, sizeof(line), file)) {
        ++line_number;
        char *text = trim(line);
        if (*text && *text != '#') {
            parse_line(*catalog, text, line_number);
        }
    }
    fclose(file);
    Serial.printf("[Shop] %u item(s) in items.csv\n", static_cast<unsigned>(catalog->count));
    return catalog;
}

bool shop_catalog_write(const ShopItemInfo *items, size_t count)
{
    // Written next to the old file first, so a failed write leaves the old list in place.
    FILE *file = fopen(NewCatalogFile, "w");
    bool ok = file && fputs(CatalogHeader, file) >= 0;
    for (size_t i = 0; ok && i < count; ++i) {
        ok = fprintf(file, "%u,%s,%s,%d\n", static_cast<unsigned>(items[i].id), items[i].name,
                     PlaceNames[items[i].place], static_cast<int>(items[i].price)) > 0;
    }
    if (file) {
        ok = fclose(file) == 0 && ok;
    }
    // FAT cannot rename over an existing file.
    ok = ok && (remove(CatalogFile) == 0 || errno == ENOENT) && rename(NewCatalogFile, CatalogFile) == 0;
    if (!ok) {
        remove(NewCatalogFile);
        Serial.println("[Shop] Writing items.csv failed");
    }
    return ok;
}

void shop_catalog_delete_pictures(uint8_t id)
{
    const char *const formats[] = {
        "/sdcard/assets/shop/item-%u.jpg",       "/sdcard/assets/shop/item-%u-card.jpg",
        "/sdcard/assets/shop/item-%u-outfit.jpg", "/sdcard/assets/figure/item-%u.lay",
        "/sdcard/assets/figure/item-%u-back.lay", "/sdcard/assets/figure/item-%u-seated.lay",
    };
    char path[ShopPathSize + 8];
    for (const char *format : formats) {
        snprintf(path, sizeof(path), format, static_cast<unsigned>(id));
        if (remove(path) == 0) {
            Serial.printf("[Shop] Deleted %s\n", path);
        }
    }
}

void shop_catalog_publish(const ShopCatalog *catalog)
{
    published.store(catalog, std::memory_order_release);
}

const ShopCatalog *shop_catalog()
{
    return published.load(std::memory_order_acquire);
}
