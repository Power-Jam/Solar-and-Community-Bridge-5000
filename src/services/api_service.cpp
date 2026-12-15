#include "api_service.h"

#include "product_images.h"
#include "time_service.h"
#include "wifi_service.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <WiFi.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <cstdlib>
#include <cstring>

const char *const ApiOrderStatusNames[static_cast<size_t>(ApiOrderStatus::Count)] = {
    "Pending", "Completed", "Returned", "Cancelled",
};

namespace
{
constexpr uint16_t TimeoutMs = 8000;
constexpr size_t QueueLength = 6;

enum class Op : uint8_t { Test, Reload, AddStock, SetStock, SaveProduct, SetOrderStatus };

struct Command {
    Op op;
    int32_t id;
    int32_t value;
    ApiProduct product;
};

QueueHandle_t commands;
SemaphoreHandle_t lock;  // for saved, the status, the result and the data hand-over
ApiSettings saved{};
Preferences preferences;
bool storage_ready = false;

char status_text[160] = "Starting...";
bool status_connected = false;
volatile uint32_t status_version = 0;

char result_text[160] = "";
bool result_ok = true;
volatile uint32_t result_version = 0;

volatile bool working = false;
volatile ApiStartup startup = ApiStartup::WaitingForWifi;

void startup_done(const char *why)
{
    if (startup != ApiStartup::Done) {
        startup = ApiStartup::Done;
        api_log("Start-up load: %s", why);
    }
}
ApiData *pending = nullptr;  // loaded by the task, not taken yet
ApiData *current = nullptr;  // the LVGL task's
uint32_t data_version = 0;   // LVGL task only

class Locked
{
public:
    Locked() { xSemaphoreTake(lock, portMAX_DELAY); }
    ~Locked() { xSemaphoreGive(lock); }
};

// --- The log, for the dashboard's terminal: the last LogLines lines ---

constexpr size_t LogLines = 80;
constexpr size_t LogLineSize = 120;
enum class LogLevel : uint8_t { Info, Warning, Error };
char log_lines[LogLines][LogLineSize];
LogLevel log_levels[LogLines];
size_t log_next = 0;   // where the next line goes
size_t log_count = 0;
volatile uint32_t log_version = 0;

// Made on first use: the image code logs from the API task, the dashboard reads from the LVGL task.
SemaphoreHandle_t log_mutex()
{
    static SemaphoreHandle_t mutex = xSemaphoreCreateMutex();
    return mutex;
}

const char *op_name(Op op)
{
    switch (op) {
    case Op::Test:
        return "test the login";
    case Op::Reload:
        return "reload everything";
    case Op::AddStock:
        return "add or remove stock";
    case Op::SetStock:
        return "set the stock";
    case Op::SaveProduct:
        return "save a product";
    default:
        return "change an order's status";
    }
}

void add_log_line(LogLevel level, const char *format, va_list arguments);

void log_at(LogLevel level, const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    add_log_line(level, format, arguments);
    va_end(arguments);
}

void publish(const char *text, bool connected = false, LogLevel level = LogLevel::Info)
{
    {
        Locked locked;
        strlcpy(status_text, text, sizeof(status_text));
        status_connected = connected;
        ++status_version;
    }
    log_at(level, "Status: %s", text);
}

void report(const char *text, bool ok)
{
    {
        Locked locked;
        strlcpy(result_text, text, sizeof(result_text));
        result_ok = ok;
        ++result_version;
    }
    log_at(ok ? LogLevel::Info : LogLevel::Error, "%s %s", ok ? "OK:" : "FAILED:", text);
}

ApiSettings settings_now()
{
    Locked locked;
    return saved;
}

// --- JSON in PSRAM: the server's lists are larger than the internal RAM likes ---

struct SpiRamAllocator : ArduinoJson::Allocator {
    void *allocate(size_t size) override { return heap_caps_malloc(size, MALLOC_CAP_SPIRAM); }
    void deallocate(void *pointer) override { heap_caps_free(pointer); }
    void *reallocate(void *pointer, size_t size) override
    {
        return heap_caps_realloc(pointer, size, MALLOC_CAP_SPIRAM);
    }
};
SpiRamAllocator spiram_allocator;

// Collects a response body in PSRAM (HTTPClient also undoes chunked encoding on the way).
class Body : public Stream
{
public:
    ~Body() { heap_caps_free(data_); }
    size_t write(uint8_t byte) override { return write(&byte, 1); }
    size_t write(const uint8_t *bytes, size_t size) override
    {
        if (length_ + size + 1 > capacity_) {
            const size_t capacity = (length_ + size + 1) * 2;
            auto *grown = static_cast<char *>(heap_caps_realloc(data_, capacity, MALLOC_CAP_SPIRAM));
            if (!grown) {
                return 0;
            }
            data_ = grown;
            capacity_ = capacity;
        }
        memcpy(data_ + length_, bytes, size);
        length_ += size;
        data_[length_] = '\0';
        return size;
    }
    int available() override { return 0; }
    int read() override { return -1; }
    int peek() override { return -1; }
    const char *text() const { return data_ ? data_ : ""; }
    size_t length() const { return length_; }

private:
    char *data_ = nullptr;
    size_t length_ = 0;
    size_t capacity_ = 0;
};

bool wifi_up()
{
    return WiFi.STA.connected() && WiFi.STA.hasIP();
}

// One request with the saved login. Returns the HTTP code (negative: no answer); the body goes
// into body.
int request(const char *method, const char *path, const char *payload, Body &body)
{
    const ApiSettings settings = settings_now();
    char url[ApiUrlSize + 128];
    if (!strncmp(path, "http://", 7) || !strncmp(path, "https://", 8)) {
        strlcpy(url, path, sizeof(url));  // a full address, such as a photo elsewhere
    } else {
        snprintf(url, sizeof(url), "%s%s", settings.url, path);
    }
    HTTPClient http;
    http.setTimeout(TimeoutMs);
    http.setConnectTimeout(TimeoutMs);
    if (!http.begin(url)) {
        return HTTPC_ERROR_CONNECTION_REFUSED;
    }
    http.setAuthorization(settings.email, settings.password);
    if (payload) {
        http.addHeader("Content-Type", "application/json");
    }
    const uint32_t started = millis();
    const int code = payload ? http.sendRequest(method, reinterpret_cast<uint8_t *>(const_cast<char *>(payload)),
                                                strlen(payload))
                             : http.sendRequest(method);
    if (code > 0) {
        http.writeToStream(&body);
    }
    http.end();
    const uint32_t took = millis() - started;
    if (code > 0) {
        // 4xx and 5xx failed; anything else that is not 2xx is worth a look.
        const LogLevel level = code >= 400 ? LogLevel::Error : code >= 300 ? LogLevel::Warning : LogLevel::Info;
        const size_t bytes = body.length();
        if (bytes >= 1024) {
            log_at(level, "%s %s -> %d, %u KB in %u ms", method, path, code,
                   static_cast<unsigned>((bytes + 512) / 1024), static_cast<unsigned>(took));
        } else {
            log_at(level, "%s %s -> %d, %u bytes in %u ms", method, path, code, static_cast<unsigned>(bytes),
                   static_cast<unsigned>(took));
        }
    } else {
        log_at(LogLevel::Error, "%s %s -> no answer (%s) after %u ms", method, path,
               HTTPClient::errorToString(code).c_str(), static_cast<unsigned>(took));
    }
    return code;
}

// What went wrong, for the dashboard: FastAPI explains in "detail" (a text, or a list of problems).
void describe_failure(int code, const Body &body, const char *what, char *text, size_t size)
{
    if (code <= 0) {
        snprintf(text, size, "%s: server not reachable (%s)", what, HTTPClient::errorToString(code).c_str());
        return;
    }
    if (code == 401 || code == 403) {
        snprintf(text, size, "%s: wrong email or password (HTTP %d)", what, code);
        return;
    }
    JsonDocument doc(&spiram_allocator);
    const char *detail = nullptr;
    if (!deserializeJson(doc, body.text(), body.length())) {
        JsonVariant value = doc["detail"];
        detail = value.is<const char *>() ? value.as<const char *>() : value[0]["msg"].as<const char *>();
    }
    if (detail) {
        snprintf(text, size, "%s: %s (HTTP %d)", what, detail, code);
    } else {
        snprintf(text, size, "%s: the server answered HTTP %d", what, code);
    }
}

// "85.00", "581.5" or 85 to cents.
int32_t cents(JsonVariantConst value)
{
    if (value.is<const char *>()) {
        const char *text = value.as<const char *>();
        const long rand = strtol(text, nullptr, 10);
        const char *point = strchr(text, '.');
        long fraction = 0;
        if (point) {
            fraction = isdigit(static_cast<unsigned char>(point[1])) ? (point[1] - '0') * 10 : 0;
            fraction += point[1] && isdigit(static_cast<unsigned char>(point[2])) ? point[2] - '0' : 0;
        }
        return static_cast<int32_t>(rand * 100 + fraction);
    }
    return static_cast<int32_t>(lround(value.as<double>() * 100.0));
}

void copy(char *destination, size_t size, JsonVariantConst value)
{
    const char *text = value.as<const char *>();
    strlcpy(destination, text ? text : "", size);
}

void read_product(JsonObjectConst json, ApiProduct &product)
{
    product = ApiProduct{};
    product.id = json["id"] | 0;
    copy(product.name, sizeof(product.name), json["name"]);
    copy(product.category, sizeof(product.category), json["category"]);
    copy(product.maker, sizeof(product.maker), json["maker"]);
    copy(product.description, sizeof(product.description), json["description"]);
    copy(product.image, sizeof(product.image), json["image"]);
    if (!product.image[0] && product.id) {
        // Where the server keeps every product's photo.
        snprintf(product.image, sizeof(product.image), "/api/products/%ld/image", static_cast<long>(product.id));
    }
    product.price = cents(json["price"]);
    product.unit_cost = cents(json["unitCost"]);
    product.stock = json["stock"] | 0;
    product.reorder_level = json["reorderThreshold"] | 0;
    product.ceremonial = json["isCeremonialItem"] | false;
    product.made_to_order = json["isMadeToOrder"] | false;
    product.active = json["isActive"] | true;
}

void money_text(int32_t value, char *text, size_t size)
{
    snprintf(text, size, "%ld.%02ld", static_cast<long>(value / 100), static_cast<long>(value % 100));
}

// The body of POST and PUT /api/products/.
void product_json(const ApiProduct &product, char *text, size_t size)
{
    JsonDocument doc(&spiram_allocator);
    char price[16];
    char cost[16];
    money_text(product.price, price, sizeof(price));
    money_text(product.unit_cost, cost, sizeof(cost));
    doc["name"] = product.name;
    doc["price"] = price;
    doc["unitCost"] = cost;
    doc["stock"] = product.stock;
    doc["reorderThreshold"] = product.reorder_level;
    doc["category"] = product.category;
    doc["maker"] = product.maker;
    doc["description"] = product.description;
    doc["isCeremonialItem"] = product.ceremonial;
    doc["isMadeToOrder"] = product.made_to_order;
    doc["isActive"] = product.active;
    serializeJson(doc, text, size);
}

ApiOrderStatus parse_status(const char *text)
{
    for (size_t i = 0; text && i < static_cast<size_t>(ApiOrderStatus::Count); ++i) {
        if (!strcasecmp(text, ApiOrderStatusNames[i])) {
            return static_cast<ApiOrderStatus>(i);
        }
    }
    return ApiOrderStatus::Pending;
}

// GET a list into doc; on failure, text says why.
bool get_list(const char *path, const char *what, JsonDocument &doc, char *text, size_t size)
{
    Body body;
    const int code = request("GET", path, nullptr, body);
    if (code != 200) {
        describe_failure(code, body, what, text, size);
        return false;
    }
    const DeserializationError error = deserializeJson(doc, body.text(), body.length());
    if (error || !doc.is<JsonArrayConst>()) {
        snprintf(text, size, "%s: unexpected answer (%s)", what, error ? error.c_str() : "not a list");
        return false;
    }
    return true;
}

// Products (also inactive ones), orders and categories, in a new ApiData for the LVGL task.
bool load_all(char *text, size_t size)
{
    auto *data = static_cast<ApiData *>(heap_caps_calloc(1, sizeof(ApiData), MALLOC_CAP_SPIRAM));
    if (!data) {
        snprintf(text, size, "Loading: out of memory");
        return false;
    }
    {
        JsonDocument doc(&spiram_allocator);
        if (!get_list("/api/admin/products/", "Products", doc, text, size)) {
            heap_caps_free(data);
            return false;
        }
        for (JsonObjectConst json : doc.as<JsonArrayConst>()) {
            if (data->product_count < ApiMaxProducts) {
                ApiProduct &product = data->products[data->product_count++];
                read_product(json, product);
                if (product.active) {
                    // Downloaded in the background, after this load (see api_task).
                    product_images_want(product.id, product.image);
                }
            }
        }
    }
    {
        JsonDocument doc(&spiram_allocator);
        if (!get_list("/api/orders/", "Orders", doc, text, size)) {
            heap_caps_free(data);
            return false;
        }
        for (JsonObjectConst json : doc.as<JsonArrayConst>()) {
            if (data->order_count == ApiMaxOrders) {
                break;
            }
            ApiOrder &order = data->orders[data->order_count++];
            order.id = json["id"] | 0;
            copy(order.customer, sizeof(order.customer), json["name"]);
            copy(order.date, sizeof(order.date), json["created_at"]);  // the date part of an ISO time
            order.status = parse_status(json["status"]);
            order.first_item = static_cast<uint16_t>(data->item_count);
            for (JsonObjectConst line : json["products"].as<JsonArrayConst>()) {
                if (data->item_count == ApiMaxOrderItems) {
                    break;
                }
                ApiOrderItem &item = data->items[data->item_count++];
                item.product_id = line["product_id"] | 0;
                copy(item.name, sizeof(item.name), line["name"]);
                item.price = cents(line["price"]);
                item.quantity = line["quantity"] | 0;
                ++order.item_count;
            }
        }
    }
    {
        JsonDocument doc(&spiram_allocator);
        // Without categories the form still offers those of the products.
        if (get_list("/api/products/categories", "Categories", doc, text, size)) {
            for (JsonVariantConst category : doc.as<JsonArrayConst>()) {
                if (data->category_count < ApiMaxCategories) {
                    copy(data->categories[data->category_count++], ApiCategorySize, category);
                }
            }
        }
    }
    {
        Locked locked;
        heap_caps_free(pending);
        pending = data;
    }
    snprintf(text, size, "Loaded %u product(s) and %u order(s) from the server",
             static_cast<unsigned>(data->product_count), static_cast<unsigned>(data->order_count));
    return true;
}

// GET /api/login with the login: 200 gives the user, 401 a wrong login.
bool test()
{
    const ApiSettings settings = settings_now();
    if (!settings.url[0]) {
        publish("Not configured / set the server address", false, LogLevel::Warning);
        return false;
    }
    if (!wifi_up()) {
        publish("No WiFi / connect to WiFi first", false, LogLevel::Warning);
        return false;
    }
    publish("Connecting...");
    Body body;
    const int code = request("GET", "/api/login", nullptr, body);
    char text[160];
    if (code == 200) {
        JsonDocument doc(&spiram_allocator);
        deserializeJson(doc, body.text(), body.length());
        const char *name = doc["name"] | settings.email;
        const char *email = doc["email"] | "";
        snprintf(text, sizeof(text), "Connected as %s%s%s%s", name, *email ? " (" : "", email, *email ? ")" : "");
    } else if (code == 401 || code == 403) {
        snprintf(text, sizeof(text), "Wrong email or password (HTTP %d)", code);
    } else if (code > 0) {
        snprintf(text, sizeof(text), "Server answered HTTP %d / check the address", code);
    } else {
        snprintf(text, sizeof(text), "Server not reachable (%s)", HTTPClient::errorToString(code).c_str());
    }
    publish(text, code == 200, code == 200 ? LogLevel::Info : LogLevel::Error);
    return code == 200;
}

// The server's latest version of a product, for a change that keeps its other fields.
bool fetch_product(int32_t id, ApiProduct &product, char *text, size_t size)
{
    char path[48];
    snprintf(path, sizeof(path), "/api/admin/products/%ld", static_cast<long>(id));
    Body body;
    const int code = request("GET", path, nullptr, body);
    JsonDocument doc(&spiram_allocator);
    if (code != 200 || deserializeJson(doc, body.text(), body.length())) {
        describe_failure(code, body, "Product", text, size);
        return false;
    }
    read_product(doc.as<JsonObjectConst>(), product);
    return true;
}

bool send_product(const ApiProduct &product, char *text, size_t size)
{
    char *json = static_cast<char *>(heap_caps_malloc(2048, MALLOC_CAP_SPIRAM));
    if (!json) {
        snprintf(text, size, "Saving: out of memory");
        return false;
    }
    product_json(product, json, 2048);
    char path[48];
    if (product.id) {
        snprintf(path, sizeof(path), "/api/products/%ld", static_cast<long>(product.id));
    } else {
        strlcpy(path, "/api/products/", sizeof(path));
    }
    Body body;
    const int code = request(product.id ? "PUT" : "POST", path, json, body);
    heap_caps_free(json);
    if (code != 200 && code != 201) {
        describe_failure(code, body, "Saving the product", text, size);
        return false;
    }
    return true;
}

// One command; false with text when it failed.
bool run(const Command &command, char *text, size_t size)
{
    if (!wifi_up()) {
        snprintf(text, size, "No WiFi: connect to WiFi first");
        return false;
    }
    switch (command.op) {
    case Op::AddStock:
    case Op::SetStock: {
        ApiProduct product{};
        if (!fetch_product(command.id, product, text, size)) {
            return false;
        }
        const int32_t before = product.stock;
        product.stock = command.op == Op::AddStock ? before + command.value : command.value;
        if (product.stock < 0) {
            snprintf(text, size, "%s has only %ld in stock", product.name, static_cast<long>(before));
            return false;
        }
        if (!send_product(product, text, size)) {
            return false;
        }
        snprintf(text, size, "%s: stock %ld -> %ld", product.name, static_cast<long>(before),
                 static_cast<long>(product.stock));
        return true;
    }
    case Op::SaveProduct: {
        ApiProduct product = command.product;
        if (product.id) {
            // Stock may have changed since the form opened: the server's own is kept.
            ApiProduct latest{};
            if (!fetch_product(product.id, latest, text, size)) {
                return false;
            }
            product.stock = latest.stock;
        }
        if (!send_product(product, text, size)) {
            return false;
        }
        snprintf(text, size, "%s is %s", product.name, product.id ? "saved" : "added");
        return true;
    }
    case Op::SetOrderStatus: {
        char path[48];
        snprintf(path, sizeof(path), "/api/orders/%ld/status", static_cast<long>(command.id));
        char json[48];
        snprintf(json, sizeof(json), "{\"status\":\"%s\"}", ApiOrderStatusNames[command.value]);
        for (char *c = json; *c; ++c) {
            *c = static_cast<char>(tolower(static_cast<unsigned char>(*c)));
        }
        Body body;
        const int code = request("PATCH", path, json, body);
        if (code != 200) {
            describe_failure(code, body, "Order status", text, size);
            return false;
        }
        snprintf(text, size, "Order %ld is now %s", static_cast<long>(command.id), ApiOrderStatusNames[command.value]);
        return true;
    }
    default:
        return true;
    }
}

// One product photo from the waiting ones, while no other request is waiting.
void download_next_image()
{
    int32_t id = 0;
    char path[96];
    if (!product_images_next(&id, path, sizeof(path))) {
        return;
    }
    Body body;
    const int code = request("GET", path, nullptr, body);
    if (code == 200 && body.length()) {
        product_images_store(id, reinterpret_cast<const uint8_t *>(body.text()), body.length());
    } else {
        // A product without a photo answers 404: nothing to try again.
        product_images_failed(id, code != 404);
    }
}

void api_task(void *)
{
    // The WiFi task sets up the WiFi chip first.
    vTaskDelay(pdMS_TO_TICKS(3000));
    // The saved connection is tested (and the data loaded) once, as soon as WiFi has an address.
    bool started = false;
    for (;;) {
        Command command{};
        // Photos are downloaded one at a time between requests, so a change never waits long.
        const bool photos_waiting = status_connected && product_images_waiting();
        const TickType_t wait = pdMS_TO_TICKS(photos_waiting ? 20 : 1000);
        const bool received = xQueueReceive(commands, &command, wait) == pdTRUE;
        if (!received) {
            if (startup == ApiStartup::Photos && (!photos_waiting || !wifi_up())) {
                startup_done(photos_waiting ? "WiFi lost while loading photos" : "products and photos loaded");
            }
            if (photos_waiting && wifi_up()) {
                download_next_image();  // not "busy": the dashboard and shop need not wait for it
                continue;
            }
            if (!started && wifi_up() && settings_now().email[0]) {
                started = true;
                working = true;
                startup = ApiStartup::Loading;
                char text[160];
                bool loaded = false;
                if (test()) {
                    loaded = load_all(text, sizeof(text));
                    report(text, loaded);
                }
                if (loaded) {
                    startup = ApiStartup::Photos;
                } else {
                    startup_done("the server could not be loaded");
                }
                working = false;
            }
            if (startup == ApiStartup::WaitingForWifi && !wifi_up()) {
                char names[WifiMaxSaved][WifiSsidSize];
                if (millis() >= ApiStartupWifiWaitMs) {
                    startup_done("no WiFi in time");
                } else if (wifi_saved_networks(names, WifiMaxSaved) == 0) {
                    startup_done("no WiFi network saved");
                }
            }
            continue;
        }
        started = true;
        if (startup == ApiStartup::WaitingForWifi || startup == ApiStartup::Loading) {
            startup_done("a request came first");
        }
        working = true;
        api_log("Request: %s", op_name(command.op));
        char text[160] = "";
        if (command.op == Op::Test) {
            if (test()) {
                const bool loaded = load_all(text, sizeof(text));
                report(text, loaded);
            }
        } else if (command.op == Op::Reload) {
            if (!wifi_up()) {
                report("No WiFi: connect to WiFi first", false);
            } else {
                const bool loaded = load_all(text, sizeof(text));
                report(text, loaded);
            }
        } else if (run(command, text, sizeof(text))) {
            // The change is on the server: show it with the data as the server now has it.
            char loaded[160];
            if (!load_all(loaded, sizeof(loaded))) {
                strlcat(text, "; reloading failed", sizeof(text));
            }
            report(text, true);
        } else {
            report(text, false);
        }
        working = false;
    }
}

bool queue(const Command &command)
{
    return commands && xQueueSend(commands, &command, 0) == pdTRUE;
}
}

