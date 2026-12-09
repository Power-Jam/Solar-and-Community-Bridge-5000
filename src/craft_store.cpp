#include "craft_store.h"

#include "time_service.h"

#include <Arduino.h>

#include <atomic>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

const char *const CraftCategories[CraftCategoryCount] = {
    "Traditional Dress", "Beadwork", "Painted Art & Decor", "Textiles", "Souvenirs", "Services",
};
const char *const CraftCategoryPrefixes[CraftCategoryCount] = {"TD", "BW", "PA", "TX", "SV", "SR"};
const char *const CraftOrderStatusNames[static_cast<size_t>(CraftOrderStatus::Count)] = {
    "Completed", "Returned", "Cancelled",
};

namespace
{
constexpr const char *ProductsFile = "/sdcard/craft/products.csv";
constexpr const char *ArtisansFile = "/sdcard/craft/artisans.csv";
constexpr const char *StockFile = "/sdcard/craft/stock.csv";
constexpr const char *OrdersFile = "/sdcard/craft/orders.csv";
constexpr const char *ProductsHeader =
    "sku,name,category,made_to_order,price,unit_cost,reorder_level,active,opening_stock\n";
constexpr const char *StockHeader = "date,sku,change,type,note\n";
constexpr const char *OrdersHeader = "order_id,date,status,sku,qty,unit_price\n";
const char *const StockTypeNames[] = {"production", "damaged", "count"};

constexpr size_t MaxFields = 9;
constexpr size_t LineSize = 256;

std::atomic<CraftStore *> published{nullptr};
uint32_t version = 0;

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

// Splits a line at its commas, in place. Returns how many fields it has (at most MaxFields).
size_t split(char *line, char *fields[MaxFields])
{
    size_t count = 0;
    for (char *field = line; field && count < MaxFields; ++count) {
        char *comma = strchr(field, ',');
        if (comma) {
            *comma = '\0';
        }
        fields[count] = trim(field);
        field = comma ? comma + 1 : nullptr;
    }
    return count;
}

bool parse_int(const char *text, long low, long high, int32_t *value)
{
    char *end = nullptr;
    const long number = strtol(text, &end, 10);
    if (!*text || !end || *end != '\0' || number < low || number > high) {
        return false;
    }
    *value = static_cast<int32_t>(number);
    return true;
}

bool parse_flag(const char *text, bool *value)
{
    if (!strcmp(text, "1") || !strcasecmp(text, "yes") || !strcasecmp(text, "true")) {
        *value = true;
    } else if (!strcmp(text, "0") || !strcasecmp(text, "no") || !strcasecmp(text, "false")) {
        *value = false;
    } else {
        return false;
    }
    return true;
}

bool fits(const char *text, size_t size)
{
    return *text && strlen(text) < size;
}

// Reads a CSV file line by line, skipping its header, blank lines and lines starting with #.
// handle() gets the fields and says what is wrong with the line, or nullptr.
template <typename Handler>
void read_csv(const char *path, const char *first_column, Handler handle)
{
    FILE *file = fopen(path, "r");
    if (!file) {
        Serial.printf("[Craft] No %s\n", path);
        return;
    }
    char line[LineSize];
    unsigned line_number = 0;
    while (fgets(line, sizeof(line), file)) {
        ++line_number;
        char *text = trim(line);
        if (!*text || *text == '#' || (line_number == 1 && !strncasecmp(text, first_column, strlen(first_column)))) {
            continue;
        }
        char *fields[MaxFields] = {};
        const size_t count = split(text, fields);
        const char *problem = handle(fields, count);
        if (problem) {
            Serial.printf("[Craft] %s line %u skipped: %s\n", path, line_number, problem);
        }
    }
    fclose(file);
}

void add_file(CraftStore &store, const char *sku, const char *suffix)
{
    if (store.file_count < CraftMaxFiles) {
        snprintf(store.files[store.file_count++], CraftPathSize, "S:/assets/craft/%s%s.jpg", sku, suffix);
    }
}

const char *read_product(CraftStore &store, char **f, size_t count)
{
    CraftProduct product{};
    if (count != 9) {
        return "expected 9 fields";
    }
    if (!fits(f[0], CraftSkuSize) || craft_find_product(f[0]) >= 0) {
        return "SKU missing, too long or used twice";
    }
    if (!fits(f[1], CraftNameSize) || !fits(f[2], CraftCategorySize)) {
        return "name or category missing or too long";
    }
    if (!parse_flag(f[3], &product.made_to_order) || !parse_flag(f[7], &product.active)) {
        return "made_to_order and active must be 1 or 0";
    }
    if (!craft_parse_money(f[4], &product.price) || !craft_parse_money(f[5], &product.unit_cost)) {
        return "price and unit_cost must be amounts";
    }
    if (!parse_int(f[6], 0, 100000, &product.reorder_level) || !parse_int(f[8], 0, 1000000, &product.opening_stock)) {
        return "reorder_level and opening_stock must be whole numbers";
    }
    if (store.product_count == CraftMaxProducts) {
        return "too many products";
    }
    strlcpy(product.sku, f[0], sizeof(product.sku));
    strlcpy(product.name, f[1], sizeof(product.name));
    strlcpy(product.category, f[2], sizeof(product.category));
    product.on_hand = product.made_to_order ? 0 : product.opening_stock;
    store.products[store.product_count++] = product;
    add_file(store, product.sku, "-card");
    add_file(store, product.sku, "");
    return nullptr;
}

const char *read_artisan(CraftStore &store, char **f, size_t count)
{
    if (count != 4) {
        return "expected 4 fields";
    }
    if (store.artisan_count == CraftMaxArtisans) {
        return "too many artisans";
    }
    CraftArtisan &artisan = store.artisans[store.artisan_count];
    if (!fits(f[0], sizeof(artisan.id)) || !*f[1]) {
        return "id or name missing";
    }
    strlcpy(artisan.id, f[0], sizeof(artisan.id));
    strlcpy(artisan.name, f[1], sizeof(artisan.name));
    strlcpy(artisan.village, f[2], sizeof(artisan.village));
    strlcpy(artisan.skill, f[3], sizeof(artisan.skill));
    ++store.artisan_count;
    return nullptr;
}

const char *read_stock(CraftStore &store, char **f, size_t count)
{
    int32_t change = 0;
    if (count < 3) {
        return "expected date,sku,change,type,note";
    }
    const int index = craft_find_product(f[1]);
    if (index < 0) {
        return "unknown SKU";
    }
    if (!parse_int(f[2], -1000000, 1000000, &change)) {
        return "change must be a whole number";
    }
    if (!store.products[index].made_to_order) {
        store.products[index].on_hand += change;
    }
    return nullptr;
}

bool parse_status(const char *text, CraftOrderStatus *status)
{
    for (size_t i = 0; i < static_cast<size_t>(CraftOrderStatus::Count); ++i) {
        if (!strcasecmp(text, CraftOrderStatusNames[i])) {
            *status = static_cast<CraftOrderStatus>(i);
            return true;
        }
    }
    return false;
}

// Completed lines are the ones that took stock off the shelf.
void apply_line(CraftStore &store, const CraftOrderLine &line, int direction)
{
    const int index = craft_find_product(line.sku);
    if (index >= 0 && line.status == CraftOrderStatus::Completed && !store.products[index].made_to_order) {
        store.products[index].on_hand -= direction * line.qty;
    }
}

const char *read_order_line(CraftStore &store, char **f, size_t count)
{
    CraftOrderLine line{};
    if (count != 6) {
        return "expected 6 fields";
    }
    if (store.order_line_count == CraftMaxOrderLines) {
        return "too many order lines";
    }
    if (!fits(f[0], sizeof(line.order_id)) || strlen(f[1]) >= sizeof(line.date)) {
        return "order_id or date missing or too long";
    }
    if (!parse_status(f[2], &line.status)) {
        return "status must be Completed, Returned or Cancelled";
    }
    if (!fits(f[3], sizeof(line.sku)) || craft_find_product(f[3]) < 0) {
        return "unknown SKU";
    }
    if (!parse_int(f[4], 1, 100000, &line.qty) || !craft_parse_money(f[5], &line.unit_price)) {
        return "qty must be 1 or more and unit_price an amount";
    }
    strlcpy(line.order_id, f[0], sizeof(line.order_id));
    strlcpy(line.date, f[1], sizeof(line.date));
    strlcpy(line.sku, f[3], sizeof(line.sku));
    store.order_lines[store.order_line_count++] = line;
    apply_line(store, line, 1);
    return nullptr;
}

// Written next to the old file first, so a failed write leaves the old one in place.
template <typename Writer>
bool replace_file(const char *path, Writer write_lines)
{
    char temporary[48];
    snprintf(temporary, sizeof(temporary), "%s.new", path);
    FILE *file = fopen(temporary, "w");
    bool ok = file && write_lines(file);
    if (file) {
        ok = fclose(file) == 0 && ok;
    }
    ok = ok && (remove(path) == 0 || errno == ENOENT) && rename(temporary, path) == 0;
    if (!ok) {
        remove(temporary);
        Serial.printf("[Craft] Writing %s failed\n", path);
    }
    return ok;
}

bool write_products(FILE *file, const CraftStore &store)
{
    bool ok = fputs(ProductsHeader, file) >= 0;
    for (size_t i = 0; ok && i < store.product_count; ++i) {
        const CraftProduct &p = store.products[i];
        char price[16];
        char cost[16];
        craft_format_amount(p.price, price, sizeof(price));
        craft_format_amount(p.unit_cost, cost, sizeof(cost));
        ok = fprintf(file, "%s,%s,%s,%d,%s,%s,%ld,%d,%ld\n", p.sku, p.name, p.category, p.made_to_order ? 1 : 0,
                     price, cost, static_cast<long>(p.reorder_level), p.active ? 1 : 0,
                     static_cast<long>(p.opening_stock)) > 0;
    }
    return ok;
}

bool write_orders(FILE *file, const CraftStore &store)
{
    bool ok = fputs(OrdersHeader, file) >= 0;
    for (size_t i = 0; ok && i < store.order_line_count; ++i) {
        const CraftOrderLine &line = store.order_lines[i];
        char price[16];
        craft_format_amount(line.unit_price, price, sizeof(price));
        ok = fprintf(file, "%s,%s,%s,%s,%ld,%s\n", line.order_id, line.date,
                     CraftOrderStatusNames[static_cast<size_t>(line.status)], line.sku, static_cast<long>(line.qty),
                     price) > 0;
    }
    return ok;
}

void today(char *date, size_t size)
{
    struct tm now {};
    if (time_service_now(&now)) {
        strftime(date, size, "%Y-%m-%d", &now);
    } else {
        date[0] = '\0';  // the clock is not set yet
    }
}

// The store being read by craft_store_read(), for craft_find_product() while reading.
CraftStore *reading = nullptr;
}

