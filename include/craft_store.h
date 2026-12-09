#pragma once

#include <stddef.h>
#include <stdint.h>

// The craft shop's records, in CSV files on the picture storage (/sdcard/craft, from sd/craft):
//
//   products.csv  sku,name,category,made_to_order,price,unit_cost,reorder_level,active,opening_stock
//   artisans.csv  id,name,village,skill
//   stock.csv     date,sku,change,type,note       new stock and adjustments, appended, never changed
//   orders.csv    order_id,date,status,sku,qty,unit_price   one line per product in an order
//
// Stock on hand = opening_stock + every stock.csv change - the quantities of Completed order lines
// (a Returned line came back to the shelf, a Cancelled one never left it). Made-to-order products
// are never stocked. Money is in Rand with up to two decimals ("581.50"), kept here in cents.
//
// The storage task reads the files once after the first mount (craft_store_read) and publishes
// them; from then on only the LVGL task reads or changes them, and every change is written to the
// files straight away.

constexpr size_t CraftMaxProducts = 64;
constexpr size_t CraftMaxArtisans = 32;
constexpr size_t CraftMaxOrderLines = 400;
constexpr size_t CraftSkuSize = 8;
constexpr size_t CraftNameSize = 48;
constexpr size_t CraftCategorySize = 24;
constexpr size_t CraftArtisanIdSize = 6;
constexpr size_t CraftOrderIdSize = 16;
constexpr size_t CraftDateSize = 11;  // YYYY-MM-DD
constexpr size_t CraftPathSize = 40;
constexpr size_t CraftMaxFiles = CraftMaxProducts * 2;  // a card photo and a popup photo each

// The dataset's categories, each with the start of its products' SKUs.
constexpr size_t CraftCategoryCount = 6;
extern const char *const CraftCategories[CraftCategoryCount];
extern const char *const CraftCategoryPrefixes[CraftCategoryCount];

struct CraftProduct {
    char sku[CraftSkuSize];
    char name[CraftNameSize];
    char category[CraftCategorySize];
    bool made_to_order;
    bool active;  // inactive products are kept, but not in the shop or the stock lists
    int32_t price;      // cents
    int32_t unit_cost;  // cents
    int32_t reorder_level;
    int32_t opening_stock;
    int32_t on_hand;  // worked out from the files, see above
};

struct CraftArtisan {
    char id[CraftArtisanIdSize];
    char name[32];
    char village[24];
    char skill[16];
};

enum class CraftOrderStatus : uint8_t { Completed, Returned, Cancelled, Count };
extern const char *const CraftOrderStatusNames[static_cast<size_t>(CraftOrderStatus::Count)];

struct CraftOrderLine {
    char order_id[CraftOrderIdSize];
    char date[CraftDateSize];
    CraftOrderStatus status;
    char sku[CraftSkuSize];
    int32_t qty;
    int32_t unit_price;  // cents
};

// In stock.csv: production, damaged or count (a stock count correction).
enum class CraftStockType : uint8_t { Production, Damaged, Correction };

struct CraftStore {
    size_t product_count;
    CraftProduct products[CraftMaxProducts];
    size_t artisan_count;
    CraftArtisan artisans[CraftMaxArtisans];
    size_t order_line_count;
    CraftOrderLine order_lines[CraftMaxOrderLines];
    // Every product's photos as "S:/assets/craft/..." paths, loaded after the fixed pictures.
    // Fixed once published: the storage task reads them while the LVGL task changes the rest.
    size_t file_count;
    char files[CraftMaxFiles][CraftPathSize];
};

/** Read the files from the mounted storage; missing files count as empty. nullptr only when out
 * of memory. Bad lines are skipped with a message on the serial port. For the storage task. */
CraftStore *craft_store_read();
/** Make the records available to the LVGL task; they are never freed. */
void craft_store_publish(CraftStore *store);
/** The records once the storage task has read them, or nullptr until then. LVGL task only, except
 * for files and file_count. */
CraftStore *craft_store();
/** Changes every time the records change, so screens know when to show them again. */
uint32_t craft_store_version();

// --- Changes: LVGL task only. Each returns false, with nothing changed, when the file could not
// be written. ---

/** Write products.csv again after products[] was changed in place (name, price, active, ...). */
bool craft_save_products();
/** Add a product without stock or photos; its SKU is the category's prefix and the next free
 * number. Returns its index, or -1. */
int craft_add_product(const CraftProduct &product);
/** Add stock (positive) or take it away (negative), as a line in stock.csv. For Production the
 * note is the artisan's id; Damaged and Correction are the reasons for an adjustment. */
bool craft_record_stock(size_t product, int32_t change, CraftStockType type, const char *note);
/** Give every line of an order this status; stock follows (only Completed lines are sold). */
bool craft_set_order_status(const char *order_id, CraftOrderStatus status);

// --- Helpers ---

/** The product with this SKU, or -1. */
int craft_find_product(const char *sku);
/** Whether the product is at or below its reorder level (never for made-to-order products). */
bool craft_needs_reorder(const CraftProduct &product);
/** "R 1 200" or "R 581.50". */
void craft_format_money(int32_t cents, char *text, size_t size);
/** "581.50" or "1200", for a form field. */
void craft_format_amount(int32_t cents, char *text, size_t size);
/** Parse "581.50", "581,5" or "581" to cents; false if it is not an amount of 0 or more. */
bool craft_parse_money(const char *text, int32_t *cents);
