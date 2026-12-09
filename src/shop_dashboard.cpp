#include "shop_dashboard.h"

#include "eez-flow.h"
#include "screens.h"
#include "shop_catalog.h"
#include "shop_service.h"

#include <lvgl.h>

#include <cstring>

// The screen exists only while it is open, so it takes no memory the rest of the time.
// Every product has a row with its price and Delete. Add product makes a new product without
// pictures. Changes are made on a copy and only saved with Save, which rewrites items.csv and
// deletes the pictures of deleted products.
namespace
{
const lv_color_t Green = lv_color_hex(0x2F6B45);
const lv_color_t Cream = lv_color_hex(0xFAF7EF);
const lv_color_t CardColor = lv_color_hex(0xF0EADC);
const lv_color_t Text = lv_color_hex(0x18352A);
const lv_color_t Muted = lv_color_hex(0x5E6F66);
const lv_color_t Pill = lv_color_hex(0xF4C95D);
const lv_color_t Warning = lv_color_hex(0xB0202A);

constexpr int32_t SmallStep = 1;
constexpr int32_t LargeStep = 5;  // while + or - is held down
constexpr int32_t RowStep = 72;
constexpr int32_t NewPrice = 20;

const char *const PlaceButtons[] = {"Head", "Neck", "Back", "Top", "Scarf", "Feet", ""};

struct Entry {
    ShopItemInfo info;  // id 0: added here, not saved yet
    bool deleted;
};

struct Row {
    lv_obj_t *row;
    lv_obj_t *name;
    lv_obj_t *state;
    lv_obj_t *price;
    lv_obj_t *action_label;
};

lv_obj_t *screen;
lv_obj_t *summary;
lv_obj_t *feedback;
lv_obj_t *list;
lv_obj_t *add_button_obj;
Entry entries[ShopMaxItems];
Row rows[ShopMaxItems];
size_t entry_count = 0;

// The Add product form, over the whole screen.
lv_obj_t *form;
lv_obj_t *form_name;
lv_obj_t *form_places;
lv_obj_t *form_price;
lv_obj_t *form_feedback;
int32_t form_price_value = NewPrice;

size_t kept_count()
{
    size_t kept = 0;
    for (size_t i = 0; i < entry_count; ++i) {
        kept += entries[i].deleted ? 0 : 1;
    }
    return kept;
}

void show_summary()
{
    const size_t kept = kept_count();
    lv_label_set_text_fmt(summary, "%u product(s) in the shop, at most %u. Hold + or - to change a price faster.",
                          static_cast<unsigned>(kept), static_cast<unsigned>(ShopMaxItems));
    if (kept >= ShopMaxItems || !shop_items_loaded()) {
        lv_obj_add_state(add_button_obj, LV_STATE_DISABLED);
    } else {
        lv_obj_remove_state(add_button_obj, LV_STATE_DISABLED);
    }
}

int32_t clamp_price(int32_t price)
{
    return price < 0 ? 0 : (price > ShopMaxPrice ? ShopMaxPrice : price);
}

int32_t step_of(lv_event_t *event)
{
    return lv_event_get_code(event) == LV_EVENT_LONG_PRESSED_REPEAT ? LargeStep : SmallStep;
}

void show_price(size_t index)
{
    lv_label_set_text_fmt(rows[index].price, "%d", static_cast<int>(entries[index].info.price));
}

// A product to be deleted is greyed out, with Undo instead of Delete.
void show_state(size_t index)
{
    const Row &row = rows[index];
    const Entry &entry = entries[index];
    lv_obj_set_style_bg_color(row.row, entry.deleted ? Cream : CardColor, LV_PART_MAIN);
    lv_obj_set_style_border_width(row.row, entry.deleted ? 2 : 0, LV_PART_MAIN);
    lv_obj_set_style_text_color(row.name, entry.deleted ? Muted : Text, LV_PART_MAIN);
    lv_label_set_text(row.state, entry.deleted ? "Deleted, with its pictures, on Save"
                                               : (entry.info.id == 0 ? "New, no pictures" : ""));
    lv_obj_set_style_text_color(row.state, entry.deleted ? Warning : Muted, LV_PART_MAIN);
    lv_label_set_text(row.action_label, entry.deleted ? LV_SYMBOL_REFRESH "  Undo" : LV_SYMBOL_TRASH "  Delete");
    lv_obj_set_style_text_color(row.action_label, entry.deleted ? Green : Warning, LV_PART_MAIN);
    lv_obj_set_style_border_color(lv_obj_get_parent(row.action_label), entry.deleted ? Green : Warning, LV_PART_MAIN);
}

// User data: index * 2 + 1 for +, index * 2 for -.
void on_step(lv_event_t *event)
{
    const uintptr_t data = reinterpret_cast<uintptr_t>(lv_event_get_user_data(event));
    const size_t index = data / 2;
    const int32_t step = step_of(event);
    entries[index].info.price =
        static_cast<int16_t>(clamp_price(entries[index].info.price + (data % 2 ? step : -step)));
    show_price(index);
}

void rebuild_rows();

// The rows are rebuilt after the click that asked for it, which comes from a button in a row.
void rebuild_rows_later()
{
    lv_async_call([](void *) {
        if (screen) {
            rebuild_rows();
        }
    }, nullptr);
}

void on_delete(lv_event_t *event)
{
    const size_t index = reinterpret_cast<uintptr_t>(lv_event_get_user_data(event));
    if (entries[index].info.id == 0) {
        // Never saved: it simply goes.
        memmove(&entries[index], &entries[index + 1], sizeof(Entry) * (entry_count - index - 1));
        --entry_count;
        rebuild_rows_later();
    } else {
        // Undo is only offered while there is room for the product again.
        if (entries[index].deleted && kept_count() >= ShopMaxItems) {
            return;
        }
        entries[index].deleted = !entries[index].deleted;
        show_state(index);
    }
    show_summary();
}

void close_dashboard()
{
    eez_flow_set_screen(SCREEN_ID_SHOP_PAGE, LV_SCR_LOAD_ANIM_NONE, 0, 0);
    lv_obj_delete_async(screen);
    screen = nullptr;
}

void on_save(lv_event_t *)
{
    ShopItemInfo kept[ShopMaxItems];
    size_t count = 0;
    for (size_t i = 0; i < entry_count; ++i) {
        if (!entries[i].deleted) {
            kept[count++] = entries[i].info;
        }
    }
    if (!shop_replace_items(kept, count)) {
        lv_label_set_text(feedback, "Could not save: the product list on the storage could not be written.");
        return;
    }
    close_dashboard();
}

void on_cancel(lv_event_t *)
{
    close_dashboard();
}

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

lv_obj_t *add_pill(lv_obj_t *parent, int32_t x, int32_t y)
{
    lv_obj_t *pill = lv_obj_create(parent);
    lv_obj_set_pos(pill, x, y);
    lv_obj_set_size(pill, 80, 40);
    lv_obj_remove_flag(pill, static_cast<lv_obj_flag_t>(LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE));
    lv_obj_set_style_bg_color(pill, Pill, LV_PART_MAIN);
    lv_obj_set_style_border_width(pill, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(pill, 12, LV_PART_MAIN);
    lv_obj_set_style_pad_all(pill, 0, LV_PART_MAIN);
    lv_obj_t *label = add_label(pill, "", Text, &lv_font_montserrat_24);
    lv_obj_center(label);
    return label;
}

void add_steppers(lv_obj_t *parent, int32_t x, int32_t y, lv_event_cb_t callback, uintptr_t minus_data,
                  uintptr_t plus_data)
{
    lv_obj_t *minus = add_button(parent, x, y, 56, 48, LV_SYMBOL_MINUS, false, nullptr);
    lv_obj_t *plus = add_button(parent, x + 152, y, 56, 48, LV_SYMBOL_PLUS, false, nullptr);
    for (lv_obj_t *button : {minus, plus}) {
        void *data = reinterpret_cast<void *>(button == plus ? plus_data : minus_data);
        lv_obj_add_event_cb(button, callback, LV_EVENT_SHORT_CLICKED, data);
        lv_obj_add_event_cb(button, callback, LV_EVENT_LONG_PRESSED_REPEAT, data);
    }
}

// One product: its name on the left, then - price +, then Delete or Undo.
void add_row(size_t index)
{
    Row &row = rows[index];
    row.row = lv_obj_create(list);
    lv_obj_set_pos(row.row, 0, static_cast<int32_t>(index) * RowStep);
    lv_obj_set_size(row.row, 928, 64);
    lv_obj_remove_flag(row.row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_border_color(row.row, CardColor, LV_PART_MAIN);
    lv_obj_set_style_radius(row.row, 16, LV_PART_MAIN);
    lv_obj_set_style_pad_all(row.row, 0, LV_PART_MAIN);

    row.name = add_label(row.row, entries[index].info.name, Text, &lv_font_montserrat_24);
    lv_obj_align(row.name, LV_ALIGN_LEFT_MID, 20, 0);
    row.state = add_label(row.row, "", Muted, &lv_font_montserrat_16);
    lv_obj_align(row.state, LV_ALIGN_LEFT_MID, 300, 0);

    add_steppers(row.row, 548, 8, on_step, index * 2, index * 2 + 1);
    row.price = add_pill(row.row, 612, 12);

    lv_obj_t *action = add_button(row.row, 776, 8, 140, 48, "", false, on_delete, reinterpret_cast<void *>(index));
    row.action_label = lv_obj_get_child(action, 0);

    show_price(index);
    show_state(index);
}

void rebuild_rows()
{
    lv_obj_clean(list);
    for (size_t i = 0; i < entry_count; ++i) {
        add_row(i);
    }
}

// --- Add product form ---

void show_form_price()
{
    lv_label_set_text_fmt(form_price, "%d", static_cast<int>(form_price_value));
}

void on_form_step(lv_event_t *event)
{
    const int32_t step = step_of(event);
    form_price_value = clamp_price(form_price_value + (lv_event_get_user_data(event) ? step : -step));
    show_form_price();
}

// Commas would break the line in items.csv.
void on_name_insert(lv_event_t *event)
{
    const char *text = static_cast<const char *>(lv_event_get_param(event));
    if (text && std::strchr(text, ',')) {
        lv_textarea_set_insert_replace(form_name, "");
    }
}

// Called from the form's own buttons, so the form goes once their click is over.
void close_form()
{
    lv_obj_delete_async(form);
    form = nullptr;
}

void on_form_cancel(lv_event_t *)
{
    close_form();
}

void on_form_add(lv_event_t *)
{
    const char *name = lv_textarea_get_text(form_name);
    while (*name == ' ') {
        ++name;
    }
    const uint32_t place = lv_buttonmatrix_get_selected_button(form_places);
    if (!*name) {
        lv_label_set_text(form_feedback, "Give the product a name.");
        return;
    }
    if (place == LV_BUTTONMATRIX_BUTTON_NONE || place >= ShopPlaceCount) {
        lv_label_set_text(form_feedback, "Choose where the product is worn.");
        return;
    }
    if (entry_count >= ShopMaxItems) {
        // Only products still to be deleted take the room: they go when this one is saved.
        size_t i = 0;
        while (i < entry_count && !entries[i].deleted) {
            ++i;
        }
        if (i == entry_count) {
            return;
        }
        memmove(&entries[i], &entries[i + 1], sizeof(Entry) * (entry_count - i - 1));
        --entry_count;
        // Its deletion happens on Save all the same: it is simply not in the saved list.
    }
    Entry &entry = entries[entry_count++];
    entry = Entry{};
    strlcpy(entry.info.name, name, sizeof(entry.info.name));
    // Trailing spaces would show in the shop.
    for (size_t end = strlen(entry.info.name); end > 0 && entry.info.name[end - 1] == ' '; --end) {
        entry.info.name[end - 1] = '\0';
    }
    entry.info.place = static_cast<ShopPlace>(place);
    entry.info.price = static_cast<int16_t>(form_price_value);
    close_form();
    lv_async_call([](void *) {
        if (screen) {
            rebuild_rows();
            lv_obj_scroll_to_y(list, LV_COORD_MAX, LV_ANIM_ON);
        }
    }, nullptr);
    show_summary();
}

void on_add_product(lv_event_t *)
{
    form = lv_obj_create(screen);
    lv_obj_set_pos(form, 0, 0);
    lv_obj_set_size(form, 1024, 600);
    lv_obj_remove_flag(form, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(form, Cream, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(form, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(form, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(form, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(form, 0, LV_PART_MAIN);

    lv_obj_t *title = add_label(form, "New product", Text, &lv_font_montserrat_28);
    lv_obj_set_pos(title, 48, 26);
    lv_obj_t *hint = add_label(form, "It has no pictures: the shop shows its name on its card.", Muted,
                               &lv_font_montserrat_16);
    lv_obj_set_pos(hint, 50, 66);
    add_button(form, 686, 24, 120, 48, "Cancel", false, on_form_cancel);
    add_button(form, 822, 24, 154, 48, LV_SYMBOL_PLUS "  Add", true, on_form_add);

    lv_obj_t *name_label = add_label(form, "Name", Text, &lv_font_montserrat_20);
    lv_obj_set_pos(name_label, 48, 100);
    form_name = lv_textarea_create(form);
    lv_obj_set_pos(form_name, 48, 128);
    lv_obj_set_size(form_name, 600, LV_SIZE_CONTENT);
    lv_textarea_set_one_line(form_name, true);
    lv_textarea_set_max_length(form_name, ShopNameSize - 1);
    lv_textarea_set_placeholder_text(form_name, "For example: Rain coat");
    lv_obj_set_style_text_font(form_name, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_add_state(form_name, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(form_name, on_name_insert, LV_EVENT_INSERT, nullptr);

    lv_obj_t *price_label = add_label(form, "Price", Text, &lv_font_montserrat_20);
    lv_obj_set_pos(price_label, 712, 100);
    form_price_value = NewPrice;
    add_steppers(form, 712, 124, on_form_step, 0, 1);
    form_price = add_pill(form, 776, 128);
    show_form_price();

    lv_obj_t *place_label = add_label(form, "Worn on (it takes off what is worn there)", Text, &lv_font_montserrat_20);
    lv_obj_set_pos(place_label, 48, 196);
    form_places = lv_buttonmatrix_create(form);
    lv_buttonmatrix_set_map(form_places, PlaceButtons);
    lv_buttonmatrix_set_button_ctrl_all(form_places, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    lv_buttonmatrix_set_one_checked(form_places, true);
    lv_obj_set_pos(form_places, 40, 220);
    lv_obj_set_size(form_places, 944, 64);
    lv_obj_set_style_bg_opa(form_places, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(form_places, 0, LV_PART_MAIN);
    lv_obj_set_style_text_font(form_places, &lv_font_montserrat_20, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(form_places, Green, LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_set_style_text_color(form_places, Cream, LV_PART_ITEMS | LV_STATE_CHECKED);

    form_feedback = add_label(form, "", Warning, &lv_font_montserrat_16);
    lv_obj_set_pos(form_feedback, 50, 296);

    lv_obj_t *keyboard = lv_keyboard_create(form);
    lv_obj_set_size(keyboard, 1024, 270);
    lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_keyboard_set_textarea(keyboard, form_name);
}
}

void shop_dashboard_open()
{
    if (screen) {
        return;
    }
    size_t count = 0;
    const ShopItemInfo *items = shop_items(&count);
    entry_count = count;
    for (size_t i = 0; i < count; ++i) {
        entries[i] = {items[i], false};
    }

    screen = lv_obj_create(nullptr);
    lv_obj_set_size(screen, 1024, 600);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(screen, Cream, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);

    lv_obj_t *title = add_label(screen, "Shop dashboard", Text, &lv_font_montserrat_28);
    lv_obj_set_pos(title, 48, 26);
    summary = add_label(screen, "", Muted, &lv_font_montserrat_16);
    lv_obj_set_pos(summary, 50, 66);

    add_button_obj = add_button(screen, 470, 24, 200, 48, LV_SYMBOL_PLUS "  Add product", false, on_add_product);
    lv_obj_t *cancel = add_button(screen, 686, 24, 120, 48, "Cancel", false, on_cancel);
    lv_obj_t *save = add_button(screen, 822, 24, 154, 48, LV_SYMBOL_OK "  Save", true, on_save);
    (void)cancel;

    feedback = add_label(screen, "", Warning, &lv_font_montserrat_16);
    lv_obj_set_pos(feedback, 50, 88);
    if (!shop_items_loaded()) {
        lv_label_set_text(feedback, "The product list is still loading from the storage: try again in a moment.");
        lv_obj_add_state(save, LV_STATE_DISABLED);
    }

    // One product to a row, in the order of the shop; scrolls when they do not all fit.
    list = lv_obj_create(screen);
    lv_obj_set_pos(list, 48, 112);
    lv_obj_set_size(list, 940, 476);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_style_bg_opa(list, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(list, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(list, 12, LV_PART_MAIN);
    rebuild_rows();
    show_summary();

    lv_screen_load(screen);
}