CraftStore *craft_store_read()
{
    auto *store = static_cast<CraftStore *>(ps_calloc(1, sizeof(CraftStore)));
    if (!store) {
        return nullptr;
    }
    reading = store;
    read_csv(ProductsFile, "sku", [store](char **f, size_t n) { return read_product(*store, f, n); });
    read_csv(ArtisansFile, "id", [store](char **f, size_t n) { return read_artisan(*store, f, n); });
    read_csv(StockFile, "date", [store](char **f, size_t n) { return read_stock(*store, f, n); });
    read_csv(OrdersFile, "order_id", [store](char **f, size_t n) { return read_order_line(*store, f, n); });
    reading = nullptr;
    Serial.printf("[Craft] %u product(s), %u artisan(s), %u order line(s)\n",
                  static_cast<unsigned>(store->product_count), static_cast<unsigned>(store->artisan_count),
                  static_cast<unsigned>(store->order_line_count));
    return store;
}

void craft_store_publish(CraftStore *store)
{
    published.store(store, std::memory_order_release);
}

CraftStore *craft_store()
{
    return published.load(std::memory_order_acquire);
}

uint32_t craft_store_version()
{
    return version;
}

bool craft_save_products()
{
    CraftStore *store = craft_store();
    if (!store || !replace_file(ProductsFile, [store](FILE *file) { return write_products(file, *store); })) {
        return false;
    }
    ++version;
    return true;
}