void api_init()
{
    lock = xSemaphoreCreateMutex();
    commands = xQueueCreate(QueueLength, sizeof(Command));
    storage_ready = preferences.begin("shop-api", false);
    if (!storage_ready || preferences.getBytes("settings", &saved, sizeof(saved)) != sizeof(saved) ||
        saved.url[ApiUrlSize - 1] || saved.email[ApiEmailSize - 1] || saved.password[ApiPasswordSize - 1]) {
        saved = ApiSettings{};
        // Nothing saved yet: no address either, it is set on the dashboard's Server tab.
    }
    if (!saved.url[0] || !saved.email[0]) {
        startup = ApiStartup::Done;  // no server to load from
    }
    if (!lock || !commands || xTaskCreate(api_task, "api", 12288, nullptr, 1, nullptr) != pdPASS) {
        Serial.println("[API] Unable to start the API task");
        commands = nullptr;
        startup = ApiStartup::Done;
        return;
    }
    if (!saved.url[0]) {
        publish("Not configured / set the server address", false, LogLevel::Warning);
    } else if (saved.email[0]) {
        publish("Waiting for WiFi...");
    } else {
        publish("Not configured / set the email and password", false, LogLevel::Warning);
    }
}

void api_settings(ApiSettings *settings)
{
    *settings = settings_now();
    memset(settings->password, 0, sizeof(settings->password));
}

