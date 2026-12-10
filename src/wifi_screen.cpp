#include "wifi_screen.h"

#include "app_keyboard.h"
#include "wifi_service.h"

#include <cstdio>
#include <cstring>

namespace
{
// The device dashboard's colours.
const lv_color_t Background = lv_color_hex(0x081029);
const lv_color_t Card = lv_color_hex(0x102442);
const lv_color_t CardPressed = lv_color_hex(0x1B355C);
const lv_color_t BarOff = lv_color_hex(0x2A3F5F);
const lv_color_t Text = lv_color_hex(0xF7F1EC);
const lv_color_t Muted = lv_color_hex(0x8C9CA5);
const lv_color_t Accent = lv_color_hex(0x42F7AD);
const lv_color_t Warning = lv_color_hex(0xFF6B6B);

constexpr uint32_t RescanMs = 15000;
constexpr int32_t ListTop = 100;
constexpr int32_t RowStep = 72;

lv_obj_t *screen;
lv_obj_t *back;
lv_obj_t *status_label;
lv_obj_t *refresh_label;
lv_obj_t *list;
char status_text[160] = "Starting WiFi...";

// What the list shows: the network in use first, then the scan, strongest first.
WifiNetwork shown[WifiMaxScan + 1];
size_t shown_count = 0;
uint32_t shown_scan_version = UINT32_MAX;
uint32_t shown_saved_version = UINT32_MAX;
uint32_t scan_asked_at = 0;
bool scan_asked = false;

// The password page: over the whole screen, with the keyboard.
lv_obj_t *join;
lv_obj_t *join_title;
lv_obj_t *ssid_box;  // title and field, only for "Other network..."
lv_obj_t *ssid_field;
lv_obj_t *password_box;
lv_obj_t *password_field;
lv_obj_t *join_feedback;
lv_obj_t *keyboard;
char join_ssid[WifiSsidSize];  // the network asked for ("" for Other network...)

// A saved network's choices: Connect, Forget, Cancel.
lv_obj_t *sheet;
lv_obj_t *sheet_title;
lv_obj_t *sheet_note;
lv_obj_t *sheet_connect;
char sheet_ssid[WifiSsidSize];

// Every saved network, also those out of range.
lv_obj_t *saved_overlay;
lv_obj_t *saved_list;
char saved_names[WifiMaxSaved][WifiSsidSize];

// --- Small builders ---

lv_obj_t *add_label(lv_obj_t *parent, int32_t x, int32_t y, const char *text, lv_color_t color,
                    const lv_font_t *font = &lv_font_montserrat_16)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);
    lv_obj_set_style_text_color(label, color, LV_PART_MAIN);
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
    return label;
}