int craft_add_product(const CraftProduct &product)
{
    CraftStore *store = craft_store();
    if (!store || store->product_count == CraftMaxProducts) {
        return -1;
    }
    // The category's prefix and the lowest number after its highest SKU.
    const char *prefix = "XX";
    for (size_t c = 0; c < CraftCategoryCount; ++c) {
        if (!strcmp(product.category, CraftCategories[c])) {
            prefix = CraftCategoryPrefixes[c];
        }
    }
    int number = 0;
    const size_t prefix_length = strlen(prefix);
    for (size_t i = 0; i < store->product_count; ++i) {
        if (!strncmp(store->products[i].sku, prefix, prefix_length)) {
            const int used = atoi(store->products[i].sku + prefix_length);
            number = used > number ? used : number;
        }
    }
    CraftProduct added = product;
    snprintf(added.sku, sizeof(added.sku), "%s%02d", prefix, number + 1);
    added.opening_stock = 0;
    added.on_hand = 0;
    const size_t index = store->product_count++;
    store->products[index] = added;
    if (!craft_save_products()) {
        --store->product_count;
        return -1;
    }
    return static_cast<int>(index);
}

bool craft_record_stock(size_t index, int32_t change, CraftStockType type, const char *note)
{
    CraftStore *store = craft_store();
    if (!store || index >= store->product_count) {
        return false;
    }
    FILE *file = fopen(StockFile, "a");
    if (!file) {
        Serial.println("[Craft] Opening stock.csv failed");
        return false;
    }
    fseek(file, 0, SEEK_END);
    bool ok = ftell(file) > 0 || fputs(StockHeader, file) >= 0;
    char date[CraftDateSize];
    today(date, sizeof(date));
    ok = ok && fprintf(file, "%s,%s,%ld,%s,%s\n", date, store->products[index].sku, static_cast<long>(change),
                       StockTypeNames[static_cast<size_t>(type)], note ? note : "") > 0;
    ok = fclose(file) == 0 && ok;
    if (!ok) {
        Serial.println("[Craft] Writing stock.csv failed");
        return false;
    }
    store->products[index].on_hand += change;
    ++version;
    return true;
}