bool api_has_password()
{
    Locked locked;
    return saved.password[0] != '\0';
}

bool api_save_and_test(const ApiSettings &settings)
{
    if (!commands) {
        return false;
    }
    ApiSettings copy;
    {
        Locked locked;
        char kept[ApiPasswordSize];
        memcpy(kept, saved.password, sizeof(kept));
        saved = settings;
        if (!saved.password[0]) {
            memcpy(saved.password, kept, sizeof(kept));  // left empty on the form: unchanged
        }
        memset(kept, 0, sizeof(kept));
        // Without the trailing slash, so paths join cleanly.
        for (size_t end = strlen(saved.url); end > 0 && (saved.url[end - 1] == '/' || saved.url[end - 1] == ' ');
             --end) {
            saved.url[end - 1] = '\0';
        }
        copy = saved;
    }
    if (storage_ready && preferences.putBytes("settings", &copy, sizeof(copy)) != sizeof(copy)) {
        publish("Saving the settings failed", false, LogLevel::Error);
    }
    return api_test();
}

bool api_test()
{
    Command command{};
    command.op = Op::Test;
    return queue(command);
}

void api_status(char *output, size_t output_size)
{
    Locked locked;
    strlcpy(output, status_text, output_size);
}

ApiStartup api_startup()
{
    return startup;
}

