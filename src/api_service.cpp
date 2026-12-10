#include "api_service.h"

#include <Arduino.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <WiFi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>

#include <cstring>

namespace
{
constexpr const char *DefaultUrl = "http://192.168.98.230:8000";
constexpr const char *LoginPath = "/api/login";
constexpr uint16_t TimeoutMs = 6000;

QueueHandle_t commands;  // ApiSettings to save and test
SemaphoreHandle_t settings_lock;  // for saved and the status
char status_text[160] = "Starting...";
bool status_connected = false;
volatile uint32_t status_version = 0;
ApiSettings saved{};
Preferences preferences;
bool storage_ready = false;

void publish(const char *text, bool connected = false)
{
    if (settings_lock) {
        xSemaphoreTake(settings_lock, portMAX_DELAY);
    }
    strlcpy(status_text, text, sizeof(status_text));
    status_connected = connected;
    ++status_version;
    if (settings_lock) {
        xSemaphoreGive(settings_lock);
    }
    Serial.printf("[API] %s\n", text);
}

ApiSettings current()
{
    ApiSettings copy{};
    xSemaphoreTake(settings_lock, portMAX_DELAY);
    copy = saved;
    xSemaphoreGive(settings_lock);
    return copy;
}

// The string value of "key" in a flat JSON object, such as {"id":1,"name":"Thandi"}.
void json_string(const String &body, const char *key, char *value, size_t size)
{
    value[0] = '\0';
    char pattern[32];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    int at = body.indexOf(pattern);
    if (at < 0) {
        return;
    }
    at = body.indexOf('"', body.indexOf(':', at) + 1);
    if (at < 0) {
        return;
    }
    size_t length = 0;
    for (int i = at + 1; i < static_cast<int>(body.length()) && body[i] != '"' && length + 1 < size; ++i) {
        value[length++] = body[i];
    }
    value[length] = '\0';
}

// GET /api/login with the login: 200 gives the user, 401 a wrong login.
void test(const ApiSettings &settings)
{
    char text[160];
    if (!settings.url[0]) {
        publish("Not configured / set the server address");
        return;
    }
    if (!(WiFi.STA.connected() && WiFi.STA.hasIP())) {
        publish("No WiFi / connect to WiFi first");
        return;
    }
    publish("Connecting...");
    HTTPClient http;
    http.setTimeout(TimeoutMs);
    http.setConnectTimeout(TimeoutMs);
    char url[ApiUrlSize + 16];
    snprintf(url, sizeof(url), "%s%s", settings.url, LoginPath);
    if (!http.begin(url)) {
        publish("Invalid address / use http://host:port");
        return;
    }
    http.setAuthorization(settings.email, settings.password);
    const int code = http.GET();
    const bool connected = code == 200;
    if (connected) {
        const String body = http.getString();
        char name[48];
        char email[64];
        json_string(body, "name", name, sizeof(name));
        json_string(body, "email", email, sizeof(email));
        snprintf(text, sizeof(text), "Connected as %s%s%s%s", name[0] ? name : settings.email,
                 email[0] ? " (" : "", email, email[0] ? ")" : "");
    } else if (code == 401 || code == 403) {
        snprintf(text, sizeof(text), "Wrong email or password (HTTP %d)", code);
    } else if (code > 0) {
        snprintf(text, sizeof(text), "Server answered HTTP %d / check the address", code);
    } else {
        snprintf(text, sizeof(text), "Server not reachable (%s)", HTTPClient::errorToString(code).c_str());
    }
    http.end();
    publish(text, connected);
}

void api_task(void *)
{
    // The WiFi task sets up the WiFi chip first.
    vTaskDelay(pdMS_TO_TICKS(3000));
    // The saved connection is tested once, as soon as WiFi has an address.
    bool tested = false;
    for (;;) {
        ApiSettings settings{};
        if (xQueueReceive(commands, &settings, pdMS_TO_TICKS(1000)) == pdTRUE) {
            test(settings);
            tested = true;
        } else if (!tested && WiFi.STA.connected() && WiFi.STA.hasIP()) {
            test(current());
            tested = true;
        }
    }
}
}

void api_init()
{
    settings_lock = xSemaphoreCreateMutex();
    commands = xQueueCreate(1, sizeof(ApiSettings));
    storage_ready = preferences.begin("shop-api", false);
    if (!storage_ready || preferences.getBytes("settings", &saved, sizeof(saved)) != sizeof(saved) ||
        saved.url[ApiUrlSize - 1] || saved.email[ApiEmailSize - 1] || saved.password[ApiPasswordSize - 1]) {
        saved = ApiSettings{};
        strlcpy(saved.url, DefaultUrl, sizeof(saved.url));
    }
    if (!settings_lock || !commands ||
        xTaskCreate(api_task, "api", 8192, nullptr, 1, nullptr) != pdPASS) {
        Serial.println("[API] Unable to start the API task");
        return;
    }
    publish(saved.email[0] ? "Waiting for WiFi..." : "Not configured / set the email and password");
}

void api_settings(ApiSettings *settings)
{
    *settings = current();
}

bool api_save_and_test(const ApiSettings &settings)
{
    if (!commands) {
        return false;
    }
    xSemaphoreTake(settings_lock, portMAX_DELAY);
    saved = settings;
    // Without the trailing slash, so paths join cleanly.
    for (size_t end = strlen(saved.url); end > 0 && (saved.url[end - 1] == '/' || saved.url[end - 1] == ' ');
         --end) {
        saved.url[end - 1] = '\0';
    }
    const ApiSettings copy = saved;
    xSemaphoreGive(settings_lock);
    if (storage_ready && preferences.putBytes("settings", &copy, sizeof(copy)) != sizeof(copy)) {
        publish("Saving the settings failed");
    }
    return xQueueOverwrite(commands, &copy) == pdTRUE;
}

bool api_test()
{
    const ApiSettings copy = current();
    return commands && xQueueOverwrite(commands, &copy) == pdTRUE;
}

void api_status(char *output, size_t output_size)
{
    xSemaphoreTake(settings_lock, portMAX_DELAY);
    strlcpy(output, status_text, output_size);
    xSemaphoreGive(settings_lock);
}

bool api_connected()
{
    return status_connected;
}

uint32_t api_status_version()
{
    return status_version;
}
