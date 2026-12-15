#pragma once

#include <stddef.h>
#include <stdint.h>

// The connection to the shop's web API (a FastAPI server, e.g. http://192.168.1.10:8000, whose
// documentation is at /api/redoc). Its address and login (HTTP Basic: email and password) are saved
// in flash and set on the shop dashboard (Server tab). The shop dashboard reads and changes the
// shop's products, stock and orders through it.
//
// Every request runs in the API task, so the screen never waits for the network: the dashboard
// asks for something (api_reload, api_add_stock, ...), and later picks up the new data
// (api_take_data) and the outcome (api_result). After every change the task loads the data again.

constexpr size_t ApiUrlSize = 96;
constexpr size_t ApiEmailSize = 64;
constexpr size_t ApiPasswordSize = 64;

struct ApiSettings {
    char url[ApiUrlSize];  // without a trailing slash, e.g. "http://192.168.1.10:8000"
    char email[ApiEmailSize];  // the login is an email address
    char password[ApiPasswordSize];
};

constexpr size_t ApiMaxProducts = 200;
constexpr size_t ApiMaxOrders = 300;
constexpr size_t ApiMaxOrderItems = 1500;
constexpr size_t ApiMaxCategories = 24;
constexpr size_t ApiNameSize = 64;
constexpr size_t ApiCategorySize = 32;

struct ApiProduct {
    int32_t id;  // 0: a new product, not on the server yet
    char name[ApiNameSize];
    char category[ApiCategorySize];
    char maker[64];
    char description[512];
    char image[96];  // the photo's path on the server, such as /api/products/1/image
    int32_t price;      // cents
    int32_t unit_cost;  // cents
    int32_t stock;
    int32_t reorder_level;
    bool ceremonial;
    bool made_to_order;
    bool active;
};

enum class ApiOrderStatus : uint8_t { Pending, Completed, Returned, Cancelled, Count };
extern const char *const ApiOrderStatusNames[static_cast<size_t>(ApiOrderStatus::Count)];

struct ApiOrderItem {
    int32_t product_id;
    char name[ApiNameSize];
    int32_t price;  // cents, each
    int32_t quantity;
};

struct ApiOrder {
    int32_t id;
    char customer[48];
    char date[11];  // YYYY-MM-DD
    ApiOrderStatus status;
    uint16_t first_item;  // in ApiData::items
    uint16_t item_count;
};

struct ApiData {
    size_t product_count;
    ApiProduct products[ApiMaxProducts];
    size_t order_count;
    ApiOrder orders[ApiMaxOrders];  // as the server lists them
    size_t item_count;
    ApiOrderItem items[ApiMaxOrderItems];
    size_t category_count;
    char categories[ApiMaxCategories][ApiCategorySize];
};

/** Load the saved settings and start the task. Once WiFi is up it tests the saved connection. */
void api_init();
/** The saved address and email. The password is left empty: it never goes back to the screen. */
void api_settings(ApiSettings *settings);
/** Whether a password is saved. */
bool api_has_password();
/** Save new settings, test them and load the data. An empty password keeps the saved one. False if
 * they could not be queued. */
bool api_save_and_test(const ApiSettings &settings);
/** Test the saved settings again. */
bool api_test();
/** The latest connection status, such as "Connected as Thandi (thandi@...)". */
void api_status(char *output, size_t output_size);
/** Whether the latest test logged in. */
bool api_connected();

// --- Start-up: the craft shop's first load, for the loading screen ---

enum class ApiStartup : uint8_t {
    WaitingForWifi,  // a server is set, WiFi is not up yet
    Loading,         // logging in and loading the products
    Photos,          // products loaded, their photos downloading
    Done,            // all loaded, or there is no connection: nothing to wait for
};
/** Where the first load is. It ends Done without waiting when no server is set, no WiFi network
 * is saved, WiFi is not up within ApiStartupWifiWaitMs of start-up or the server fails. */
ApiStartup api_startup();
/** The first load's progress: the products count as one step, then each photo as one. */
void api_startup_progress(size_t *done, size_t *total);
constexpr uint32_t ApiStartupWifiWaitMs = 20000;
/** Changes every time the status does, so screens know when to show it again. */
uint32_t api_status_version();

// --- The shop's data: LVGL task only ---

/** Load products, orders and categories from the server. */
bool api_reload();
/** Add stock (positive) or take it away (negative); the server's latest stock is used. */
bool api_add_stock(int32_t product_id, int32_t change);
/** Set the stock to a counted number. */
bool api_set_stock(int32_t product_id, int32_t stock);
/** Add (id 0) or change a product. On a change, the server's own stock is kept. */
bool api_save_product(const ApiProduct &product);
/** Give an order a new status. */
bool api_set_order_status(int32_t order_id, ApiOrderStatus status);
/** Whether requests are waiting or running. */
bool api_busy();

/** Take newly loaded data, if there is any: true when api_data() changed. The data before it is
 * freed, so nothing may keep pointers into it. */
bool api_take_data();
/** Changes every time api_take_data() takes new data, so every screen that shows it (the shop
 * page and its dashboard) knows to show it again, whichever of them took it. */
uint32_t api_data_version();
/** The latest loaded data, or nullptr before the first load. */
const ApiData *api_data();
/** The product with this id in the latest data, or nullptr. */
const ApiProduct *api_find_product(int32_t id);

/** Add a line to the API log (and the serial port), printf-style. Any task. api_warn and
 * api_error mark the line as a warning (something to look at) or an error (something failed). */
void api_log(const char *format, ...) __attribute__((format(printf, 1, 2)));
void api_warn(const char *format, ...) __attribute__((format(printf, 1, 2)));
void api_error(const char *format, ...) __attribute__((format(printf, 1, 2)));
/** The latest log lines, oldest first, one per line. With colours ("RRGGBB"), warnings and errors
 * are wrapped in LVGL's recolour commands ("#RRGGBB text#") for a label with recolouring on. */
void api_log_text(char *output, size_t output_size, const char *warning_color = nullptr,
                  const char *error_color = nullptr);
/** Changes with every new log line. */
uint32_t api_log_version();

/** The outcome of the latest request, such as "Stock saved" or "Server: ... (HTTP 422)". */
void api_result(char *output, size_t output_size, bool *ok);
/** Changes with every outcome. */
uint32_t api_result_version();