void api_startup_progress(size_t *done, size_t *total)
{
    size_t photos_done = 0;
    size_t photos = 0;
    product_images_progress(&photos_done, &photos);
    const ApiStartup now = startup;
    *total = 1 + photos;
    if (now == ApiStartup::Done) {
        *done = *total;
    } else {
        *done = now == ApiStartup::Photos ? 1 + photos_done : 0;
    }
}

bool api_connected()
{
    return status_connected;
}

uint32_t api_status_version()
{
    return status_version;
}

bool api_reload()
{
    Command command{};
    command.op = Op::Reload;
    return queue(command);
}

bool api_add_stock(int32_t product_id, int32_t change)
{
    Command command{};
    command.op = Op::AddStock;
    command.id = product_id;
    command.value = change;
    return queue(command);
}

bool api_set_stock(int32_t product_id, int32_t stock)
{
    Command command{};
    command.op = Op::SetStock;
    command.id = product_id;
    command.value = stock;
    return queue(command);
}

bool api_save_product(const ApiProduct &product)
{
    Command command{};
    command.op = Op::SaveProduct;
    command.product = product;
    return queue(command);
}

bool api_set_order_status(int32_t order_id, ApiOrderStatus status)
{
    Command command{};
    command.op = Op::SetOrderStatus;
    command.id = order_id;
    command.value = static_cast<int32_t>(status);
    return queue(command);
}

