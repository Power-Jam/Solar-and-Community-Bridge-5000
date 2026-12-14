#include "lora_screen.h"

#include "board_config.h"
#include "lora_service.h"

#include <Arduino.h>
#include <cstdio>
#include <cstring>

namespace
{
// The device dashboard's colours.
const lv_color_t Background = lv_color_hex(0x081029);
const lv_color_t Card = lv_color_hex(0x102442);
const lv_color_t Text = lv_color_hex(0xF7F1EC);
const lv_color_t Muted = lv_color_hex(0x8C9CA5);
const lv_color_t Accent = lv_color_hex(0x42F7AD);

// Left: the details. Right: the terminal.
constexpr int32_t Top = 92;
constexpr int32_t Bottom = 576;
constexpr int32_t LeftX = 32;
constexpr int32_t LeftWidth = 470;
constexpr int32_t RightX = LeftX + LeftWidth + 16;
constexpr int32_t RightWidth = 992 - RightX;

lv_obj_t *screen;
lv_obj_t *back;
lv_obj_t *values_label;
lv_obj_t *terminal;
lv_obj_t *terminal_label;
uint32_t log_version = UINT32_MAX;

lv_obj_t *add_label(lv_obj_t *parent, int32_t x, int32_t y, const char *text, lv_color_t color,
                    const lv_font_t *font = LV_FONT_DEFAULT)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);
    lv_obj_set_style_text_color(label, color, LV_PART_MAIN);
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
    return label;
}

