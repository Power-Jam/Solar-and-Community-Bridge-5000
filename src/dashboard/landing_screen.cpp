#include "landing_screen.h"
#include "ui.h"

#include "app_start.h"
#include "eez-flow.h"
#include "screens.h"
#include "sd_service.h"
#include "lora_service.h"
#include "gps_service.h"
#include "ina_service.h"
#include "temp_service.h"
#include "board_config.h"
#include "audio_service.h"
#include "time_service.h"
#include "wifi_service.h"
#include "wifi_screen.h"
#include "lora_screen.h"
#include "rfid.h"
#include "users_service.h"
#include "memory_stats.h"
#include "shop_dashboard.h"
#include "pin_service.h"

#include <cstring>
#include <cstdlib>

namespace
{
const lv_color_t Background = lv_color_hex(0x081029);
const lv_color_t Card = lv_color_hex(0x102442);
const lv_color_t Text = lv_color_hex(0xF7F1EC);
const lv_color_t Muted = lv_color_hex(0x8C9CA5);
const lv_color_t Accent = lv_color_hex(0x42F7AD);
const lv_color_t Warning = lv_color_hex(0xFF6B6B);

enum class Screen { Dashboard, Wifi };

Screen current_screen = Screen::Dashboard;
lv_obj_t *landing_screen;
lv_obj_t *dashboard_status;
lv_obj_t *lora_status_label;
lv_obj_t *temperature_label;
lv_obj_t *temperature_status_label;
lv_obj_t *gps_status_label;
lv_obj_t *downlink_status_label;
lv_obj_t *energy_labels[INA_SENSOR_COUNT][3];
struct RfidLabels {
    lv_obj_t *state;  // Connected / Not found
    lv_obj_t *link;   // SS pin and chip
    lv_obj_t *piece;  // what lies on it
    lv_obj_t *uid;
};
RfidLabels rfid_labels[RFID_READER_COUNT];
lv_obj_t *battery_percent_label;
lv_obj_t *clock_label;
lv_obj_t *clock_source_label;
lv_obj_t *memory_labels[4]; // PSRAM, internal RAM, app flash, files in flash
char wifi_status[160] = "Starting WiFi...";
char sd_status[128] = "Starting SD card...";
char lora_status[160] = "Starting LoRaWAN...";
char gps_status[128] = "Waiting for GPS data...";
char audio_status[128] = "Initializing audio...";
char downlink_status[256] = "No downlink received";

void update_energy_labels(lv_obj_t *const (&labels)[3], const InaReading &reading)
{
    char text[32];
    if (!reading.connected) {
        lv_label_set_text(labels[0], "-- V");
        lv_label_set_text(labels[1], "-- A");
        lv_label_set_text(labels[2], "-- W");
        return;
    }

    snprintf(text, sizeof(text), "%.2f V", reading.voltage);
    lv_label_set_text(labels[0], text);
    if (reading.over_range) {
        // Short, so it fits next to the title in the narrower cards.
        lv_label_set_text(labels[1], "> MAX");
        lv_label_set_text(labels[2], "> MAX");
        return;
    }
    snprintf(text, sizeof(text), "%.3f A", reading.current);
    lv_label_set_text(labels[1], text);
    snprintf(text, sizeof(text), "%.2f W", reading.power);
    lv_label_set_text(labels[2], text);
}


void update_wifi_fields()
{
    wifi_screen_status(wifi_status);
    if (dashboard_status) {
        char status[sizeof(wifi_status) + sizeof(sd_status) + 4];
        snprintf(status, sizeof(status), "%s | %s", wifi_status, sd_status);
        lv_label_set_text(dashboard_status, status);
    }
}

void lora_uplink_button_event(lv_event_t *event)
{
    const LoraUplink uplink = static_cast<LoraUplink>(
        reinterpret_cast<intptr_t>(lv_event_get_user_data(event)));
    if (lv_event_get_code(event) == LV_EVENT_CLICKED &&
        !lora_service_request_uplink(uplink)) {
        strlcpy(lora_status, "LoRaWAN request queue full or unavailable",
                sizeof(lora_status));
        if (lora_status_label) {
            lv_label_set_text(lora_status_label, lora_status);
        }
    }
}

lv_obj_t *create_button(lv_obj_t *parent, int x, int y, int width, int height,
                        const char *text, bool accent)
{
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_pos(button, x, y);
    lv_obj_set_size(button, width, height);
    lv_obj_set_style_bg_color(button, accent ? Accent : Card, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(button, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(button, 10, LV_PART_MAIN);

    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    lv_obj_set_style_text_color(label, accent ? Background : Text, LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, LV_PART_MAIN);
    return button;
}

lv_obj_t *create_card(lv_obj_t *parent, int x, int y, int width, int height)
{
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_pos(card, x, y);
    lv_obj_set_size(card, width, height);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(card, Card, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(card, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_all(card, 16, LV_PART_MAIN);
    return card;
}

void add_label(lv_obj_t *parent, int x, int y, const char *text, lv_color_t color,
               const lv_font_t *font = LV_FONT_DEFAULT)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);
    lv_obj_set_style_text_color(label, color, LV_PART_MAIN);
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
}

void open_existing_screens(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED) {
        // FIRST_APP_SCREEN says whether the energy overview comes before choosing a learner.
        eez_flow_set_screen(FIRST_APP_SCREEN, LV_SCR_LOAD_ANIM_NONE, 0, 0);
    }
}

// The WiFi screen (wifi_screen.cpp): the networks in range, as on a phone.
void wifi_button_event(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED) {
        current_screen = Screen::Wifi;
        wifi_screen_open();
    }
}

// The LoRa card's small buttons: darker than the card with a thin accent edge, so they stand
// out from it; green when pressed.
void style_outline_button(lv_obj_t *button)
{
    lv_obj_set_style_bg_color(button, Background, LV_PART_MAIN);
    lv_obj_set_style_border_width(button, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(button, Accent, LV_PART_MAIN);
    lv_obj_set_style_border_opa(button, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(button, Accent, LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_t *label = lv_obj_get_child(button, 0);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_16, LV_PART_MAIN);
    // A label does not get its button's pressed state: let it take the colour from the button.
    lv_obj_remove_local_style_prop(label, LV_STYLE_TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_color(button, Text, LV_PART_MAIN);
    lv_obj_set_style_text_color(button, Background, LV_PART_MAIN | LV_STATE_PRESSED);
}

// The LoRa page (lora_screen.cpp): details and the LoRa messages.
void lora_page_event(lv_event_t *)
{
    lora_screen_open();
}
}

// The dashboards are reached from the app screens: a Dashboard button on the learner's profile
// opens the device dashboard (sensors, WiFi, LoRa), and a Dashboard button on the shop page opens
// the shop dashboard (item prices). Without developer mode both ask for the dashboard PIN first
// (pin_service.h; the first time it is chosen here) and
// are only there while the selected learner is an admin; in developer mode they are always there
// and open straight away.
namespace
{
const lv_color_t HomeGreen = lv_color_hex(0x2F6B45);
const lv_color_t HomeCream = lv_color_hex(0xFAF7EF);
const lv_color_t HomeText = lv_color_hex(0x18352A);
const lv_color_t HomeWarning = lv_color_hex(0xB0202A);
const char *const PinKeys[] = {"1", "2", "3", "\n",
                               "4", "5", "6", "\n",
                               "7", "8", "9", "\n",
                               LV_SYMBOL_BACKSPACE, "0", LV_SYMBOL_OK, ""};

enum class PinTarget : uintptr_t { Device, Shop };

// Enter: to open a dashboard. ChangeOld: the current PIN, before choosing a new one. Choose and
// Confirm: a new PIN, typed twice (the first time, or after Change PIN).
enum class PinStep { Enter, ChangeOld, Choose, Confirm };

lv_obj_t *dashboard_buttons[2];
PinTarget pin_target = PinTarget::Device;
PinStep pin_step = PinStep::Enter;
bool pin_changing = false;  // Change PIN: back to Enter once saved, instead of opening a dashboard
char pin_first[PinMaxLength + 1];
lv_obj_t *pin_overlay;
lv_obj_t *pin_title;
lv_obj_t *pin_field;
lv_obj_t *pin_feedback;
lv_obj_t *pin_cancel;
lv_obj_t *pin_change;

void show_pin_step(PinStep step)
{
    pin_step = step;
    lv_textarea_set_text(pin_field, "");
    lv_textarea_set_placeholder_text(pin_field, step == PinStep::Choose ? "4 to 8 digits" : "");
    const char *const titles[] = {"Enter PIN", "Enter the current PIN", "Choose a new PIN", "New PIN again"};
    lv_label_set_text(pin_title, titles[static_cast<int>(step)]);
    // Change PIN only next to Cancel while entering the PIN; otherwise Cancel takes the whole row.
    const bool change = step == PinStep::Enter;
    if (change) {
        lv_obj_remove_flag(pin_change, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_width(pin_cancel, 146);
        lv_obj_align(pin_cancel, LV_ALIGN_BOTTOM_LEFT, 40, -18);
    } else {
        lv_obj_add_flag(pin_change, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_width(pin_cancel, 300);
        lv_obj_align(pin_cancel, LV_ALIGN_BOTTOM_MID, 0, -18);
    }
}

void close_pin_dialog()
{
    lv_textarea_set_text(pin_field, "");
    lv_label_set_text(pin_feedback, "");
    memset(pin_first, 0, sizeof(pin_first));
    pin_changing = false;
    lv_obj_add_flag(pin_overlay, LV_OBJ_FLAG_HIDDEN);
}

void open_dashboard(PinTarget target)
{
    if (target == PinTarget::Shop) {
        shop_dashboard_open();
    } else {
        current_screen = Screen::Dashboard;
        lv_screen_load(landing_screen);
    }
}

// Shows why a try was refused: a wait after too many wrong ones, or just wrong.
void show_wrong_pin()
{
    lv_textarea_set_text(pin_field, "");
    const uint32_t wait = pin_wait_seconds();
    if (wait > 0) {
        lv_label_set_text_fmt(pin_feedback, "Too many wrong tries: wait %lu s", static_cast<unsigned long>(wait));
    } else {
        lv_label_set_text(pin_feedback, "Wrong PIN, try again");
    }
}

void check_pin()
{
    const char *typed = lv_textarea_get_text(pin_field);
    switch (pin_step) {
    case PinStep::Enter:
    case PinStep::ChangeOld:
        if (!pin_check(typed)) {
            show_wrong_pin();
        } else if (pin_step == PinStep::ChangeOld) {
            lv_label_set_text(pin_feedback, "");
            show_pin_step(PinStep::Choose);
        } else {
            close_pin_dialog();
            open_dashboard(pin_target);
        }
        break;
    case PinStep::Choose:
        if (strlen(typed) < PinMinLength) {
            lv_label_set_text(pin_feedback, "Use 4 to 8 digits");
            lv_textarea_set_text(pin_field, "");
        } else {
            strlcpy(pin_first, typed, sizeof(pin_first));
            lv_label_set_text(pin_feedback, "");
            show_pin_step(PinStep::Confirm);
        }
        break;
    case PinStep::Confirm:
        if (std::strcmp(typed, pin_first) != 0) {
            memset(pin_first, 0, sizeof(pin_first));
            show_pin_step(PinStep::Choose);
            lv_label_set_text(pin_feedback, "The two PINs differ, try again");
        } else if (!pin_set(typed)) {
            show_pin_step(PinStep::Choose);
            lv_label_set_text(pin_feedback, "Saving the PIN failed");
        } else if (pin_changing) {
            memset(pin_first, 0, sizeof(pin_first));
            pin_changing = false;
            show_pin_step(PinStep::Enter);
            lv_label_set_text(pin_feedback, "New PIN saved");
        } else {
            close_pin_dialog();
            open_dashboard(pin_target);
        }
        break;
    }
}

void change_pin_event(lv_event_t *)
{
    pin_changing = true;
    lv_label_set_text(pin_feedback, "");
    show_pin_step(PinStep::ChangeOld);
}

void pin_key_event(lv_event_t *event)
{
    lv_obj_t *keypad = static_cast<lv_obj_t *>(lv_event_get_target(event));
    const char *key = lv_buttonmatrix_get_button_text(keypad, lv_buttonmatrix_get_selected_button(keypad));
    if (!key) {
        return;
    }
    if (std::strcmp(key, LV_SYMBOL_BACKSPACE) == 0) {
        lv_textarea_delete_char(pin_field);
    } else if (std::strcmp(key, LV_SYMBOL_OK) == 0) {
        check_pin();
    } else {
        lv_label_set_text(pin_feedback, "");
        lv_textarea_add_text(pin_field, key);
    }
}

void open_pin_dialog(lv_event_t *event)
{
    close_pin_dialog();
    pin_target = static_cast<PinTarget>(reinterpret_cast<uintptr_t>(lv_event_get_user_data(event)));
#if DEVELOPER_MODE
    open_dashboard(pin_target); // no PIN in developer mode
#else
    // No PIN yet: the first admin chooses one, then the dashboard opens.
    show_pin_step(pin_is_set() ? PinStep::Enter : PinStep::Choose);
    lv_obj_remove_flag(pin_overlay, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(pin_overlay);
#endif
}

void cancel_pin_dialog(lv_event_t *)
{
    close_pin_dialog();
}

void hide_pin_dialog_on_load(lv_event_t *)
{
    close_pin_dialog();
}

void create_dashboard_access()
{
    if (!objects.profile_page || !objects.shop_page) {
        return;
    }

    struct DashboardButton {
        lv_obj_t *page;
        int32_t x;
        int32_t width;
        PinTarget target;
    };
    const DashboardButton buttons[2] = {
        // Profile: in the top row, left of the two shop buttons, as far from them as they are from
        // each other.
        {objects.profile_page, 324, 150, PinTarget::Device},
        // Shop: right of the title, in line with the right edge of the product cards.
        {objects.shop_page, 816, 160, PinTarget::Shop},
    };
    for (size_t i = 0; i < 2; ++i) {
        lv_obj_t *button = lv_button_create(buttons[i].page);
        lv_obj_set_pos(button, buttons[i].x, 100);
        lv_obj_set_size(button, buttons[i].width, 40);
        lv_obj_set_style_radius(button, 12, LV_PART_MAIN);
        lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
        lv_obj_set_style_bg_color(button, HomeGreen, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(button, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_t *button_label = lv_label_create(button);
        lv_label_set_text(button_label, LV_SYMBOL_SETTINGS "  Dashboard");
        lv_obj_set_style_text_color(button_label, HomeCream, LV_PART_MAIN);
        lv_obj_set_style_text_font(button_label, &lv_font_montserrat_20, LV_PART_MAIN);
        lv_obj_center(button_label);
        lv_obj_add_event_cb(button, open_pin_dialog, LV_EVENT_CLICKED,
                            reinterpret_cast<void *>(static_cast<uintptr_t>(buttons[i].target)));
        dashboard_buttons[i] = button;
#if !DEVELOPER_MODE
        if (!users_current_is_admin()) {
            lv_obj_add_flag(button, LV_OBJ_FLAG_HIDDEN);
        }
#endif
    }
    // The learner's name stops before the profile's Dashboard button; a longer one ends in "...".
    lv_obj_set_width(objects.profile_name, 324 - 16 - lv_obj_get_x(objects.profile_name));
    lv_label_set_long_mode(objects.profile_name, LV_LABEL_LONG_DOT);

    // Under the shop's product popup, which covers the whole page while it is open.
    lv_obj_move_to_index(dashboard_buttons[1], lv_obj_get_index(objects.shop_overlay));

    // Darkens the whole screen and catches every touch outside the PIN card. On the top layer,
    // so the same dialog serves the profile and the shop page.
    pin_overlay = lv_obj_create(lv_layer_top());
    lv_obj_set_pos(pin_overlay, 0, 0);
    lv_obj_set_size(pin_overlay, 1024, 600);
    lv_obj_remove_flag(pin_overlay, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(pin_overlay, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(pin_overlay, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(pin_overlay, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_border_width(pin_overlay, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(pin_overlay, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(pin_overlay, 0, LV_PART_MAIN);

    lv_obj_t *card = lv_obj_create(pin_overlay);
    lv_obj_set_size(card, 380, 520);
    lv_obj_center(card);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(card, HomeCream, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(card, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_all(card, 0, LV_PART_MAIN);

    pin_title = lv_label_create(card);
    lv_label_set_text(pin_title, "Enter PIN");
    lv_obj_set_style_text_color(pin_title, HomeText, LV_PART_MAIN);
    lv_obj_set_style_text_font(pin_title, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align(pin_title, LV_ALIGN_TOP_MID, 0, 18);

    pin_field = lv_textarea_create(card);
    lv_obj_set_size(pin_field, 300, LV_SIZE_CONTENT);
    lv_obj_align(pin_field, LV_ALIGN_TOP_MID, 0, 58);
    lv_textarea_set_one_line(pin_field, true);
    lv_textarea_set_password_mode(pin_field, true);
    lv_textarea_set_max_length(pin_field, PinMaxLength);
    lv_textarea_set_accepted_chars(pin_field, "0123456789");
    lv_obj_set_style_text_font(pin_field, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_style_text_align(pin_field, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_remove_flag(pin_field, LV_OBJ_FLAG_CLICK_FOCUSABLE);

    pin_feedback = lv_label_create(card);
    lv_label_set_text(pin_feedback, "");
    lv_obj_set_style_text_color(pin_feedback, HomeWarning, LV_PART_MAIN);
    lv_obj_align(pin_feedback, LV_ALIGN_TOP_MID, 0, 112);

    lv_obj_t *keypad = lv_buttonmatrix_create(card);
    lv_buttonmatrix_set_map(keypad, PinKeys);
    lv_obj_set_size(keypad, 320, 290);
    lv_obj_align(keypad, LV_ALIGN_TOP_MID, 0, 138);
    lv_obj_set_style_bg_opa(keypad, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(keypad, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(keypad, &lv_font_montserrat_24, LV_PART_ITEMS);
    lv_obj_set_style_text_color(keypad, HomeText, LV_PART_ITEMS);
    lv_obj_add_event_cb(keypad, pin_key_event, LV_EVENT_VALUE_CHANGED, nullptr);

    // Cancel and Change PIN side by side; show_pin_step() widens Cancel when Change PIN is hidden.
    lv_obj_t **const card_buttons[] = {&pin_cancel, &pin_change};
    const char *const card_texts[] = {"Cancel", "Change PIN"};
    const lv_event_cb_t card_events[] = {cancel_pin_dialog, change_pin_event};
    for (size_t i = 0; i < 2; ++i) {
        lv_obj_t *button = lv_button_create(card);
        lv_obj_set_size(button, 146, 48);
        lv_obj_align(button, i == 0 ? LV_ALIGN_BOTTOM_LEFT : LV_ALIGN_BOTTOM_RIGHT, i == 0 ? 40 : -40, -18);
        lv_obj_set_style_radius(button, 12, LV_PART_MAIN);
        lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
        lv_obj_set_style_bg_color(button, HomeGreen, LV_PART_MAIN);
        lv_obj_t *label = lv_label_create(button);
        lv_label_set_text(label, card_texts[i]);
        lv_obj_set_style_text_color(label, HomeCream, LV_PART_MAIN);
        lv_obj_set_style_text_font(label, &lv_font_montserrat_20, LV_PART_MAIN);
        lv_obj_center(label);
        lv_obj_add_event_cb(button, card_events[i], LV_EVENT_CLICKED, nullptr);
        *card_buttons[i] = button;
    }

    lv_obj_add_flag(pin_overlay, LV_OBJ_FLAG_HIDDEN);
    // Coming back to either page never shows a half-typed PIN.
    for (const DashboardButton &button : buttons) {
        lv_obj_add_event_cb(button.page, hide_pin_dialog_on_load, LV_EVENT_SCREEN_LOAD_START, nullptr);
    }
}
}

extern "C" void landing_screen_init()
{
    landing_screen = lv_obj_create(nullptr);
    lv_obj_set_size(landing_screen, 1024, 600);
    lv_obj_remove_flag(landing_screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(landing_screen, Background, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(landing_screen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(landing_screen, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(landing_screen, 0, LV_PART_MAIN);

    add_label(landing_screen, 24, 18, "FIELD STATION", Text, &lv_font_montserrat_24);
    add_label(landing_screen, 26, 52, "ENERGY / LOCATION / LORAWAN", Muted);

    lv_obj_t *wifi_button = create_button(landing_screen, 802, 18, 198, 44, "WiFi setup", false);
    lv_obj_add_event_cb(wifi_button, wifi_button_event, LV_EVENT_CLICKED, nullptr);

    // Clock left of the WiFi button, with where the time came from below it.
    clock_label = lv_label_create(landing_screen);
    lv_obj_set_pos(clock_label, 486, 16);
    lv_obj_set_width(clock_label, 300);
    lv_obj_set_style_text_align(clock_label, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_color(clock_label, Text, LV_PART_MAIN);
    lv_obj_set_style_text_font(clock_label, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_label_set_text(clock_label, "--:--:--");
    clock_source_label = lv_label_create(landing_screen);
    lv_obj_set_pos(clock_source_label, 486, 48);
    lv_obj_set_width(clock_source_label, 300);
    lv_obj_set_style_text_align(clock_source_label, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_style_text_color(clock_source_label, Muted, LV_PART_MAIN);
    lv_label_set_text(clock_source_label, "Waiting for GPS or WiFi");

    // Two compact rows: solar panel -> inverter, and below it battery -> inverter.
    const char *titles[INA_SENSOR_COUNT][3] = {
        {"SOLAR VOLTAGE", "SOLAR CURRENT", "SOLAR POWER"},
        {"BATT VOLTAGE", "BATT CURRENT", "BATT POWER"},
    };
    const char *values[] = {"-- V", "-- A", "-- W"};
    // Three columns of 256 px, and on the right a card as tall as both rows for the battery %.
    constexpr int ColumnWidth = 256;
    constexpr int ColumnStep = ColumnWidth + 16;
    for (size_t row = 0; row < INA_SENSOR_COUNT; ++row) {
        for (int i = 0; i < 3; ++i) {
            lv_obj_t *card = create_card(landing_screen, 24 + i * ColumnStep,
                                         84 + static_cast<int>(row) * 54, ColumnWidth, 48);
            lv_obj_t *title = lv_label_create(card);
            lv_label_set_text(title, titles[row][i]);
            lv_obj_set_style_text_color(title, Muted, LV_PART_MAIN);
            lv_obj_align(title, LV_ALIGN_LEFT_MID, 2, 0);

            lv_obj_t *value = lv_label_create(card);
            lv_obj_set_style_text_color(value, i == 2 ? Accent : Text, LV_PART_MAIN);
            lv_obj_set_style_text_font(value, &lv_font_montserrat_24, LV_PART_MAIN);
            lv_label_set_text(value, values[i]);
            lv_obj_align(value, LV_ALIGN_RIGHT_MID, -2, 0);
            energy_labels[row][i] = value;
        }
    }

    lv_obj_t *battery_card =
        create_card(landing_screen, 24 + 3 * ColumnStep, 84, 1000 - (24 + 3 * ColumnStep), 102);
    lv_obj_t *battery_title = lv_label_create(battery_card);
    lv_label_set_text(battery_title, "BATTERY");
    lv_obj_set_style_text_color(battery_title, Muted, LV_PART_MAIN);
    lv_obj_align(battery_title, LV_ALIGN_TOP_MID, 0, -6);
    battery_percent_label = lv_label_create(battery_card);
    lv_obj_set_style_text_color(battery_percent_label, Accent, LV_PART_MAIN);
    lv_obj_set_style_text_font(battery_percent_label, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_label_set_text(battery_percent_label, "--%");
    lv_obj_align(battery_percent_label, LV_ALIGN_BOTTOM_MID, 0, 6);

    dashboard_status = lv_label_create(landing_screen);
    lv_obj_set_pos(dashboard_status, 28, 194);
    lv_obj_set_width(dashboard_status, 960);
    lv_obj_set_style_text_color(dashboard_status, Muted, LV_PART_MAIN);

    // Bottom row, over the full width: temperature, GPS, and LoRaWAN with the buttons.
    constexpr int BottomY = 222;
    constexpr int BottomHeight = 576 - BottomY;

    // Left of LoRaWAN: temperature and GPS on top, the RFID readers below them.
    constexpr int TopCardHeight = 150;
    constexpr int RfidY = BottomY + TopCardHeight + 16;

    // Three cards next to each other: temperature, GPS and memory.
    lv_obj_t *temperature = create_card(landing_screen, 24, BottomY, 216, TopCardHeight);
    add_label(temperature, 0, 0, "TEMPERATURE", Accent, &lv_font_montserrat_20);
    temperature_label = lv_label_create(temperature);
    lv_obj_set_style_text_color(temperature_label, Text, LV_PART_MAIN);
    lv_obj_set_style_text_font(temperature_label, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_label_set_text(temperature_label, "-- \xC2\xB0" "C");
    lv_obj_align(temperature_label, LV_ALIGN_LEFT_MID, 0, 4);
    temperature_status_label = lv_label_create(temperature);
    lv_obj_set_style_text_color(temperature_status_label, Muted, LV_PART_MAIN);
    lv_label_set_text(temperature_status_label, "Waiting for DS18B20...");
    lv_obj_align(temperature_status_label, LV_ALIGN_BOTTOM_LEFT, 0, 0);

    lv_obj_t *gps = create_card(landing_screen, 256, BottomY, 200, TopCardHeight);
    add_label(gps, 0, 0, "GPS POSITION", Accent, &lv_font_montserrat_20);
    gps_status_label = lv_label_create(gps);
    lv_obj_set_pos(gps_status_label, 0, 32);
    lv_obj_set_size(gps_status_label, 200 - 32, TopCardHeight - 32 - 32);
    lv_label_set_long_mode(gps_status_label, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_color(gps_status_label, Muted, LV_PART_MAIN);
    lv_label_set_text(gps_status_label, gps_status);

    lv_obj_t *memory = create_card(landing_screen, 472, BottomY, 192, TopCardHeight);
    add_label(memory, 0, 0, "MEMORY", Accent, &lv_font_montserrat_20);
    for (size_t i = 0; i < 4; ++i) {
        memory_labels[i] = lv_label_create(memory);
        lv_obj_set_pos(memory_labels[i], 0, 32 + static_cast<int>(i) * 21);
        lv_obj_set_width(memory_labels[i], 192 - 32);
        lv_label_set_long_mode(memory_labels[i], LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_color(memory_labels[i], Muted, LV_PART_MAIN);
        lv_label_set_text(memory_labels[i], "");
    }

    // One panel per reader: is it there, how it is wired, and the tag on it.
    lv_obj_t *rfid = create_card(landing_screen, 24, RfidY, 640, 576 - RfidY);
    add_label(rfid, 0, 0, "RFID READERS", Accent, &lv_font_montserrat_20);
    lv_obj_t *bus = lv_label_create(rfid);
    lv_label_set_text_fmt(bus, "SPI  SCK %d / MOSI %d / MISO %d", RFID_GPIO_SCK,
                          RFID_GPIO_MOSI, RFID_GPIO_MISO);
    lv_obj_set_style_text_color(bus, Muted, LV_PART_MAIN);
    lv_obj_align(bus, LV_ALIGN_TOP_RIGHT, 0, 4);
    constexpr int PanelWidth = (608 - 2 * 10) / RFID_READER_COUNT;
    for (uint8_t i = 0; i < RFID_READER_COUNT; ++i) {
        lv_obj_t *panel = lv_obj_create(rfid);
        lv_obj_set_pos(panel, i * (PanelWidth + 10), 34);
        lv_obj_set_size(panel, PanelWidth, 576 - RfidY - 32 - 34);
        lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_bg_color(panel, Background, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(panel, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_width(panel, 0, LV_PART_MAIN);
        lv_obj_set_style_radius(panel, 10, LV_PART_MAIN);
        lv_obj_set_style_pad_all(panel, 10, LV_PART_MAIN);

        char name[16];
        snprintf(name, sizeof(name), "READER %u", i + 1);
        add_label(panel, 0, 0, name, Text);
        RfidLabels &labels = rfid_labels[i];
        labels.state = lv_label_create(panel);
        lv_obj_set_style_text_color(labels.state, Muted, LV_PART_MAIN);
        lv_label_set_text(labels.state, "...");
        lv_obj_align(labels.state, LV_ALIGN_TOP_RIGHT, 0, 0);
        labels.link = lv_label_create(panel);
        lv_obj_set_pos(labels.link, 0, 20);
        lv_obj_set_width(labels.link, PanelWidth - 20);
        lv_label_set_long_mode(labels.link, LV_LABEL_LONG_DOT);
        lv_obj_set_style_text_color(labels.link, Muted, LV_PART_MAIN);
        lv_label_set_text(labels.link, "");
        labels.piece = lv_label_create(panel);
        lv_obj_set_pos(labels.piece, 0, 46);
        lv_obj_set_style_text_font(labels.piece, &lv_font_montserrat_20, LV_PART_MAIN);
        lv_obj_set_style_text_color(labels.piece, Muted, LV_PART_MAIN);
        lv_label_set_text(labels.piece, "");
        labels.uid = lv_label_create(panel);
        lv_obj_set_pos(labels.uid, 0, 72);
        lv_obj_set_width(labels.uid, PanelWidth - 20);
        lv_label_set_long_mode(labels.uid, LV_LABEL_LONG_DOT);
        lv_obj_set_style_text_color(labels.uid, Muted, LV_PART_MAIN);
        lv_label_set_text(labels.uid, "");
    }

    lv_obj_t *status = create_card(landing_screen, 680, BottomY, 320, BottomHeight);
    add_label(status, 16, 16, "CHIRPSTACK", Accent, &lv_font_montserrat_20);

    // Opens the LoRa page: everything the radio knows and the LoRa messages.
    lv_obj_t *info_button = create_button(status, 192, 10, 80, 32, LV_SYMBOL_LIST " Info", false);
    style_outline_button(info_button);
    lv_obj_add_event_cb(info_button, lora_page_event, LV_EVENT_CLICKED, nullptr);

    lora_status_label = lv_label_create(status);
    lv_obj_set_pos(lora_status_label, 16, 48);
    lv_obj_set_size(lora_status_label, 256, 52);
    lv_label_set_long_mode(lora_status_label, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_color(lora_status_label, Muted, LV_PART_MAIN);
    lv_label_set_text(lora_status_label, lora_status);

    downlink_status_label = lv_label_create(status);
    lv_obj_set_pos(downlink_status_label, 16, 104);
    lv_obj_set_size(downlink_status_label, 256, 52);
    lv_label_set_long_mode(downlink_status_label, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_color(downlink_status_label, Muted, LV_PART_MAIN);
    lv_label_set_text(downlink_status_label, downlink_status);

    // The send buttons, two by two under a small title, as wide together as "Mijn schermen".
    // Darker than the card with a thin accent edge, so they stand out from it; green when pressed.
    add_label(status, 16, 162, "SEND VIA LORA", Muted);
    const char *uplink_labels[] = {LV_SYMBOL_UPLOAD "  Temp", LV_SYMBOL_UPLOAD "  Energy",
                                   LV_SYMBOL_UPLOAD "  GPS", LV_SYMBOL_UPLOAD "  Memory"};
    const LoraUplink uplinks[] = {LoraUplink::Temperature, LoraUplink::Energy,
                                  LoraUplink::Gps, LoraUplink::Memory};
    constexpr int SendWidth = (256 - 8) / 2;
    constexpr int SendHeight = 36;
    for (size_t i = 0; i < 4; ++i) {
        lv_obj_t *uplink_button = create_button(
            status, 16 + static_cast<int>(i % 2) * (SendWidth + 8),
            182 + static_cast<int>(i / 2) * (SendHeight + 8), SendWidth, SendHeight,
            uplink_labels[i], false);
        style_outline_button(uplink_button);
        lv_obj_add_event_cb(uplink_button, lora_uplink_button_event,
                            LV_EVENT_CLICKED,
                            reinterpret_cast<void *>(
                                static_cast<intptr_t>(uplinks[i])));
    }

    lv_obj_t *button = create_button(status, 16, 270, 256, 44, "Mijn schermen", true);
    lv_obj_add_event_cb(button, open_existing_screens, LV_EVENT_CLICKED, nullptr);

    lora_screen_create(landing_screen);
    wifi_screen_create(landing_screen);
    update_wifi_fields();
    create_dashboard_access();
    lv_screen_load(landing_screen);
}

// The DS18B20 has no status queue: look at its latest reading once a second.
void update_temperature()
{
    static uint32_t last_ms;
    static bool first = true;
    const uint32_t now = millis();
    if (!temperature_label || (!first && now - last_ms < 1000)) {
        return;
    }
    first = false;
    last_ms = now;
    float celsius = 0.0f;
    if (temp_service_latest(&celsius)) {
        // LVGL's own printf has no %f: format with snprintf.
        char text[24];
        snprintf(text, sizeof(text), "%.1f \xC2\xB0" "C", celsius);
        lv_label_set_text(temperature_label, text);
        lv_label_set_text_fmt(temperature_status_label, "DS18B20 on GPIO%d", TEMP_GPIO_DATA);
    } else {
        lv_label_set_text(temperature_label, "-- \xC2\xB0" "C");
        lv_label_set_text(temperature_status_label, "Sensor not found");
    }
}

// "used/total" in MB, with one decimal for small numbers.
void format_mb(char *text, size_t size, const char *name, size_t used, size_t total)
{
    const float used_mb = used / (1024.0f * 1024.0f);
    const float total_mb = total / (1024.0f * 1024.0f);
    snprintf(text, size, "%s %.1f/%.*f MB", name, used_mb, total_mb < 10.0f ? 1 : 0, total_mb);
}

// Over 85% in use: shown in red.
void set_memory_line(lv_obj_t *label, const char *text, size_t used, size_t total)
{
    lv_label_set_text(label, text);
    const bool full = total && used * 100 / total >= 85;
    lv_obj_set_style_text_color(label, full ? Warning : Muted, LV_PART_MAIN);
}

// Every two seconds: PSRAM and internal RAM in use, and how full the flash is.
void update_memory()
{
    static uint32_t last_ms;
    static bool first = true;
    const uint32_t now = millis();
    if (!memory_labels[0] || (!first && now - last_ms < 2000)) {
        return;
    }
    first = false;
    last_ms = now;
    MemoryStats stats{};
    memory_stats_read(&stats);
    char text[40];

    format_mb(text, sizeof(text), "PSRAM", stats.psram_used, stats.psram_total);
    set_memory_line(memory_labels[0], text, stats.psram_used, stats.psram_total);
    snprintf(text, sizeof(text), "RAM %u/%u KB", static_cast<unsigned>(stats.ram_used / 1024),
             static_cast<unsigned>(stats.ram_total / 1024));
    set_memory_line(memory_labels[1], text, stats.ram_used, stats.ram_total);
    format_mb(text, sizeof(text), "App", stats.app_used, stats.app_total);
    set_memory_line(memory_labels[2], text, stats.app_used, stats.app_total);
    if (stats.files_total) {
        format_mb(text, sizeof(text), "Files", stats.files_used, stats.files_total);
        set_memory_line(memory_labels[3], text, stats.files_used, stats.files_total);
    } else {
        set_memory_line(memory_labels[3], "Files --", 0, 0);
    }
}

// Four times a second: each RFID reader, redrawn only when something changed.
void update_rfid()
{
    static uint32_t last_ms;
    static bool first = true;
    static RfidReaderStatus shown[RFID_READER_COUNT];
    const uint32_t now = millis();
    if (!rfid_labels[0].state || (!first && now - last_ms < 250)) {
        return;
    }
    last_ms = now;
    for (uint8_t i = 0; i < RFID_READER_COUNT; ++i) {
        RfidReaderStatus status{};
        if (!rfid_reader_status(i + 1, &status)) {
            continue;
        }
        RfidReaderStatus &old = shown[i];
        if (!first && status.connected == old.connected && status.version == old.version &&
            status.piece == old.piece && strcmp(status.uid, old.uid) == 0) {
            continue;
        }
        old = status;
        const RfidLabels &labels = rfid_labels[i];
        lv_label_set_text(labels.state, status.connected ? "Connected" : "Not found");
        lv_obj_set_style_text_color(labels.state, status.connected ? Accent : Warning, LV_PART_MAIN);
        if (status.connected) {
            lv_label_set_text_fmt(labels.link, "SS GPIO%u / %s", status.ss_gpio,
                                  rfid_chip_name(status.version));
        } else {
            lv_label_set_text_fmt(labels.link, "SS GPIO%u / no answer", status.ss_gpio);
        }
        if (!status.connected) {
            lv_label_set_text(labels.piece, "--");
            lv_obj_set_style_text_color(labels.piece, Muted, LV_PART_MAIN);
            lv_label_set_text(labels.uid, "Check wiring and 3.3 V");
        } else {
            lv_label_set_text(labels.piece, rfid_piece_name(status.piece));
            lv_obj_set_style_text_color(labels.piece,
                                        status.piece == RfidPiece::None ? Muted : Text,
                                        LV_PART_MAIN);
            if (status.uid[0]) {
                lv_label_set_text_fmt(labels.uid, "UID %s", status.uid);
            } else {
                lv_label_set_text(labels.uid, "Waiting for a tag");
            }
        }
    }
    first = false;
}

// Once a second: the time (SAST) and which source set it.
void update_clock()
{
    static uint32_t last_ms;
    static bool first = true;
    const uint32_t now = millis();
    if (!clock_label || (!first && now - last_ms < 1000)) {
        return;
    }
    first = false;
    last_ms = now;
    struct tm local {};
    if (!time_service_now(&local)) {
        lv_label_set_text(clock_label, "--:--:--");
        lv_label_set_text(clock_source_label, "Waiting for GPS or WiFi");
        return;
    }
    lv_label_set_text_fmt(clock_label, "%02d:%02d:%02d", local.tm_hour, local.tm_min, local.tm_sec);
    const TimeSource source = time_service_source();
    // A soft restart keeps the ESP32 clock, so it can be valid before either source set it.
    const char *from = source == TimeSource::Gps    ? "GPS"
                       : source == TimeSource::Wifi ? "WiFi"
                                                    : "before restart";
    char date[24];
    strftime(date, sizeof(date), "%a %d %b %Y", &local); // "Wed 25 Nov 2026"
    lv_label_set_text_fmt(clock_source_label, "%s / SAST, from %s", date, from);
}

#if !DEVELOPER_MODE
// Another learner may have been selected or created: show the buttons only to admins.
void update_dashboard_access()
{
    if (!dashboard_buttons[0]) {
        return;
    }
    const bool hidden = !users_current_is_admin();
    if (hidden == lv_obj_has_flag(dashboard_buttons[0], LV_OBJ_FLAG_HIDDEN)) {
        return;
    }
    for (lv_obj_t *button : dashboard_buttons) {
        if (hidden) {
            lv_obj_add_flag(button, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_remove_flag(button, LV_OBJ_FLAG_HIDDEN);
        }
    }
    if (hidden) {
        close_pin_dialog();
    }
}
#endif

extern "C" void landing_screen_tick()
{
#if !DEVELOPER_MODE
    update_dashboard_access();
#endif
    update_temperature();
    update_clock();
    update_rfid();
    update_memory();
    lora_screen_tick();
    if (wifi_read_status(wifi_status, sizeof(wifi_status))) {
        update_wifi_fields();
    }
    wifi_screen_tick();
    if (sd_service_read_status(sd_status, sizeof(sd_status))) {
        update_wifi_fields();
    }
    if (lora_service_read_status(lora_status, sizeof(lora_status)) &&
        lora_status_label) {
        lv_label_set_text(lora_status_label, lora_status);
    }
    if (lora_service_read_downlink(downlink_status, sizeof(downlink_status)) &&
        downlink_status_label) {
        lv_label_set_text(downlink_status_label, downlink_status);
    }
    if (gps_service_read_status(gps_status, sizeof(gps_status)) &&
        gps_status_label) {
        lv_label_set_text(gps_status_label, gps_status);
    }
    for (size_t sensor = 0; sensor < INA_SENSOR_COUNT; ++sensor) {
        InaReading energy{};
        if (ina_service_read(static_cast<InaSensor>(sensor), &energy) &&
            energy_labels[sensor][0]) {
            update_energy_labels(energy_labels[sensor], energy);
            if (sensor == INA_BATTERY && battery_percent_label) {
                if (energy.connected && energy.has_battery_percent) {
                    lv_label_set_text_fmt(battery_percent_label, "%u%%", energy.battery_percent);
                } else {
                    lv_label_set_text(battery_percent_label, "--%");
                }
            }
        }
    }
    // Nothing on the dashboard shows it any more; reading keeps the status queue empty.
    audio_service_read_status(audio_status, sizeof(audio_status));
}