bool api_busy()
{
    return working || (commands && uxQueueMessagesWaiting(commands) > 0);
}

namespace
{
void add_log_line(LogLevel level, const char *format, va_list arguments)
{
    char line[LogLineSize];
    struct tm local {};
    size_t length;
    if (time_service_now(&local)) {
        length = strftime(line, sizeof(line), "%H:%M:%S ", &local);
    } else {
        // Before the clock is set: the time since start-up.
        const uint32_t ms = millis();
        length = static_cast<size_t>(snprintf(line, sizeof(line), "+%lu.%lus ", static_cast<unsigned long>(ms / 1000),
                                              static_cast<unsigned long>(ms % 1000 / 100)));
    }
    vsnprintf(line + length, sizeof(line) - length, format, arguments);
    // A "#" would start a colour command in the terminal.
    for (char *c = line; *c; ++c) {
        if (*c == '#') {
            *c = ' ';
        }
    }
    Serial.printf("[API] %s%s\n", level == LogLevel::Error ? "ERROR " : level == LogLevel::Warning ? "WARNING " : "",
                  line);

    xSemaphoreTake(log_mutex(), portMAX_DELAY);
    strlcpy(log_lines[log_next], line, LogLineSize);
    log_levels[log_next] = level;
    log_next = (log_next + 1) % LogLines;
    if (log_count < LogLines) {
        ++log_count;
    }
    ++log_version;
    xSemaphoreGive(log_mutex());
}
}

