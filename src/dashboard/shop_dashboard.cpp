#include "shop_dashboard.h"

#include "api_service.h"
#include "app_keyboard.h"
#include "craft_money.h"
#include "eez-flow.h"
#include "screens.h"

#include <lvgl.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

// The craft shop's dashboard, for admins. It exists only while it is open, so it takes no memory
// the rest of the time. Everything comes from the shop's web server (api_service), not from the
// files on the device:
//   Stock      every active product with its stock, reorder level and OK / REORDER;
//              made-to-order products are listed as such. New stock and Adjust change the stock.
//   Low stock  the products at or below their reorder level, furthest below first.
//   Products   every product, inactive ones too; tap one to edit it, or add one.
//   Orders     every order with its status, which can be changed; tap one to see all its lines.
//   Server     the server's address and login, whether they work, and a terminal with everything
//              the API task does (requests, answers, timings, photos).
// A change is sent to the server; after it the dashboard shows the data as the server then has it.
namespace
{
const lv_color_t Green = lv_color_hex(0x2F6B45);
const lv_color_t Cream = lv_color_hex(0xFAF7EF);
const lv_color_t RowColor = lv_color_hex(0xF0EADC);
const lv_color_t RowAlt = lv_color_hex(0xF6F1E6);
const lv_color_t Text = lv_color_hex(0x18352A);
const lv_color_t Muted = lv_color_hex(0x5E6F66);
const lv_color_t Warning = lv_color_hex(0xB0202A);
const lv_color_t Amber = lv_color_hex(0xC77B12);

enum Tab : uint32_t { StockTab, LowStockTab, ProductsTab, OrdersTab, ServerTab, TabCount };
const char *const TabButtons[] = {"Stock", "Low stock", "Products", "Orders", "Server", ""};

constexpr int32_t ListX = 40;
constexpr int32_t ListWidth = 944;
constexpr int32_t RowHeight = 44;
constexpr int32_t RowStep = 48;
constexpr size_t MaxOrdersShown = 100;  // the most recent ones
constexpr size_t OptionSize = ApiNameSize + 12;
constexpr size_t OptionsSize = ApiMaxProducts * OptionSize;

lv_obj_t *screen;
lv_obj_t *summary;
lv_obj_t *tabs;
lv_obj_t *header;
lv_obj_t *list;
lv_obj_t *actions[2];
Tab tab = StockTab;

// --- Small builders ---

lv_obj_t *add_label(lv_obj_t *parent, const char *text, lv_color_t color, const lv_font_t *font)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_color(label, color, LV_PART_MAIN);
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
    return label;
}