bool craft_set_order_status(const char *order_id, CraftOrderStatus status)
{
    CraftStore *store = craft_store();
    if (!store) {
        return false;
    }
    CraftOrderStatus old[CraftMaxOrderLines];
    for (size_t i = 0; i < store->order_line_count; ++i) {
        CraftOrderLine &line = store->order_lines[i];
        old[i] = line.status;
        if (!strcmp(line.order_id, order_id)) {
            line.status = status;
        }
    }
    if (!replace_file(OrdersFile, [store](FILE *file) { return write_orders(file, *store); })) {
        for (size_t i = 0; i < store->order_line_count; ++i) {
            store->order_lines[i].status = old[i];
        }
        return false;
    }
    // Stock follows: the old status is undone and the new one applied.
    for (size_t i = 0; i < store->order_line_count; ++i) {
        CraftOrderLine &line = store->order_lines[i];
        if (!strcmp(line.order_id, order_id) && old[i] != status) {
            CraftOrderLine before = line;
            before.status = old[i];
            apply_line(*store, before, -1);
            apply_line(*store, line, 1);
        }
    }
    ++version;
    return true;
}

int craft_find_product(const char *sku)
{
    const CraftStore *store = reading ? reading : craft_store();
    for (size_t i = 0; store && i < store->product_count; ++i) {
        if (!strcasecmp(store->products[i].sku, sku)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool craft_needs_reorder(const CraftProduct &product)
{
    return !product.made_to_order && product.on_hand <= product.reorder_level;
}

void craft_format_money(int32_t cents, char *text, size_t size)
{
    const bool negative = cents < 0;
    const uint32_t value = negative ? static_cast<uint32_t>(-cents) : static_cast<uint32_t>(cents);
    const uint32_t rand = value / 100;
    // Thousands apart with a space, as in "R 6 500".
    char whole[16];
    if (rand >= 1000000) {
        snprintf(whole, sizeof(whole), "%lu %03lu %03lu", static_cast<unsigned long>(rand / 1000000),
                 static_cast<unsigned long>(rand / 1000 % 1000), static_cast<unsigned long>(rand % 1000));
    } else if (rand >= 1000) {
        snprintf(whole, sizeof(whole), "%lu %03lu", static_cast<unsigned long>(rand / 1000),
                 static_cast<unsigned long>(rand % 1000));
    } else {
        snprintf(whole, sizeof(whole), "%lu", static_cast<unsigned long>(rand));
    }
    if (value % 100) {
        snprintf(text, size, "%sR %s.%02lu", negative ? "-" : "", whole, static_cast<unsigned long>(value % 100));
    } else {
        snprintf(text, size, "%sR %s", negative ? "-" : "", whole);
    }
}

void craft_format_amount(int32_t cents, char *text, size_t size)
{
    const long rand = static_cast<long>(cents / 100);
    const long rest = static_cast<long>(cents % 100);
    if (rest) {
        snprintf(text, size, "%ld.%02ld", rand, rest < 0 ? -rest : rest);
    } else {
        snprintf(text, size, "%ld", rand);
    }
}

bool craft_parse_money(const char *text, int32_t *cents)
{
    if (!isdigit(static_cast<unsigned char>(*text))) {
        return false;
    }
    long rand = 0;
    while (isdigit(static_cast<unsigned char>(*text))) {
        rand = rand * 10 + (*text++ - '0');
        if (rand > 10000000) {
            return false;
        }
    }
    long fraction = 0;
    if (*text == '.' || *text == ',') {
        ++text;
        for (int digit = 0; digit < 2; ++digit) {
            fraction *= 10;
            if (isdigit(static_cast<unsigned char>(*text))) {
                fraction += *text++ - '0';
            }
        }
    }
    if (*text) {
        return false;
    }
    *cents = static_cast<int32_t>(rand * 100 + fraction);
    return true;
}