void api_log(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    add_log_line(LogLevel::Info, format, arguments);
    va_end(arguments);
}

void api_warn(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    add_log_line(LogLevel::Warning, format, arguments);
    va_end(arguments);
}

void api_error(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    add_log_line(LogLevel::Error, format, arguments);
    va_end(arguments);
}

void api_log_text(char *output, size_t output_size, const char *warning_color, const char *error_color)
{
    if (!output_size) {
        return;
    }
    output[0] = '\0';
    xSemaphoreTake(log_mutex(), portMAX_DELAY);
    size_t used = 0;
    const size_t first = (log_next + LogLines - log_count) % LogLines;
    for (size_t i = 0; i < log_count && used + 1 < output_size; ++i) {
        const size_t index = (first + i) % LogLines;
        const char *color = log_levels[index] == LogLevel::Error     ? error_color
                            : log_levels[index] == LogLevel::Warning ? warning_color
                                                                     : nullptr;
        const int written = color ? snprintf(output + used, output_size - used, "%s#%s %s#", i ? "\n" : "", color,
                                             log_lines[index])
                                  : snprintf(output + used, output_size - used, "%s%s", i ? "\n" : "",
                                             log_lines[index]);
        if (written < 0) {
            break;
        }
        used += static_cast<size_t>(written);
    }
    xSemaphoreGive(log_mutex());
}

uint32_t api_log_version()
{
    return log_version;
}

bool api_take_data()
{
    ApiData *taken;
    {
        Locked locked;
        taken = pending;
        pending = nullptr;
    }
    if (!taken) {
        return false;
    }
    heap_caps_free(current);
    current = taken;
    ++data_version;
    return true;
}

uint32_t api_data_version()
{
    return data_version;
}

const ApiData *api_data()
{
    return current;
}

const ApiProduct *api_find_product(int32_t id)
{
    for (size_t i = 0; current && i < current->product_count; ++i) {
        if (current->products[i].id == id) {
            return &current->products[i];
        }
    }
    return nullptr;
}

void api_result(char *output, size_t output_size, bool *ok)
{
    Locked locked;
    strlcpy(output, result_text, output_size);
    *ok = result_ok;
}

uint32_t api_result_version()
{
    return result_version;
}