lv_obj_t *add_button(lv_obj_t *parent, int32_t x, int32_t y, int32_t width, int32_t height, const char *text,
                     bool filled, lv_event_cb_t callback, void *user_data = nullptr)
{
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_pos(button, x, y);
    lv_obj_set_size(button, width, height);
    lv_obj_set_style_radius(button, 12, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(button, filled ? Green : Cream, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(button, Green, LV_PART_MAIN);
    lv_obj_set_style_border_width(button, filled ? 0 : 2, LV_PART_MAIN);
    lv_obj_set_style_opa(button, LV_OPA_40, LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_t *label = add_label(button, text, filled ? Cream : Green, &lv_font_montserrat_20);
    lv_obj_center(label);
    if (callback) {
        lv_obj_add_event_cb(button, callback, LV_EVENT_CLICKED, user_data);
    }
    return button;
}

// A plain container without scrolling, padding or border.
lv_obj_t *add_panel(lv_obj_t *parent, int32_t x, int32_t y, int32_t width, int32_t height, lv_color_t color)
{
    lv_obj_t *panel = lv_obj_create(parent);
    lv_obj_set_pos(panel, x, y);
    lv_obj_set_size(panel, width, height);
    lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(panel, color, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(panel, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(panel, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(panel, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(panel, 0, LV_PART_MAIN);
    return panel;
}

// One column of a table row; numbers are right-aligned.
lv_obj_t *add_cell(lv_obj_t *row, int32_t x, int32_t width, const char *text, bool right = false,
                   lv_color_t color = Text, const lv_font_t *font = &lv_font_montserrat_16)
{
    lv_obj_t *cell = add_label(row, text, color, font);
    lv_obj_set_width(cell, width);
    lv_label_set_long_mode(cell, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_align(cell, right ? LV_TEXT_ALIGN_RIGHT : LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_align(cell, LV_ALIGN_LEFT_MID, x, 0);
    return cell;
}

lv_obj_t *add_row(size_t index, bool clickable = false)
{
    lv_obj_t *row = add_panel(list, 0, static_cast<int32_t>(index) * RowStep, ListWidth, RowHeight,
                              index % 2 ? RowAlt : RowColor);
    lv_obj_set_style_radius(row, 10, LV_PART_MAIN);
    if (clickable) {
        lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_style_bg_color(row, lv_color_hex(0xE2DBC9), LV_PART_MAIN | LV_STATE_PRESSED);
    } else {
        lv_obj_remove_flag(row, LV_OBJ_FLAG_CLICKABLE);
    }
    return row;
}

// A coloured word, such as OK or REORDER.
void add_tag(lv_obj_t *row, int32_t x, const char *text, lv_color_t color)
{
    lv_obj_t *tag = add_panel(row, x, 8, LV_SIZE_CONTENT, 28, color);
    lv_obj_set_style_radius(tag, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_hor(tag, 10, LV_PART_MAIN);
    lv_obj_t *label = add_label(tag, text, Cream, &lv_font_montserrat_16);
    lv_obj_center(label);
}

struct Column {
    int32_t x;
    int32_t width;
    const char *title;
    bool right;
};

void show_header(const Column *columns, size_t count)
{
    lv_obj_clean(header);
    for (size_t i = 0; i < count; ++i) {
        add_cell(header, columns[i].x, columns[i].width, columns[i].title, columns[i].right, Muted);
    }
}

// What the dashboard itself has to say goes to the terminal on the Server tab, with the server's
// own messages; there is no message line at the top.
void show_message(const char *text, bool good)
{
    if (good) {
        api_log("Dashboard: %s", text);
    } else {
        api_warn("Dashboard: %s", text);
    }
}

const char *number(int32_t value, char *text, size_t size)
{
    snprintf(text, size, "%ld", static_cast<long>(value));
    return text;
}

// The server's product id, as the dashboard shows it.
const char *product_id(int32_t id, char *text, size_t size)
{
    snprintf(text, size, "#%ld", static_cast<long>(id));
    return text;
}

bool needs_reorder(const ApiProduct &p)
{
    return !p.made_to_order && p.stock <= p.reorder_level;
}

// --- Tabs ---

void show_tab(bool keep_scroll = false);

const Column StockColumns[] = {
    {12, 60, "ID", false}, {80, 300, "Product", false}, {390, 170, "Category", false},
    {560, 100, "On hand", true}, {670, 110, "Reorder at", true}, {800, 130, "Status", false},
};

void show_stock(const ApiData &data)
{
    show_header(StockColumns, 6);
    size_t row_index = 0;
    size_t to_reorder = 0;
    char text[16];
    for (size_t i = 0; i < data.product_count; ++i) {
        const ApiProduct &p = data.products[i];
        if (!p.active) {
            continue;
        }
        lv_obj_t *row = add_row(row_index++);
        add_cell(row, 12, 60, product_id(p.id, text, sizeof(text)));
        add_cell(row, 80, 300, p.name);
        add_cell(row, 390, 170, p.category, false, Muted);
        if (p.made_to_order) {
            add_cell(row, 560, 100, "-", true, Muted);
            add_cell(row, 670, 110, "-", true, Muted);
            add_cell(row, 800, 130, "Made to order", false, Muted);
        } else {
            add_cell(row, 560, 100, number(p.stock, text, sizeof(text)), true, Text, &lv_font_montserrat_20);
            add_cell(row, 670, 110, number(p.reorder_level, text, sizeof(text)), true);
            const bool reorder = needs_reorder(p);
            add_tag(row, 800, reorder ? "REORDER" : "OK", reorder ? Warning : Green);
            to_reorder += reorder ? 1 : 0;
        }
    }
    lv_label_set_text_fmt(summary, "%u active product(s), %u to reorder.", static_cast<unsigned>(row_index),
                          static_cast<unsigned>(to_reorder));
}

const Column LowStockColumns[] = {
    {12, 60, "ID", false}, {80, 380, "Product", false}, {470, 110, "On hand", true},
    {600, 120, "Reorder at", true}, {740, 120, "Below by", true},
};

void show_low_stock(const ApiData &data)
{
    show_header(LowStockColumns, 5);
    // Furthest below the reorder level first.
    size_t order[ApiMaxProducts];
    size_t count = 0;
    for (size_t i = 0; i < data.product_count; ++i) {
        if (data.products[i].active && needs_reorder(data.products[i])) {
            order[count++] = i;
        }
    }
    const auto shortfall = [&data](size_t i) { return data.products[i].reorder_level - data.products[i].stock; };
    for (size_t i = 1; i < count; ++i) {
        for (size_t j = i; j > 0 && shortfall(order[j]) > shortfall(order[j - 1]); --j) {
            const size_t swap = order[j];
            order[j] = order[j - 1];
            order[j - 1] = swap;
        }
    }
    char text[16];
    for (size_t r = 0; r < count; ++r) {
        const ApiProduct &p = data.products[order[r]];
        lv_obj_t *row = add_row(r);
        add_cell(row, 12, 60, product_id(p.id, text, sizeof(text)));
        add_cell(row, 80, 380, p.name);
        add_cell(row, 470, 110, number(p.stock, text, sizeof(text)), true, Warning, &lv_font_montserrat_20);
        add_cell(row, 600, 120, number(p.reorder_level, text, sizeof(text)), true);
        add_cell(row, 740, 120, number(shortfall(order[r]), text, sizeof(text)), true, Amber, &lv_font_montserrat_20);
    }
    if (count) {
        lv_label_set_text_fmt(summary, "%u product(s) at or below their reorder level, furthest below first.",
                              static_cast<unsigned>(count));
    } else {
        lv_label_set_text(summary, "Every stocked product is above its reorder level.");
    }
}

void open_product_form(int32_t id);

void on_product_row(lv_event_t *event)
{
    open_product_form(static_cast<int32_t>(reinterpret_cast<intptr_t>(lv_event_get_user_data(event))));
}

const Column ProductColumns[] = {
    {12, 60, "ID", false},        {80, 290, "Name", false},        {380, 180, "Category", false},
    {570, 100, "Price", true},    {680, 100, "Unit cost", true},   {790, 70, "Reorder", true},
    {876, 66, "Active", false},
};

void show_products(const ApiData &data)
{
    show_header(ProductColumns, 7);
    char text[24];
    for (size_t i = 0; i < data.product_count; ++i) {
        const ApiProduct &p = data.products[i];
        lv_obj_t *row = add_row(i, true);
        lv_obj_add_event_cb(row, on_product_row, LV_EVENT_CLICKED, reinterpret_cast<void *>(static_cast<intptr_t>(p.id)));
        const lv_color_t color = p.active ? Text : Muted;
        add_cell(row, 12, 60, product_id(p.id, text, sizeof(text)), false, color);
        add_cell(row, 80, 290, p.name, false, color);
        add_cell(row, 380, 180, p.category, false, Muted);
        craft_format_money(p.price, text, sizeof(text));
        add_cell(row, 570, 100, text, true, color);
        craft_format_money(p.unit_cost, text, sizeof(text));
        add_cell(row, 680, 100, text, true, Muted);
        add_cell(row, 790, 70, p.made_to_order ? "to order" : number(p.reorder_level, text, sizeof(text)), true, color);
        add_cell(row, 876, 66, p.active ? "Yes" : "No", false, p.active ? Green : Warning);
    }
    lv_label_set_text_fmt(summary, "%u product(s). Tap one to change it or to make it inactive.",
                          static_cast<unsigned>(data.product_count));
}

const char *const StatusOptions = "Pending\nCompleted\nReturned\nCancelled";

void on_order_status(lv_event_t *event)
{
    lv_obj_t *dropdown = static_cast<lv_obj_t *>(lv_event_get_target(event));
    const auto order_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(lv_event_get_user_data(event)));
    const auto status = static_cast<ApiOrderStatus>(lv_dropdown_get_selected(dropdown));
    char text[96];
    if (api_set_order_status(order_id, status)) {
        snprintf(text, sizeof(text), "Order %ld: saving %s...", static_cast<long>(order_id),
                 ApiOrderStatusNames[static_cast<size_t>(status)]);
        show_message(text, true);
    } else {
        show_message("The server is still busy: try again in a moment.", false);
    }
}

int32_t order_total(const ApiData &data, const ApiOrder &o)
{
    int32_t total = 0;
    for (size_t m = 0; m < o.item_count; ++m) {
        const ApiOrderItem &item = data.items[o.first_item + m];
        total += item.quantity * item.price;
    }
    return total;
}

void open_order(int32_t id);

void on_order_row(lv_event_t *event)
{
    open_order(static_cast<int32_t>(reinterpret_cast<intptr_t>(lv_event_get_user_data(event))));
}

const Column OrderColumns[] = {
    {12, 110, "Order", false}, {130, 110, "Date", false}, {250, 360, "Products", false},
    {620, 110, "Total", true}, {760, 170, "Status", false},
};

void show_orders(const ApiData &data)
{
    show_header(OrderColumns, 5);
    // Newest (highest id) first.
    size_t order[ApiMaxOrders];
    for (size_t i = 0; i < data.order_count; ++i) {
        order[i] = i;
    }
    for (size_t i = 1; i < data.order_count; ++i) {
        for (size_t j = i; j > 0 && data.orders[order[j]].id > data.orders[order[j - 1]].id; --j) {
            const size_t swap = order[j];
            order[j] = order[j - 1];
            order[j - 1] = swap;
        }
    }
    const size_t shown = data.order_count < MaxOrdersShown ? data.order_count : MaxOrdersShown;
    for (size_t r = 0; r < shown; ++r) {
        const ApiOrder &o = data.orders[order[r]];
        const int32_t total = order_total(data, o);
        char items[96] = "-";
        if (o.item_count) {
            const ApiOrderItem &first = data.items[o.first_item];
            const ApiProduct *product = api_find_product(first.product_id);
            const char *name = first.name[0] ? first.name : product ? product->name : "?";
            int length = snprintf(items, sizeof(items), "%ld x %s", static_cast<long>(first.quantity), name);
            if (o.item_count > 1 && length > 0 && static_cast<size_t>(length) < sizeof(items)) {
                snprintf(items + length, sizeof(items) - length, " + %u more", static_cast<unsigned>(o.item_count - 1));
            }
        }

        char text[16];
        lv_obj_t *row = add_row(r, true);
        lv_obj_add_event_cb(row, on_order_row, LV_EVENT_CLICKED, reinterpret_cast<void *>(static_cast<intptr_t>(o.id)));
        add_cell(row, 12, 110, product_id(o.id, text, sizeof(text)));
        add_cell(row, 130, 110, o.date[0] ? o.date : "-", false, Muted);
        add_cell(row, 250, 360, items);
        char money[24];
        craft_format_money(total, money, sizeof(money));
        add_cell(row, 620, 110, money, true);
        lv_obj_t *dropdown = lv_dropdown_create(row);
        lv_dropdown_set_options(dropdown, StatusOptions);
        lv_dropdown_set_selected(dropdown, static_cast<uint32_t>(o.status));
        lv_obj_set_size(dropdown, 170, 40);
        lv_obj_align(dropdown, LV_ALIGN_LEFT_MID, 760, 0);
        lv_obj_set_style_pad_ver(dropdown, 8, LV_PART_MAIN);
        lv_obj_add_event_cb(dropdown, on_order_status, LV_EVENT_VALUE_CHANGED,
                            reinterpret_cast<void *>(static_cast<intptr_t>(o.id)));
    }
    if (!data.order_count) {
        lv_label_set_text(summary, "No orders yet on the server.");
    } else if (data.order_count > shown) {
        lv_label_set_text_fmt(summary, "The newest %u of %u orders. Tap one to open it; a new status is saved on the server.",
                              static_cast<unsigned>(shown), static_cast<unsigned>(data.order_count));
    } else {
        lv_label_set_text_fmt(summary, "%u order(s), newest first. Tap one to open it; a new status is saved on the server.",
                              static_cast<unsigned>(data.order_count));
    }
}

void on_new_stock(lv_event_t *);
void on_adjust(lv_event_t *);
void on_add_product(lv_event_t *);
void on_server_edit(lv_event_t *);

// --- Server tab ---

lv_obj_t *server_status;  // in the Server tab's list while it shows
lv_timer_t *status_timer;
uint32_t shown_api_version = UINT32_MAX;
// The terminal's colours: everything else in its green, warnings in amber, errors in red.
const char *const TerminalWarning = "F2C14E";
const char *const TerminalError = "FF6B6B";
lv_obj_t *terminal;        // in the Server tab's list while it shows
lv_obj_t *terminal_text;
uint32_t shown_log_version = UINT32_MAX;
char log_text[80 * (120 + 12)];  // 80 lines, each with room for its colour command
uint32_t shown_result_version = 0;
uint32_t shown_data_version = 0;
bool data_waiting = false;  // new data came while a form was open
bool load_failed = false;   // the last request failed and there is no data yet

void show_server_status()
{
    if (!server_status) {
        return;
    }
    char text[160];
    api_status(text, sizeof(text));
    lv_label_set_text(server_status, text);
    lv_obj_set_style_text_color(server_status, api_connected() ? Green : Warning, LV_PART_MAIN);
    shown_api_version = api_status_version();
}

void on_server_test(lv_event_t *)
{
    if (!api_test()) {
        show_message("Unable to start the connection test.", false);
    }
}

const Column ServerColumns[] = {{12, 200, "Setting", false}, {220, 700, "Value", false}};

// The log, with the newest line at the bottom. It follows new lines unless it was scrolled up.
void show_terminal()
{
    if (!terminal_text) {
        return;
    }
    const bool at_bottom = lv_obj_get_scroll_bottom(terminal) <= 8;
    api_log_text(log_text, sizeof(log_text), TerminalWarning, TerminalError);
    lv_label_set_text(terminal_text, log_text[0] ? log_text : "Nothing yet.");
    shown_log_version = api_log_version();
    if (at_bottom) {
        lv_obj_update_layout(terminal);
        lv_obj_scroll_to_y(terminal, LV_COORD_MAX, LV_ANIM_OFF);
    }
}

void show_server()
{
    show_header(ServerColumns, 2);
    ApiSettings settings{};
    api_settings(&settings);
    const char *const names[] = {"Server address", "Email", "Password", "Connection"};
    const char *const values[] = {settings.url, settings.email[0] ? settings.email : "-",
                                  api_has_password() ? "Saved" : "-", ""};
    for (size_t i = 0; i < 4; ++i) {
        lv_obj_t *row = add_row(i);
        add_cell(row, 12, 200, names[i], false, Muted);
        lv_obj_t *value = add_cell(row, 220, 700, values[i], false, Text, &lv_font_montserrat_20);
        if (i == 3) {
            server_status = value;
        }
    }
    show_server_status();

    // A terminal under the settings, filling the rest of the list.
    constexpr int32_t TerminalTop = 4 * RowStep + 4;
    terminal = add_panel(list, 0, TerminalTop, ListWidth, lv_obj_get_height(list) - TerminalTop - 8,
                         lv_color_hex(0x0F1F17));
    lv_obj_set_style_radius(terminal, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_all(terminal, 10, LV_PART_MAIN);
    lv_obj_add_flag(terminal, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(terminal, LV_DIR_VER);
    lv_obj_remove_flag(terminal, LV_OBJ_FLAG_SCROLL_CHAIN_VER);
    terminal_text = add_label(terminal, "", lv_color_hex(0x9BE7B0), &lv_font_unscii_8);
    lv_obj_set_width(terminal_text, ListWidth - 20);
    lv_label_set_long_mode(terminal_text, LV_LABEL_LONG_WRAP);
    lv_label_set_recolor(terminal_text, true);
    lv_obj_scroll_to_y(terminal, LV_COORD_MAX, LV_ANIM_OFF);
    show_terminal();
    lv_label_set_text(summary, "The shop's web server. Edit sets its address and login; Test logs in again.");
}

// The buttons right of the tabs, for what the tab can do.
void show_actions()
{
    for (lv_obj_t *&button : actions) {
        if (button) {
            lv_obj_delete(button);
            button = nullptr;
        }
    }
    if (tab == StockTab) {
        actions[0] = add_button(screen, 664, 88, 150, 48, LV_SYMBOL_PLUS " New stock", true, on_new_stock);
        actions[1] = add_button(screen, 826, 88, 158, 48, LV_SYMBOL_EDIT " Adjust", false, on_adjust);
    } else if (tab == LowStockTab) {
        actions[0] = add_button(screen, 834, 88, 150, 48, LV_SYMBOL_PLUS " New stock", true, on_new_stock);
    } else if (tab == ProductsTab) {
        actions[0] = add_button(screen, 764, 88, 220, 48, LV_SYMBOL_PLUS " Add product", true, on_add_product);
    } else if (tab == ServerTab) {
        actions[0] = add_button(screen, 664, 88, 150, 48, LV_SYMBOL_EDIT " Edit", true, on_server_edit);
        actions[1] = add_button(screen, 826, 88, 158, 48, LV_SYMBOL_REFRESH " Test", false, on_server_test);
    }
}

void show_tab(bool keep_scroll)
{
    const int32_t scroll = lv_obj_get_scroll_y(list);
    lv_obj_clean(list);
    server_status = nullptr;
    terminal = nullptr;
    terminal_text = nullptr;
    show_actions();
    if (tab == ServerTab) {
        // Shown also while there is no connection: that is where it is set up.
        show_server();
        return;
    }
    const ApiData *data = api_data();
    if (!data) {
        lv_obj_clean(header);
        if (!load_failed) {
            lv_label_set_text(summary, "Loading the shop's records from the server...");
        } else {
            lv_label_set_text(summary, "No records from the server: check the connection on the Server tab.");
        }
        for (lv_obj_t *button : actions) {
            if (button) {
                lv_obj_add_state(button, LV_STATE_DISABLED);
            }
        }
        return;
    }
    switch (tab) {
    case StockTab:
        show_stock(*data);
        break;
    case LowStockTab:
        show_low_stock(*data);
        break;
    case ProductsTab:
        show_products(*data);
        break;
    default:
        show_orders(*data);
        break;
    }
    lv_obj_update_layout(list);
    lv_obj_scroll_to_y(list, keep_scroll ? scroll : 0, LV_ANIM_OFF);
}

void on_tab(lv_event_t *)
{
    const uint32_t chosen = lv_buttonmatrix_get_selected_button(tabs);
    if (chosen < TabCount && chosen != tab) {
        tab = static_cast<Tab>(chosen);
        show_tab();
    }
}

lv_obj_t *form;

// Follows the API task: new data from the server, the outcome of a change, the connection status.
void on_status_timer(lv_timer_t *)
{
    if (!screen) {
        return;
    }
    if (api_result_version() != shown_result_version) {
        shown_result_version = api_result_version();
        // The outcome is in the terminal already (the API task logs it).
        char text[160];
        bool ok = true;
        api_result(text, sizeof(text), &ok);
        load_failed = !ok;
        if (!ok && !api_data() && tab != ServerTab && !form) {
            show_tab();  // the loading message becomes the problem
        }
    }
    // The shop page may have taken the data first: follow the version, not the take.
    api_take_data();
    if (api_data_version() != shown_data_version) {
        shown_data_version = api_data_version();
        // A form keeps the old rows under it; they are shown fresh when it closes.
        if (form) {
            data_waiting = true;
        } else {
            show_tab(true);
        }
    }
    if (tab == ServerTab && api_status_version() != shown_api_version) {
        show_server_status();
    }
    if (tab == ServerTab && api_log_version() != shown_log_version) {
        show_terminal();
    }
}

void on_close(lv_event_t *)
{
    eez_flow_set_screen(SCREEN_ID_SHOP_PAGE, LV_SCR_LOAD_ANIM_NONE, 0, 0);
    lv_timer_delete(status_timer);
    status_timer = nullptr;
    server_status = nullptr;
    terminal = nullptr;
    terminal_text = nullptr;
    lv_obj_delete_async(screen);
    screen = nullptr;
}

// --- Forms: over the whole screen, with a keyboard for the text fields ---

lv_obj_t *keyboard;
lv_obj_t *form_feedback;

void close_form()
{
    lv_obj_delete_async(form);
    form = nullptr;
    if (data_waiting) {
        data_waiting = false;
        lv_async_call([](void *) {
            if (screen) {
                show_tab(true);
            }
        }, nullptr);
    }
}

void on_form_cancel(lv_event_t *)
{
    close_form();
}

void on_field_focused(lv_event_t *event)
{
    lv_obj_t *field = static_cast<lv_obj_t *>(lv_event_get_target(event));
    lv_keyboard_set_textarea(keyboard, field);
    lv_keyboard_set_mode(keyboard, lv_event_get_user_data(event) ? LV_KEYBOARD_MODE_NUMBER
                                                                 : LV_KEYBOARD_MODE_TEXT_LOWER);
}

lv_obj_t *open_form(const char *title, const char *hint, lv_event_cb_t save)
{
    form = add_panel(screen, 0, 0, 1024, 600, Cream);
    lv_obj_add_flag(form, LV_OBJ_FLAG_CLICKABLE);  // nothing under it reacts
    add_label(form, title, Text, &lv_font_montserrat_28);
    lv_obj_set_pos(lv_obj_get_child(form, 0), 40, 20);
    lv_obj_t *hint_label = add_label(form, hint, Muted, &lv_font_montserrat_16);
    lv_obj_set_pos(hint_label, 42, 56);
    add_button(form, 688, 20, 130, 48, "Cancel", false, on_form_cancel);
    add_button(form, 830, 20, 154, 48, LV_SYMBOL_OK "  Save", true, save);
    form_feedback = add_label(form, "", Warning, &lv_font_montserrat_16);
    lv_obj_set_pos(form_feedback, 42, 300);

    keyboard = app_keyboard_create(form);
    return form;
}

void add_field_label(int32_t x, int32_t y, const char *text)
{
    lv_obj_t *label = add_label(form, text, Text, &lv_font_montserrat_16);
    lv_obj_set_pos(label, x, y);
}

lv_obj_t *add_field(int32_t x, int32_t y, int32_t width, const char *label, const char *text, bool numeric,
                    size_t max_length)
{
    add_field_label(x, y, label);
    lv_obj_t *field = lv_textarea_create(form);
    lv_obj_set_pos(field, x, y + 22);
    lv_obj_set_size(field, width, LV_SIZE_CONTENT);
    lv_textarea_set_one_line(field, true);
    lv_textarea_set_max_length(field, max_length);
    lv_obj_set_style_text_font(field, &lv_font_montserrat_20, LV_PART_MAIN);
    if (numeric) {
        lv_textarea_set_accepted_chars(field, "0123456789.,");
    }
    lv_textarea_set_text(field, text);
    lv_obj_add_event_cb(field, on_field_focused, LV_EVENT_FOCUSED, reinterpret_cast<void *>(numeric ? 1 : 0));
    return field;
}

lv_obj_t *add_dropdown(int32_t x, int32_t y, int32_t width, const char *label, const char *options)
{
    add_field_label(x, y, label);
    lv_obj_t *dropdown = lv_dropdown_create(form);
    lv_obj_set_pos(dropdown, x, y + 22);
    lv_obj_set_width(dropdown, width);
    lv_dropdown_set_options(dropdown, options);
    lv_obj_set_style_text_font(dropdown, &lv_font_montserrat_20, LV_PART_MAIN);
    return dropdown;
}

lv_obj_t *add_switch(int32_t x, int32_t y, const char *label, bool on)
{
    add_field_label(x, y, label);
    lv_obj_t *toggle = lv_switch_create(form);
    lv_obj_set_pos(toggle, x, y + 30);
    lv_obj_set_size(toggle, 76, 38);
    lv_obj_set_style_bg_color(toggle, Green, LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (on) {
        lv_obj_add_state(toggle, LV_STATE_CHECKED);
    }
    return toggle;
}

int32_t whole_number(lv_obj_t *field, bool *ok)
{
    const char *text = lv_textarea_get_text(field);
    char *end = nullptr;
    const long value = strtol(text, &end, 10);
    *ok = *text && end && *end == '\0' && value >= 0 && value <= 100000;
    return static_cast<int32_t>(value);
}

void finish_form(const char *message)
{
    show_message(message, true);
    close_form();
}

const char *const BusyText = "The server is still busy with the last change: try again in a moment.";

// --- Product form: add or edit ---

lv_obj_t *product_name;
lv_obj_t *product_category;
lv_obj_t *product_price;
lv_obj_t *product_cost;
lv_obj_t *product_reorder;
lv_obj_t *product_made_to_order;
lv_obj_t *product_active;
ApiProduct editing;  // id 0: a new one
char category_options[(ApiMaxCategories + ApiMaxProducts) * ApiCategorySize];

void on_product_save(lv_event_t *)
{
    ApiProduct product = editing;
    const char *name = lv_textarea_get_text(product_name);
    while (*name == ' ') {
        ++name;
    }
    bool reorder_ok = true;
    const int32_t reorder = whole_number(product_reorder, &reorder_ok);
    if (!*name) {
        lv_label_set_text(form_feedback, "Give the product a name.");
        return;
    }
    if (!craft_parse_money(lv_textarea_get_text(product_price), &product.price) ||
        !craft_parse_money(lv_textarea_get_text(product_cost), &product.unit_cost)) {
        lv_label_set_text(form_feedback, "Price and unit cost are amounts in Rand, such as 320 or 74.60.");
        return;
    }
    if (!reorder_ok) {
        lv_label_set_text(form_feedback, "The reorder level is a whole number, 0 or more.");
        return;
    }
    strlcpy(product.name, name, sizeof(product.name));
    for (size_t end = strlen(product.name); end > 0 && product.name[end - 1] == ' '; --end) {
        product.name[end - 1] = '\0';
    }
    lv_dropdown_get_selected_str(product_category, product.category, sizeof(product.category));
    product.reorder_level = reorder;
    product.made_to_order = lv_obj_has_state(product_made_to_order, LV_STATE_CHECKED);
    product.active = lv_obj_has_state(product_active, LV_STATE_CHECKED);

    if (!api_save_product(product)) {
        lv_label_set_text(form_feedback, BusyText);
        return;
    }
    char message[96];
    snprintf(message, sizeof(message), "%s %s...", product.id ? "Saving" : "Adding", product.name);
    finish_form(message);
}

// Adds a category to the options once.
void add_category_option(const char *category, uint32_t *count)
{
    if (!category[0]) {
        return;
    }
    const size_t length = strlen(category);
    for (const char *at = category_options; (at = strstr(at, category)) != nullptr; at += length) {
        if ((at == category_options || at[-1] == '\n') && (at[length] == '\n' || at[length] == '\0')) {
            return;
        }
    }
    if (*count) {
        strlcat(category_options, "\n", sizeof(category_options));
    }
    strlcat(category_options, category, sizeof(category_options));
    ++*count;
}

// --- Order: every line of one order, read-only apart from its status ---

lv_obj_t *order_feedback;

void on_order_detail_status(lv_event_t *event)
{
    lv_obj_t *dropdown = static_cast<lv_obj_t *>(lv_event_get_target(event));
    const auto order_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(lv_event_get_user_data(event)));
    const auto status = static_cast<ApiOrderStatus>(lv_dropdown_get_selected(dropdown));
    if (api_set_order_status(order_id, status)) {
        lv_label_set_text_fmt(order_feedback, "Saving %s on the server...",
                              ApiOrderStatusNames[static_cast<size_t>(status)]);
        lv_obj_set_style_text_color(order_feedback, Green, LV_PART_MAIN);
    } else {
        lv_label_set_text(order_feedback, BusyText);
        lv_obj_set_style_text_color(order_feedback, Warning, LV_PART_MAIN);
    }
}

const Column OrderLineColumns[] = {
    {12, 80, "ID", false}, {100, 470, "Product", false}, {580, 90, "Qty", true},
    {690, 110, "Price each", true}, {810, 120, "Subtotal", true},
};

void open_order(int32_t id)
{
    const ApiData *data = api_data();
    if (!data || form) {
        return;
    }
    const ApiOrder *found = nullptr;
    for (size_t i = 0; i < data->order_count; ++i) {
        if (data->orders[i].id == id) {
            found = &data->orders[i];
            break;
        }
    }
    if (!found) {
        return;
    }
    const ApiOrder &o = *found;

    form = add_panel(screen, 0, 0, 1024, 600, Cream);
    lv_obj_add_flag(form, LV_OBJ_FLAG_CLICKABLE);  // nothing under it reacts
    char text[96];
    snprintf(text, sizeof(text), "Order #%ld", static_cast<long>(o.id));
    lv_obj_set_pos(add_label(form, text, Text, &lv_font_montserrat_28), 40, 20);
    snprintf(text, sizeof(text), "%s  /  %s", o.customer[0] ? o.customer : "No name", o.date[0] ? o.date : "no date");
    lv_obj_set_pos(add_label(form, text, Muted, &lv_font_montserrat_16), 42, 56);
    add_button(form, 830, 20, 154, 48, "Close", true, on_form_cancel);

    lv_obj_set_pos(add_label(form, "Status", Text, &lv_font_montserrat_16), 520, 34);
    lv_obj_t *status = lv_dropdown_create(form);
    lv_dropdown_set_options(status, StatusOptions);
    lv_dropdown_set_selected(status, static_cast<uint32_t>(o.status));
    lv_obj_set_pos(status, 580, 22);
    lv_obj_set_size(status, 200, 44);
    lv_obj_set_style_text_font(status, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_add_event_cb(status, on_order_detail_status, LV_EVENT_VALUE_CHANGED,
                        reinterpret_cast<void *>(static_cast<intptr_t>(o.id)));

    lv_obj_t *lines_header = add_panel(form, ListX, 92, ListWidth, 28, Cream);
    for (const Column &column : OrderLineColumns) {
        add_cell(lines_header, column.x, column.width, column.title, column.right, Muted);
    }
    lv_obj_t *lines = add_panel(form, ListX, 124, ListWidth, 380, Cream);
    lv_obj_add_flag(lines, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(lines, LV_DIR_VER);
    for (size_t m = 0; m < o.item_count; ++m) {
        const ApiOrderItem &item = data->items[o.first_item + m];
        const ApiProduct *product = api_find_product(item.product_id);
        lv_obj_t *row = add_panel(lines, 0, static_cast<int32_t>(m) * RowStep, ListWidth, RowHeight,
                                  m % 2 ? RowAlt : RowColor);
        lv_obj_set_style_radius(row, 10, LV_PART_MAIN);
        add_cell(row, 12, 80, product_id(item.product_id, text, sizeof(text)), false, Muted);
        add_cell(row, 100, 470, item.name[0] ? item.name : product ? product->name : "?");
        add_cell(row, 580, 90, number(item.quantity, text, sizeof(text)), true);
        craft_format_money(item.price, text, sizeof(text));
        add_cell(row, 690, 110, text, true, Muted);
        craft_format_money(item.quantity * item.price, text, sizeof(text));
        add_cell(row, 810, 120, text, true);
    }
    if (!o.item_count) {
        lv_obj_set_pos(add_label(lines, "This order has no products.", Muted, &lv_font_montserrat_16), 12, 12);
    }

    char money[24];
    craft_format_money(order_total(*data, o), money, sizeof(money));
    snprintf(text, sizeof(text), "Total  %s", money);
    lv_obj_t *total = add_label(form, text, Text, &lv_font_montserrat_24);
    lv_obj_set_width(total, 300);
    lv_obj_set_style_text_align(total, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_pos(total, ListX + ListWidth - 12 - 300, 524);
    snprintf(text, sizeof(text), "%u line(s)", static_cast<unsigned>(o.item_count));
    lv_obj_set_pos(add_label(form, text, Muted, &lv_font_montserrat_16), ListX + 12, 530);
    order_feedback = add_label(form, "", Green, &lv_font_montserrat_16);
    lv_obj_set_pos(order_feedback, ListX + 140, 530);
}

void open_product_form(int32_t id)
{
    const ApiData *data = api_data();
    if (!data || form) {
        return;
    }
    editing = ApiProduct{};
    editing.active = true;
    if (id) {
        const ApiProduct *found = api_find_product(id);
        if (!found) {
            return;
        }
        editing = *found;
    }
    char title[48];
    snprintf(title, sizeof(title), id ? "Edit #%ld" : "New product", static_cast<long>(id));
    open_form(title,
              id ? "Stock is changed with New stock and Adjust on the Stock tab. Inactive: not in the shop."
                 : "It starts without stock and without a photo.",
              on_product_save);

    product_name = add_field(40, 84, 560, "Name", editing.name, false, ApiNameSize - 1);
    lv_textarea_set_placeholder_text(product_name, "For example: Beaded bracelet");

    // The server's categories, then those the products use (the product's own among them).
    category_options[0] = '\0';
    uint32_t count = 0;
    for (size_t c = 0; c < data->category_count; ++c) {
        add_category_option(data->categories[c], &count);
    }
    for (size_t p = 0; p < data->product_count; ++p) {
        add_category_option(data->products[p].category, &count);
    }
    if (!count) {
        add_category_option("Other", &count);
    }
    product_category = add_dropdown(620, 84, 364, "Category", category_options);
    if (editing.category[0]) {
        const int32_t index = lv_dropdown_get_option_index(product_category, editing.category);
        lv_dropdown_set_selected(product_category, index >= 0 ? static_cast<uint32_t>(index) : 0);
    }

    char amount[16] = "";
    if (id) {
        craft_format_amount(editing.price, amount, sizeof(amount));
    }
    product_price = add_field(40, 180, 160, "Price (R)", amount, true, 10);
    if (id) {
        craft_format_amount(editing.unit_cost, amount, sizeof(amount));
    }
    product_cost = add_field(220, 180, 160, "Unit cost (R)", amount, true, 10);
    if (id) {
        snprintf(amount, sizeof(amount), "%ld", static_cast<long>(editing.reorder_level));
    }
    product_reorder = add_field(400, 180, 160, "Reorder level", amount, true, 6);
    lv_textarea_set_accepted_chars(product_reorder, "0123456789");
    product_made_to_order = add_switch(620, 180, "Made to order", editing.made_to_order);
    product_active = add_switch(820, 180, "Active", editing.active);

    lv_obj_add_state(product_name, LV_STATE_FOCUSED);
    lv_keyboard_set_textarea(keyboard, product_name);
}

void on_add_product(lv_event_t *)
{
    open_product_form(0);
}

// --- Stock forms ---

// The stocked, active products a stock form can choose (their ids), in dropdown order.
int32_t choosable[ApiMaxProducts];
size_t choosable_count = 0;
char product_options[OptionsSize];
lv_obj_t *stock_product;
lv_obj_t *stock_amount;
lv_obj_t *stock_reason;  // only in Adjust
lv_obj_t *stock_amount_label;
lv_obj_t *stock_preview;

void fill_product_options(const ApiData &data)
{
    choosable_count = 0;
    product_options[0] = '\0';
    for (size_t i = 0; i < data.product_count; ++i) {
        const ApiProduct &p = data.products[i];
        if (p.active && !p.made_to_order) {
            char option[OptionSize];
            snprintf(option, sizeof(option), "%s#%ld  %s", choosable_count ? "\n" : "", static_cast<long>(p.id),
                     p.name);
            strlcat(product_options, option, sizeof(product_options));
            choosable[choosable_count++] = p.id;
        }
    }
}

int32_t chosen_product()
{
    const uint32_t chosen = lv_dropdown_get_selected(stock_product);
    return chosen < choosable_count ? choosable[chosen] : 0;
}

// The stock line in the form: what is on hand now, and what it will be.
void show_stock_preview(lv_event_t * = nullptr)
{
    const ApiProduct *p = api_find_product(chosen_product());
    if (!p) {
        lv_label_set_text(stock_preview, "");
        return;
    }
    bool ok = true;
    const int32_t amount = whole_number(stock_amount, &ok);
    int32_t after = p->stock;
    if (ok) {
        if (!stock_reason) {
            after = p->stock + amount;  // new stock
        } else {
            after = lv_buttonmatrix_get_selected_button(stock_reason) == 0 ? p->stock - amount : amount;
        }
    }
    if (ok && after != p->stock) {
        lv_label_set_text_fmt(stock_preview, "On hand: %ld  " LV_SYMBOL_RIGHT "  %ld", static_cast<long>(p->stock),
                              static_cast<long>(after));
    } else {
        lv_label_set_text_fmt(stock_preview, "On hand: %ld", static_cast<long>(p->stock));
    }
}

lv_obj_t *add_preview(int32_t x, int32_t y)
{
    lv_obj_t *label = add_label(form, "", Text, &lv_font_montserrat_24);
    lv_obj_set_pos(label, x, y);
    return label;
}

bool open_stock_form(const char *title, const char *hint, lv_event_cb_t save)
{
    const ApiData *data = api_data();
    if (!data || form) {
        return false;
    }
    fill_product_options(*data);
    if (!choosable_count) {
        show_message("There are no active products that are kept in stock.", false);
        return false;
    }
    open_form(title, hint, save);
    stock_product = add_dropdown(40, 84, 560, "Product", product_options);
    lv_obj_add_event_cb(stock_product, show_stock_preview, LV_EVENT_VALUE_CHANGED, nullptr);
    stock_reason = nullptr;
    return true;
}

void on_new_stock_save(lv_event_t *)
{
    const ApiProduct *p = api_find_product(chosen_product());
    bool ok = true;
    const int32_t quantity = whole_number(stock_amount, &ok);
    if (!p || !ok || quantity == 0) {
        lv_label_set_text(form_feedback, "Fill in how many were made: a whole number, 1 or more.");
        return;
    }
    if (!api_add_stock(p->id, quantity)) {
        lv_label_set_text(form_feedback, BusyText);
        return;
    }
    char message[128];
    snprintf(message, sizeof(message), "Adding %ld x %s...", static_cast<long>(quantity), p->name);
    finish_form(message);
}

void on_new_stock(lv_event_t *)
{
    if (!open_stock_form("New stock", "Products that were made and brought in: added to the stock on hand.",
                         on_new_stock_save)) {
        return;
    }
    stock_amount = add_field(620, 84, 160, "Quantity", "", true, 6);
    lv_textarea_set_accepted_chars(stock_amount, "0123456789");
    lv_obj_add_event_cb(stock_amount, show_stock_preview, LV_EVENT_VALUE_CHANGED, nullptr);
    stock_preview = add_preview(620, 210);
    show_stock_preview();
    lv_obj_add_state(stock_amount, LV_STATE_FOCUSED);
    lv_keyboard_set_textarea(keyboard, stock_amount);
    lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_NUMBER);
}

const char *const ReasonButtons[] = {"Damaged", "Stock count", ""};

void on_reason(lv_event_t *)
{
    lv_label_set_text(stock_amount_label, lv_buttonmatrix_get_selected_button(stock_reason) == 0
                                              ? "Units damaged"
                                              : "Counted on hand");
    show_stock_preview();
}

void on_adjust_save(lv_event_t *)
{
    const ApiProduct *p = api_find_product(chosen_product());
    bool ok = true;
    const int32_t amount = whole_number(stock_amount, &ok);
    const bool damaged = lv_buttonmatrix_get_selected_button(stock_reason) == 0;
    if (!p || !ok || (damaged && amount == 0)) {
        lv_label_set_text(form_feedback, damaged ? "Fill in how many are damaged: a whole number, 1 or more."
                                                 : "Fill in how many were counted: a whole number, 0 or more.");
        return;
    }
    if (damaged && amount > p->stock) {
        lv_label_set_text_fmt(form_feedback, "There are only %ld on hand.", static_cast<long>(p->stock));
        return;
    }
    if (!damaged && amount == p->stock) {
        lv_label_set_text(form_feedback, "The count is the same as the stock on hand: nothing to change.");
        return;
    }
    if (!(damaged ? api_add_stock(p->id, -amount) : api_set_stock(p->id, amount))) {
        lv_label_set_text(form_feedback, BusyText);
        return;
    }
    char message[128];
    snprintf(message, sizeof(message), "%s: saving the %s...", p->name, damaged ? "damaged units" : "count");
    finish_form(message);
}

void on_adjust(lv_event_t *)
{
    if (!open_stock_form("Adjust stock", "Take damaged units off, or set the stock to what was counted.",
                         on_adjust_save)) {
        return;
    }
    add_field_label(620, 84, "Reason");
    stock_reason = lv_buttonmatrix_create(form);
    lv_buttonmatrix_set_map(stock_reason, ReasonButtons);
    lv_buttonmatrix_set_button_ctrl_all(stock_reason, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    lv_buttonmatrix_set_one_checked(stock_reason, true);
    lv_buttonmatrix_set_button_ctrl(stock_reason, 0, LV_BUTTONMATRIX_CTRL_CHECKED);
    lv_buttonmatrix_set_selected_button(stock_reason, 0);
    lv_obj_set_pos(stock_reason, 612, 102);
    lv_obj_set_size(stock_reason, 380, 60);
    lv_obj_set_style_bg_opa(stock_reason, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(stock_reason, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(stock_reason, &lv_font_montserrat_20, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(stock_reason, Green, LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_set_style_text_color(stock_reason, Cream, LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_add_event_cb(stock_reason, on_reason, LV_EVENT_VALUE_CHANGED, nullptr);

    stock_amount = add_field(40, 180, 200, "Units damaged", "", true, 6);
    stock_amount_label = lv_obj_get_child(form, static_cast<int32_t>(lv_obj_get_index(stock_amount)) - 1);
    lv_textarea_set_accepted_chars(stock_amount, "0123456789");
    lv_obj_add_event_cb(stock_amount, show_stock_preview, LV_EVENT_VALUE_CHANGED, nullptr);
    stock_preview = add_preview(270, 210);
    show_stock_preview();
    lv_obj_add_state(stock_amount, LV_STATE_FOCUSED);
    lv_keyboard_set_textarea(keyboard, stock_amount);
    lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_NUMBER);
}

// --- Server form ---

lv_obj_t *server_url;
lv_obj_t *server_email;
lv_obj_t *server_password;

void on_server_save(lv_event_t *)
{
    ApiSettings settings{};
    strlcpy(settings.url, lv_textarea_get_text(server_url), sizeof(settings.url));
    strlcpy(settings.email, lv_textarea_get_text(server_email), sizeof(settings.email));
    strlcpy(settings.password, lv_textarea_get_text(server_password), sizeof(settings.password));
    if (strncmp(settings.url, "http://", 7) != 0) {
        lv_label_set_text(form_feedback, "The address starts with http://, such as http://192.168.1.10:8000");
        return;
    }
    if (!strchr(settings.email, '@')) {
        lv_label_set_text(form_feedback, "Fill in the email address of the login (the @ is under the 1# key).");
        return;
    }
    // An empty password keeps the saved one, but only for the same server and login: the saved
    // password is never sent to an address or account it was not typed for.
    if (!settings.password[0]) {
        ApiSettings current{};
        api_settings(&current);
        if (!api_has_password() || strcmp(current.url, settings.url) != 0 ||
            strcmp(current.email, settings.email) != 0) {
            lv_label_set_text(form_feedback, "Type the password (needed for a new address or email).");
            return;
        }
    }
    if (!api_save_and_test(settings)) {
        lv_label_set_text(form_feedback, "Unable to start the connection test.");
        return;
    }
    finish_form("Saved: testing the connection...");
    lv_async_call([](void *) {
        if (screen && tab == ServerTab) {
            show_tab();  // the new address and email
        }
    }, nullptr);
}

void on_server_edit(lv_event_t *)
{
    if (form) {
        return;
    }
    ApiSettings settings{};
    api_settings(&settings);
    open_form("Shop server", "The shop's web API (FastAPI) and its login. Save tests the connection at once.",
              on_server_save);
    server_url = add_field(40, 84, 560, "Server address", settings.url, false, ApiUrlSize - 1);
    server_email = add_field(620, 84, 364, "Email", settings.email, false, ApiEmailSize - 1);
    lv_textarea_set_placeholder_text(server_email, "name@example.com");
    // Never filled in: the saved password does not go back to the screen.
    server_password = add_field(40, 180, 560, "Password", "", false, ApiPasswordSize - 1);
    lv_textarea_set_password_mode(server_password, true);
    if (api_has_password()) {
        lv_textarea_set_placeholder_text(server_password, "Saved: leave empty to keep it");
    }
    lv_obj_add_state(server_url, LV_STATE_FOCUSED);
    lv_keyboard_set_textarea(keyboard, server_url);
}
}

void shop_dashboard_open()
{
    if (screen) {
        return;
    }
    screen = lv_obj_create(nullptr);
    lv_obj_set_size(screen, 1024, 600);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(screen, Cream, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
    actions[0] = actions[1] = nullptr;
    form = nullptr;
    data_waiting = false;
    load_failed = false;

    lv_obj_t *title = add_label(screen, "Shop dashboard", Text, &lv_font_montserrat_28);
    lv_obj_set_pos(title, 40, 20);
    summary = add_label(screen, "", Muted, &lv_font_montserrat_16);
    lv_obj_set_pos(summary, 42, 58);
    add_button(screen, 864, 20, 120, 48, "Close", false, on_close);

    tabs = lv_buttonmatrix_create(screen);
    lv_buttonmatrix_set_map(tabs, TabButtons);
    lv_buttonmatrix_set_button_ctrl_all(tabs, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    lv_buttonmatrix_set_one_checked(tabs, true);
    lv_buttonmatrix_set_button_ctrl(tabs, tab, LV_BUTTONMATRIX_CTRL_CHECKED);
    lv_buttonmatrix_set_selected_button(tabs, tab);
    lv_obj_set_pos(tabs, 32, 82);
    lv_obj_set_size(tabs, 624, 60);
    lv_obj_set_style_bg_opa(tabs, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(tabs, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(tabs, &lv_font_montserrat_20, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(tabs, Green, LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_set_style_text_color(tabs, Cream, LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_add_event_cb(tabs, on_tab, LV_EVENT_VALUE_CHANGED, nullptr);

    header = add_panel(screen, ListX, 146, ListWidth, 26, Cream);
    list = lv_obj_create(screen);
    lv_obj_set_pos(list, ListX, 176);
    lv_obj_set_size(list, ListWidth, 600 - 176 - 8);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_style_bg_opa(list, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(list, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(list, 8, LV_PART_MAIN);

    // What the server had last is shown at once; fresh data follows.
    api_take_data();
    shown_data_version = api_data_version();
    shown_result_version = api_result_version();
    api_reload();
    status_timer = lv_timer_create(on_status_timer, 500, nullptr);
    show_tab();
    lv_screen_load(screen);
}