lv_obj_t *add_card(lv_obj_t *parent, int32_t x, int32_t y, int32_t width, int32_t height)
{
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_pos(card, x, y);
    lv_obj_set_size(card, width, height);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(card, Card, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(card, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_all(card, 18, LV_PART_MAIN);
    return card;
}

// "12 s ago", "5 min ago", "3 h ago".
void format_age(char *text, size_t size, uint32_t since_ms)
{
    const uint32_t seconds = (millis() - since_ms) / 1000;
    if (seconds < 120) {
        snprintf(text, size, "%lu s ago", static_cast<unsigned long>(seconds));
    } else if (seconds < 2 * 3600) {
        snprintf(text, size, "%lu min ago", static_cast<unsigned long>(seconds / 60));
    } else {
        snprintf(text, size, "%lu h ago", static_cast<unsigned long>(seconds / 3600));
    }
}

void update_details()
{
    LoraInfo info{};
    lora_service_info(&info);
    char age[24];
    char line[96];
    char text[1024] = "";
    auto add = [&](const char *value) {
        if (text[0]) {
            strlcat(text, "\n", sizeof(text));
        }
        strlcat(text, value, sizeof(text));
    };

    add(info.joined ? "Joined" : "Not joined yet");
    snprintf(line, sizeof(line), "%08lX%08lX",
             static_cast<unsigned long>(static_cast<uint64_t>(LORA_DEV_EUI) >> 32),
             static_cast<unsigned long>(static_cast<uint64_t>(LORA_DEV_EUI) & 0xFFFFFFFFUL));
    add(line);
    add("EU868 / LoRaWAN 1.1 / Class A");
    snprintf(line, sizeof(line), "%.1f MHz / SF%d / 125 kHz", 868.1 + 0.2 * LORA_CHANNEL_INDEX,
             LORA_SF);
    add(line);
    if (info.has_uplink) {
        snprintf(line, sizeof(line), "%d dBm (max %d dBm)", info.last_power_dbm,
                 LORA_TX_POWER_MAX_DBM);
    } else {
        snprintf(line, sizeof(line), "max %d dBm", LORA_TX_POWER_MAX_DBM);
    }
    add(line);
    if (LORA_AUTO_MINUTES == 0) {
        add("off (buttons only)");
    } else {
        snprintf(line, sizeof(line), "every %d min, all readings", LORA_AUTO_MINUTES);
        add(line);
    }
    if (info.has_uplink) {
        snprintf(line, sizeof(line), "%lu (frame counter %lu)",
                 static_cast<unsigned long>(info.uplinks_sent),
                 static_cast<unsigned long>(info.frame_counter));
        add(line);
        format_age(age, sizeof(age), info.last_uplink_ms);
        snprintf(line, sizeof(line), "%s, %s", info.last_uplink_name, age);
        add(line);
        snprintf(line, sizeof(line), "%lu ms", static_cast<unsigned long>(info.last_airtime_ms));
        add(line);
    } else {
        add("0");
        add("none yet");
        add("--");
    }
    snprintf(line, sizeof(line), "%.1f s of %d s (legal 36 s)",
             info.airtime_last_hour_ms / 1000.0, LORA_AIRTIME_ALLOWANCE_MS_PER_HOUR / 1000);
    add(line);
    if (info.wait_ms == 0) {
        add("allowed now");
    } else {
        snprintf(line, sizeof(line), "in %lu s (airtime limit)",
                 static_cast<unsigned long>(info.wait_ms / 1000 + 1));
        add(line);
    }
    if (info.has_downlink) {
        format_age(age, sizeof(age), info.last_downlink_ms);
        snprintf(line, sizeof(line), "%lu, last %s",
                 static_cast<unsigned long>(info.downlinks_received), age);
        add(line);
        snprintf(line, sizeof(line), "RSSI %.0f dBm / SNR %.1f dB", info.downlink_rssi_dbm,
                 info.downlink_snr_db);
        add(line);
    } else {
        add("none yet");
        add("--");
    }
    lv_label_set_text(values_label, text);
}

// New messages: show them all, scrolled to the newest at the bottom.
void update_terminal(bool force)
{
    static char text[40 * 128 + 40];
    if (force) {
        log_version = UINT32_MAX;
    }
    if (!lora_service_read_log(text, sizeof(text), &log_version)) {
        return;
    }
    lv_label_set_text(terminal_label, text[0] ? text : "No messages yet");
    lv_obj_update_layout(terminal);
    lv_obj_scroll_to_y(terminal, LV_COORD_MAX, LV_ANIM_OFF);
}

void on_back(lv_event_t *)
{
    lv_screen_load(back);
}

void create_details()
{
    lv_obj_t *card = add_card(screen, LeftX, Top, LeftWidth, Bottom - Top);
    add_label(card, 0, 0, "DETAILS", Accent, &lv_font_montserrat_20);

    // Names and values in two labels with the same font and spacing, so their lines match.
    static const char Names[] = "Connection\n"
                                "Device EUI\n"
                                "Network\n"
                                "Channel\n"
                                "Transmit power\n"
                                "Auto send\n"
                                "Uplinks sent\n"
                                "Last uplink\n"
                                "Time on air\n"
                                "Airtime last hour\n"
                                "Next send\n"
                                "Downlinks\n"
                                "Downlink signal";
    constexpr int32_t ListY = 34;
    constexpr int32_t ValueX = 158;
    lv_obj_t *names = add_label(card, 0, ListY, Names, Muted, &lv_font_montserrat_16);
    lv_obj_set_style_text_line_space(names, 6, LV_PART_MAIN);

    values_label = add_label(card, ValueX, ListY, "", Text, &lv_font_montserrat_16);
    lv_obj_set_width(values_label, LeftWidth - 36 - ValueX);
    lv_label_set_long_mode(values_label, LV_LABEL_LONG_CLIP);
    lv_obj_set_style_text_line_space(values_label, 6, LV_PART_MAIN);
}

void create_terminal()
{
    lv_obj_t *card = add_card(screen, RightX, Top, RightWidth, Bottom - Top);
    add_label(card, 0, 0, "TERMINAL", Accent, &lv_font_montserrat_20);
    lv_obj_t *note = add_label(card, 0, 4, "LoRa messages, newest at the bottom", Muted);
    lv_obj_align(note, LV_ALIGN_TOP_RIGHT, 0, 4);

    // A dark, scrollable box like a serial monitor; one label holds all the lines.
    terminal = lv_obj_create(card);
    lv_obj_set_pos(terminal, 0, 34);
    lv_obj_set_size(terminal, RightWidth - 36, Bottom - Top - 36 - 34);
    lv_obj_set_scroll_dir(terminal, LV_DIR_VER);
    lv_obj_set_style_bg_color(terminal, Background, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(terminal, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(terminal, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(terminal, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_all(terminal, 10, LV_PART_MAIN);

    terminal_label = lv_label_create(terminal);
    lv_obj_set_width(terminal_label, lv_pct(100));
    lv_label_set_long_mode(terminal_label, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_color(terminal_label, Accent, LV_PART_MAIN);
    lv_obj_set_style_text_line_space(terminal_label, 3, LV_PART_MAIN);
    lv_label_set_text(terminal_label, "No messages yet");
}
}

void lora_screen_create(lv_obj_t *back_screen)
{
    back = back_screen;
    screen = lv_obj_create(nullptr);
    lv_obj_set_size(screen, 1024, 600);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(screen, Background, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);

    add_label(screen, 32, 18, LV_SYMBOL_UPLOAD "  LoRaWAN", Text, &lv_font_montserrat_28);
    char subtitle[64];
    snprintf(subtitle, sizeof(subtitle), "EU868 / %.1f MHz / SF%d / Class A",
             868.1 + 0.2 * LORA_CHANNEL_INDEX, LORA_SF);
    add_label(screen, 34, 58, subtitle, Muted);

    lv_obj_t *back_button = lv_button_create(screen);
    lv_obj_set_pos(back_button, 880, 20);
    lv_obj_set_size(back_button, 112, 48);
    lv_obj_set_style_bg_color(back_button, Card, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(back_button, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(back_button, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(back_button, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(back_button, 10, LV_PART_MAIN);
    lv_obj_t *back_label = lv_label_create(back_button);
    lv_label_set_text(back_label, LV_SYMBOL_LEFT " Back");
    lv_obj_set_style_text_color(back_label, Text, LV_PART_MAIN);
    lv_obj_set_style_text_font(back_label, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_center(back_label);
    lv_obj_add_event_cb(back_button, on_back, LV_EVENT_CLICKED, nullptr);

    create_details();
    create_terminal();
}

void lora_screen_open()
{
    update_details();
    update_terminal(true);
    lv_screen_load(screen);
}

void lora_screen_tick()
{
    static uint32_t last_ms;
    if (!screen || lv_screen_active() != screen) {
        return;
    }
    update_terminal(false);
    if (millis() - last_ms >= 1000) {
        last_ms = millis();
        update_details();
    }
}