lv_obj_t *add_button(lv_obj_t *parent, int32_t x, int32_t y, int32_t width, int32_t height, const char *text,
                     bool accent, lv_event_cb_t callback, void *user_data = nullptr)
{
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_pos(button, x, y);
    lv_obj_set_size(button, width, height);
    lv_obj_set_style_bg_color(button, accent ? Accent : Card, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(button, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(button, 10, LV_PART_MAIN);
    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    lv_obj_set_style_text_color(label, accent ? Background : Text, LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, LV_PART_MAIN);
    if (callback) {
        lv_obj_add_event_cb(button, callback, LV_EVENT_CLICKED, user_data);
    }
    return button;
}

lv_obj_t *add_box(lv_obj_t *parent, int32_t x, int32_t y, int32_t width, int32_t height, lv_color_t color)
{
    lv_obj_t *box = lv_obj_create(parent);
    lv_obj_set_pos(box, x, y);
    lv_obj_set_size(box, width, height);
    lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(box, color, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(box, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(box, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(box, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(box, 0, LV_PART_MAIN);
    return box;
}

// Dims the screen and catches every touch outside its card.
lv_obj_t *add_dimmer(lv_obj_t *parent)
{
    lv_obj_t *dimmer = add_box(parent, 0, 0, 1024, 600, lv_color_hex(0x000000));
    lv_obj_set_style_bg_opa(dimmer, LV_OPA_60, LV_PART_MAIN);
    lv_obj_add_flag(dimmer, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(dimmer, LV_OBJ_FLAG_HIDDEN);
    return dimmer;
}

lv_obj_t *add_card(lv_obj_t *parent, int32_t width, int32_t height)
{
    lv_obj_t *card = add_box(parent, 0, 0, width, height, Background);
    lv_obj_center(card);
    lv_obj_set_style_border_color(card, Card, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 2, LV_PART_MAIN);
    lv_obj_set_style_radius(card, 16, LV_PART_MAIN);
    return card;
}

void show(lv_obj_t *object)
{
    lv_obj_remove_flag(object, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(object);
}

void hide(lv_obj_t *object)
{
    lv_obj_add_flag(object, LV_OBJ_FLAG_HIDDEN);
}

bool showing(lv_obj_t *object)
{
    return object && !lv_obj_has_flag(object, LV_OBJ_FLAG_HIDDEN);
}

// --- Saved networks and the network in use ---

bool is_saved(const char *ssid)
{
    char names[WifiMaxSaved][WifiSsidSize];
    const size_t count = wifi_saved_networks(names, WifiMaxSaved);
    for (size_t i = 0; i < count; ++i) {
        if (strcmp(names[i], ssid) == 0) {
            return true;
        }
    }
    return false;
}

bool is_current(const char *ssid)
{
    char current[WifiSsidSize];
    wifi_current_ssid(current, sizeof(current));
    return current[0] && strcmp(current, ssid) == 0;
}

void set_status(const char *text)
{
    strlcpy(status_text, text, sizeof(status_text));
    if (status_label) {
        lv_label_set_text(status_label, status_text);
    }
}

void look_for_networks()
{
    if (wifi_scan()) {
        scan_asked = true;
        scan_asked_at = lv_tick_get();
    }
}

// --- The password page ---

const char *input_error(const char *ssid, const char *password)
{
    const size_t length = strlen(password);
    if (!ssid[0]) {
        return "Enter the network's name";
    }
    if (length == 0 || (length >= 8 && length <= 63) ||
        (length == 64 && strspn(password, "0123456789abcdefABCDEF") == 64)) {
        return nullptr;
    }
    return "The password has 8 to 63 characters (or 64 hex digits)";
}

const char *join_ssid_text()
{
    return join_ssid[0] ? join_ssid : lv_textarea_get_text(ssid_field);
}

void select_field(lv_obj_t *field)
{
    lv_obj_remove_state(field == ssid_field ? password_field : ssid_field, LV_STATE_FOCUSED);
    lv_obj_add_state(field, LV_STATE_FOCUSED);
    lv_keyboard_set_textarea(keyboard, field);
}

void close_join(lv_event_t * = nullptr)
{
    lv_textarea_set_text(password_field, "");  // a password is never left on screen
    lv_textarea_set_text(ssid_field, "");
    hide(join);
}

void connect_join()
{
    const char *ssid = join_ssid_text();
    const char *password = lv_textarea_get_text(password_field);
    const char *error = input_error(ssid, password);
    if (error) {
        lv_label_set_text(join_feedback, error);
        return;
    }
    if (!wifi_submit_credentials(ssid, password)) {
        lv_label_set_text(join_feedback, "The WiFi is busy: try again in a moment.");
        return;
    }
    char text[96];
    snprintf(text, sizeof(text), "Connecting to %s...", ssid);
    set_status(text);
    close_join();
}

void on_join_connect(lv_event_t *)
{
    connect_join();
}

// The keyboard's OK key: from the name on to the password, and from the password: Connect.
void on_keyboard_ready(lv_event_t *)
{
    if (lv_keyboard_get_textarea(keyboard) == ssid_field) {
        select_field(password_field);
    } else {
        connect_join();
    }
}

void on_field_clicked(lv_event_t *event)
{
    select_field(static_cast<lv_obj_t *>(lv_event_get_target(event)));
}

void on_field_changed(lv_event_t *)
{
    lv_label_set_text(join_feedback, "");
}

// ssid "": Other network..., with a field for the name too.
void open_join(const char *ssid)
{
    strlcpy(join_ssid, ssid, sizeof(join_ssid));
    lv_textarea_set_text(ssid_field, "");
    lv_textarea_set_text(password_field, "");
    lv_label_set_text(join_feedback, "");
    if (ssid[0]) {
        lv_label_set_text_fmt(join_title, "Password for %s", ssid);
        hide(ssid_box);
        lv_obj_set_x(password_box, 32);
        select_field(password_field);
    } else {
        lv_label_set_text(join_title, "Other network");
        show(ssid_box);
        lv_obj_set_x(password_box, 522);
        select_field(ssid_field);
    }
    show(join);
}

// The shop dashboard's keyboard, in the device dashboard's dark colours: keys as the cards, the
// special keys (shift, OK, ...) in the accent colour.
void style_dark_keyboard(lv_obj_t *board)
{
    const auto items = static_cast<lv_style_selector_t>(LV_PART_ITEMS);
    lv_obj_set_style_bg_color(board, Background, LV_PART_MAIN);
    lv_obj_set_style_border_width(board, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(board, Card, LV_PART_ITEMS);
    lv_obj_set_style_text_color(board, Text, LV_PART_ITEMS);
    lv_obj_set_style_border_width(board, 0, LV_PART_ITEMS);
    lv_obj_set_style_shadow_width(board, 0, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(board, Accent, items | LV_STATE_CHECKED);
    lv_obj_set_style_text_color(board, Background, items | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(board, Muted, items | LV_STATE_PRESSED);
}

// A title over a one-line text field, in the dark colours; returns the box holding both.
lv_obj_t *add_field(lv_obj_t *parent, int32_t x, const char *title, bool password, lv_obj_t **field)
{
    lv_obj_t *box = add_box(parent, x, 74, 470, 80, Background);
    add_label(box, 0, 0, title, Muted);
    lv_obj_t *area = lv_textarea_create(box);
    lv_obj_set_pos(area, 0, 22);
    lv_obj_set_size(area, 470, LV_SIZE_CONTENT);
    lv_textarea_set_one_line(area, true);
    lv_textarea_set_max_length(area, password ? 64 : WifiSsidSize - 1);
    lv_textarea_set_password_mode(area, password);
    lv_obj_set_style_text_font(area, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_set_style_bg_color(area, Card, LV_PART_MAIN);
    lv_obj_set_style_text_color(area, Text, LV_PART_MAIN);
    lv_obj_set_style_border_color(area, Card, LV_PART_MAIN);
    lv_obj_set_style_border_color(area, Accent, static_cast<lv_style_selector_t>(LV_PART_MAIN) | LV_STATE_FOCUSED);
    lv_obj_set_style_border_color(area, Accent, LV_PART_CURSOR);
    lv_obj_add_event_cb(area, on_field_clicked, LV_EVENT_CLICKED, nullptr);
    lv_obj_add_event_cb(area, on_field_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    *field = area;
    return box;
}

void create_join()
{
    join = add_box(screen, 0, 0, 1024, 600, Background);
    lv_obj_add_flag(join, LV_OBJ_FLAG_CLICKABLE);  // nothing under it reacts
    join_title = add_label(join, 32, 24, "", Text, &lv_font_montserrat_24);
    lv_obj_set_width(join_title, 620);
    lv_label_set_long_mode(join_title, LV_LABEL_LONG_DOT);
    add_button(join, 680, 16, 150, 48, "Cancel", false, close_join);
    add_button(join, 842, 16, 150, 48, "Connect", true, on_join_connect);
    ssid_box = add_field(join, 32, "NETWORK NAME (SSID)", false, &ssid_field);
    password_box = add_field(join, 522, "PASSWORD (empty for open WiFi)", true, &password_field);
    join_feedback = add_label(join, 32, 170, "", Warning);
    lv_obj_set_width(join_feedback, 960);
    add_label(join, 32, 200, "WPA/WPA2 Personal or open WiFi. Saved once connected, up to 5 networks.", Muted);

    keyboard = app_keyboard_create(join);
    style_dark_keyboard(keyboard);
    lv_obj_add_event_cb(keyboard, on_keyboard_ready, LV_EVENT_READY, nullptr);
    hide(join);
}

// --- A saved network's choices ---

void on_sheet_cancel(lv_event_t *)
{
    hide(sheet);
}

void on_sheet_connect(lv_event_t *)
{
    if (wifi_connect_saved(sheet_ssid)) {
        char text[96];
        snprintf(text, sizeof(text), "Connecting to %s...", sheet_ssid);
        set_status(text);
    }
    hide(sheet);
}

void on_sheet_forget(lv_event_t *)
{
    wifi_forget(sheet_ssid);
    hide(sheet);
}

void open_sheet(const char *ssid)
{
    strlcpy(sheet_ssid, ssid, sizeof(sheet_ssid));
    lv_label_set_text(sheet_title, ssid);
    if (is_current(ssid)) {
        lv_label_set_text_fmt(sheet_note, "Connected. %s", status_text);
        lv_obj_add_flag(sheet_connect, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_label_set_text(sheet_note, "Saved. Connect uses the saved password.");
        lv_obj_remove_flag(sheet_connect, LV_OBJ_FLAG_HIDDEN);
    }
    show(sheet);
}

void create_sheet()
{
    sheet = add_dimmer(screen);
    lv_obj_t *card = add_card(sheet, 600, 250);
    sheet_title = add_label(card, 32, 26, "", Text, &lv_font_montserrat_24);
    lv_obj_set_width(sheet_title, 536);
    lv_label_set_long_mode(sheet_title, LV_LABEL_LONG_DOT);
    sheet_note = add_label(card, 32, 68, "", Muted);
    lv_obj_set_width(sheet_note, 536);
    lv_label_set_long_mode(sheet_note, LV_LABEL_LONG_WRAP);
    sheet_connect = add_button(card, 32, 170, 166, 52, "Connect", true, on_sheet_connect);
    lv_obj_t *forget = add_button(card, 214, 170, 166, 52, "Forget", false, on_sheet_forget);
    lv_obj_set_style_text_color(lv_obj_get_child(forget, 0), Warning, LV_PART_MAIN);
    add_button(card, 396, 170, 166, 52, "Cancel", false, on_sheet_cancel);
}

// --- The list of networks ---

// Four bars, as on a phone: how many are lit says how strong the signal is.
void add_signal(lv_obj_t *row, int8_t rssi)
{
    const int level = rssi >= -55 ? 4 : rssi >= -67 ? 3 : rssi >= -78 ? 2 : 1;
    for (int bar = 0; bar < 4; ++bar) {
        const int32_t height = 8 + bar * 6;
        lv_obj_t *box = add_box(row, 18 + bar * 8, 46 - height, 6, height, bar < level ? Accent : BarOff);
        lv_obj_set_style_radius(box, 2, LV_PART_MAIN);
    }
}

void on_row(lv_event_t *event)
{
    const auto index = reinterpret_cast<uintptr_t>(lv_event_get_user_data(event));
    if (index >= shown_count) {
        return;
    }
    const WifiNetwork &network = shown[index];
    if (is_current(network.ssid) || is_saved(network.ssid)) {
        open_sheet(network.ssid);
    } else if (!network.secured) {
        if (wifi_submit_credentials(network.ssid, "")) {
            char text[96];
            snprintf(text, sizeof(text), "Connecting to %s...", network.ssid);
            set_status(text);
        }
    } else {
        open_join(network.ssid);
    }
}

void on_other(lv_event_t *)
{
    open_join("");
}

lv_obj_t *add_row(size_t index)
{
    lv_obj_t *row = add_box(list, 0, static_cast<int32_t>(index) * RowStep, 960, RowStep - 8, Card);
    lv_obj_set_style_radius(row, 12, LV_PART_MAIN);
    lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(row, CardPressed, static_cast<lv_style_selector_t>(LV_PART_MAIN) | LV_STATE_PRESSED);
    lv_obj_t *arrow = add_label(row, 0, 0, LV_SYMBOL_RIGHT, Muted, &lv_font_montserrat_20);
    lv_obj_align(arrow, LV_ALIGN_RIGHT_MID, -20, 0);
    return row;
}

void build_list()
{
    shown_scan_version = wifi_scan_version();
    shown_saved_version = wifi_saved_version();

    WifiNetwork found[WifiMaxScan];
    bool scanning = false;
    bool failed = false;
    const size_t found_count = wifi_scan_results(found, WifiMaxScan, &scanning, &failed);
    lv_label_set_text(refresh_label, scanning ? "Searching..." : LV_SYMBOL_REFRESH " Refresh");

    // The network in use first, also when the scan missed it.
    char current[WifiSsidSize];
    wifi_current_ssid(current, sizeof(current));
    shown_count = 0;
    if (current[0]) {
        WifiNetwork in_use{};
        strlcpy(in_use.ssid, current, sizeof(in_use.ssid));
        in_use.rssi = -50;
        in_use.secured = true;
        for (size_t i = 0; i < found_count; ++i) {
            if (strcmp(found[i].ssid, current) == 0) {
                in_use = found[i];
            }
        }
        shown[shown_count++] = in_use;
    }
    for (size_t i = 0; i < found_count; ++i) {
        if (strcmp(found[i].ssid, current) != 0) {
            shown[shown_count++] = found[i];
        }
    }

    const int32_t scroll = lv_obj_get_scroll_y(list);
    lv_obj_clean(list);
    for (size_t i = 0; i < shown_count; ++i) {
        const WifiNetwork &network = shown[i];
        const bool in_use = current[0] && strcmp(network.ssid, current) == 0;
        lv_obj_t *row = add_row(i);
        lv_obj_add_event_cb(row, on_row, LV_EVENT_CLICKED, reinterpret_cast<void *>(i));
        add_signal(row, network.rssi);
        lv_obj_t *name = add_label(row, 70, 9, network.ssid, Text, &lv_font_montserrat_20);
        lv_obj_set_width(name, 800);
        lv_label_set_long_mode(name, LV_LABEL_LONG_DOT);
        const char *note = in_use                     ? "Connected"
                           : is_saved(network.ssid)    ? (network.secured ? "Saved - secured" : "Saved - open")
                           : network.secured           ? "Secured"
                                                       : "Open";
        add_label(row, 70, 36, note, in_use ? Accent : Muted);
    }

    // At the end: a network that does not show its name.
    lv_obj_t *other = add_row(shown_count);
    lv_obj_add_event_cb(other, on_other, LV_EVENT_CLICKED, nullptr);
    add_label(other, 22, 20, LV_SYMBOL_PLUS, Muted, &lv_font_montserrat_20);
    add_label(other, 70, 20, "Other network...", Text, &lv_font_montserrat_20);

    if (!found_count) {
        const char *text = scanning ? "Looking for networks..."
                           : failed ? "Could not look for networks. Tap Refresh, or use Other network."
                                    : "Tap Refresh to look for networks.";
        lv_obj_t *message = add_label(list, 8, static_cast<int32_t>(shown_count + 1) * RowStep + 8, text, Muted,
                                      &lv_font_montserrat_20);
        lv_obj_set_width(message, 940);
        lv_label_set_long_mode(message, LV_LABEL_LONG_WRAP);
    }
    lv_obj_update_layout(list);
    lv_obj_scroll_to_y(list, scroll, LV_ANIM_OFF);
}

// --- Every saved network, also those out of range ---

void show_saved();

void on_saved_connect(lv_event_t *event)
{
    const auto index = reinterpret_cast<uintptr_t>(lv_event_get_user_data(event));
    if (index < WifiMaxSaved && wifi_connect_saved(saved_names[index])) {
        char text[96];
        snprintf(text, sizeof(text), "Connecting to %s...", saved_names[index]);
        set_status(text);
        hide(saved_overlay);
    }
}

void on_saved_forget(lv_event_t *event)
{
    const auto index = reinterpret_cast<uintptr_t>(lv_event_get_user_data(event));
    if (index < WifiMaxSaved) {
        wifi_forget(saved_names[index]);  // the list follows once it is gone (see the tick)
    }
}

void on_saved_close(lv_event_t *)
{
    hide(saved_overlay);
}

void on_saved_open(lv_event_t *)
{
    show_saved();
    show(saved_overlay);
}

void show_saved()
{
    lv_obj_clean(saved_list);
    const size_t count = wifi_saved_networks(saved_names, WifiMaxSaved);
    char current[WifiSsidSize];
    wifi_current_ssid(current, sizeof(current));
    for (size_t i = 0; i < count; ++i) {
        lv_obj_t *row = add_box(saved_list, 0, static_cast<int32_t>(i) * 66, 736, 58, Card);
        lv_obj_set_style_radius(row, 10, LV_PART_MAIN);
        const bool in_use = strcmp(current, saved_names[i]) == 0;
        lv_obj_t *name = add_label(row, 16, 0, saved_names[i], Text, &lv_font_montserrat_20);
        lv_obj_set_width(name, in_use ? 330 : 440);
        lv_label_set_long_mode(name, LV_LABEL_LONG_DOT);
        lv_obj_align(name, LV_ALIGN_LEFT_MID, 16, 0);
        if (in_use) {
            lv_obj_t *tag = add_label(row, 0, 0, "Connected", Accent);
            lv_obj_align(tag, LV_ALIGN_LEFT_MID, 356, 0);
        }
        add_button(row, 466, 9, 126, 40, "Connect", !in_use, on_saved_connect, reinterpret_cast<void *>(i));
        lv_obj_t *forget = add_button(row, 600, 9, 126, 40, "Forget", false, on_saved_forget,
                                      reinterpret_cast<void *>(i));
        lv_obj_set_style_text_color(lv_obj_get_child(forget, 0), Warning, LV_PART_MAIN);
    }
    if (!count) {
        add_label(saved_list, 0, 8, "No saved networks yet: a network is saved once it has connected.", Muted,
                  &lv_font_montserrat_20);
    }
}

void create_saved()
{
    saved_overlay = add_dimmer(screen);
    lv_obj_t *card = add_card(saved_overlay, 800, 520);
    add_label(card, 32, 26, "SAVED NETWORKS", Text, &lv_font_montserrat_24);
    char hint[96];
    snprintf(hint, sizeof(hint), "Up to %u. The strongest one in range is used; the others when it is gone.",
             static_cast<unsigned>(WifiMaxSaved));
    add_label(card, 32, 62, hint, Muted);
    add_button(card, 618, 20, 150, 48, "Close", false, on_saved_close);
    saved_list = add_box(card, 32, 100, 736, 5 * 66, Background);
}

// --- The screen ---

void on_refresh(lv_event_t *)
{
    look_for_networks();
}

void on_close(lv_event_t *)
{
    close_join();
    hide(sheet);
    hide(saved_overlay);
    lv_screen_load(back);
}
}

void wifi_screen_create(lv_obj_t *back_screen)
{
    back = back_screen;
    screen = lv_obj_create(nullptr);
    lv_obj_set_size(screen, 1024, 600);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(screen, Background, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);

    add_label(screen, 32, 18, LV_SYMBOL_WIFI "  WiFi", Text, &lv_font_montserrat_28);
    status_label = add_label(screen, 34, 58, status_text, Muted);
    lv_obj_set_width(status_label, 540);
    lv_label_set_long_mode(status_label, LV_LABEL_LONG_DOT);
    lv_obj_t *refresh = add_button(screen, 590, 20, 160, 48, "", false, on_refresh);
    refresh_label = lv_obj_get_child(refresh, 0);
    add_button(screen, 760, 20, 110, 48, "Saved", false, on_saved_open);
    add_button(screen, 880, 20, 112, 48, "Close", false, on_close);

    list = lv_obj_create(screen);
    lv_obj_set_pos(list, 32, ListTop);
    lv_obj_set_size(list, 960, 600 - ListTop - 8);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_style_bg_opa(list, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(list, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(list, 8, LV_PART_MAIN);

    create_sheet();
    create_saved();
    create_join();
    build_list();
}

void wifi_screen_open()
{
    build_list();
    lv_screen_load(screen);
    look_for_networks();
}

void wifi_screen_status(const char *text)
{
    set_status(text);
}

void wifi_screen_tick()
{
    if (!screen || lv_screen_active() != screen) {
        return;
    }
    if (wifi_scan_version() != shown_scan_version || wifi_saved_version() != shown_saved_version) {
        build_list();
        if (showing(saved_overlay)) {
            show_saved();
        }
    }
    // Looks again now and then, but not while a password is typed or a choice is open.
    if (!showing(join) && !showing(sheet) && (!scan_asked || lv_tick_elaps(scan_asked_at) >= RescanMs)) {
        look_for_networks();
    }
}
