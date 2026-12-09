#include "shop_service.h"

#include "craft_store.h"
#include "eez-flow.h"
#include "screen_backgrounds.h"
#include "screens.h"
#include "vars.h"

#include <lvgl.h>

#include <cstdio>

// The shop page is the craft shop's catalogue: every active product with its photo, name, price in
// Rand and whether it can be had. Tapping a card opens the product popup; nothing is bought here.
// The cards are built in the page's shop_grid container, in the order of products.csv, and built
// again when the shop dashboard changes the products or their stock.
namespace
{
const lv_color_t CardColor = lv_color_hex(0xFEFDF8);
const lv_color_t CardPressed = lv_color_hex(0xECE8DC);
const lv_color_t CardBorder = lv_color_hex(0xDCDCD4);
const lv_color_t PhotoBack = lv_color_hex(0xF0EADC);
const lv_color_t PillColor = lv_color_hex(0xF4C95D);
const lv_color_t Text = lv_color_hex(0x18352A);
const lv_color_t Muted = lv_color_hex(0x5E6F66);
const lv_color_t Light = lv_color_hex(0xFFFDF7);
const lv_color_t SoldOut = lv_color_hex(0xB0202A);
const lv_color_t FewLeft = lv_color_hex(0xC77B12);
const lv_color_t ToOrder = lv_color_hex(0x2F6B45);

// Five cards to a row across the grid (928 wide).
constexpr int32_t CardWidth = 176;
constexpr int32_t CardHeight = 196;
constexpr int32_t CardStepX = 186;
constexpr int32_t CardStepY = 206;
constexpr int32_t Columns = 5;
constexpr int32_t PhotoWidth = 77;
constexpr int32_t PhotoHeight = 96;

// The product popup (overlay-product.jpg, 564 x 564 at 230, 18): the photo's frame spans x 294 to
// 730, "Availability" and "Price" are baked in at y 428, with their values under them.
constexpr int32_t PopupLeft = 294;
constexpr int32_t PopupWidth = 436;

struct Card {
    size_t product;
    lv_obj_t *photo;
    lv_obj_t *no_photo;
};
Card cards[CraftMaxProducts];
size_t card_count = 0;

lv_obj_t *popup_no_photo;
lv_obj_t *popup_name;
lv_obj_t *popup_category;
lv_obj_t *popup_availability;
lv_obj_t *popup_price;
size_t selected = SIZE_MAX;  // the product in the popup

uint32_t shown_files = UINT32_MAX;
uint32_t shown_version = UINT32_MAX;
bool built = false;

// Shows the copy in PSRAM; until it has loaded (or without the file) the image stays hidden.
// Returns whether it is shown.
bool set_sd_image(lv_obj_t *image, const char *path)
{
    const void *picture = screen_backgrounds_image(path);
    if (picture) {
        lv_image_set_src(image, picture);
        lv_obj_remove_flag(image, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(image, LV_OBJ_FLAG_HIDDEN);
    }
    return picture != nullptr;
}

lv_obj_t *create_box(lv_obj_t *parent, lv_color_t color, int32_t radius)
{
    lv_obj_t *box = lv_obj_create(parent);
    lv_obj_remove_flag(box, static_cast<lv_obj_flag_t>(LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE));
    lv_obj_set_style_bg_color(box, color, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(box, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(box, radius, LV_PART_MAIN);
    lv_obj_set_style_border_width(box, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(box, 0, LV_PART_MAIN);
    return box;
}

lv_obj_t *create_label(lv_obj_t *parent, lv_color_t color, const lv_font_t *font)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_label_set_text(label, "");
    lv_obj_set_style_text_color(label, color, LV_PART_MAIN);
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
    return label;
}

// Where a missing photo goes: a plain frame with a picture symbol.
lv_obj_t *create_no_photo(lv_obj_t *parent, int32_t width, int32_t height)
{
    lv_obj_t *frame = create_box(parent, PhotoBack, 8);
    lv_obj_set_size(frame, width, height);
    lv_obj_t *symbol = create_label(frame, Muted, &lv_font_montserrat_28);
    lv_label_set_text(symbol, LV_SYMBOL_IMAGE);
    lv_obj_center(symbol);
    return frame;
}

const CraftProduct &product(size_t index)
{
    return craft_store()->products[index];
}

void photo_path(const CraftProduct &item, bool card, char *path, size_t size)
{
    snprintf(path, size, "S:/assets/craft/%s%s.jpg", item.sku, card ? "-card" : "");
}

// What a learner is told about having the product.
void availability(const CraftProduct &item, char *text, size_t size, lv_color_t *color)
{
    if (item.made_to_order) {
        snprintf(text, size, "Made to order");
        *color = ToOrder;
    } else if (item.on_hand <= 0) {
        snprintf(text, size, "Sold out");
        *color = SoldOut;
    } else if (item.on_hand <= item.reorder_level) {
        snprintf(text, size, "Only %ld left", static_cast<long>(item.on_hand));
        *color = FewLeft;
    } else {
        snprintf(text, size, "%ld in stock", static_cast<long>(item.on_hand));
        *color = ToOrder;
    }
}

void refresh_photos()
{
    char path[CraftPathSize];
    for (size_t i = 0; i < card_count; ++i) {
        photo_path(product(cards[i].product), true, path, sizeof(path));
        if (set_sd_image(cards[i].photo, path)) {
            lv_obj_add_flag(cards[i].no_photo, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_remove_flag(cards[i].no_photo, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

void refresh_popup()
{
    const CraftStore *store = craft_store();
    if (!store || selected >= store->product_count) {
        return;
    }
    const CraftProduct &item = product(selected);
    char path[CraftPathSize];
    photo_path(item, false, path, sizeof(path));
    if (set_sd_image(objects.overlay_item, path)) {
        lv_obj_add_flag(popup_no_photo, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_remove_flag(popup_no_photo, LV_OBJ_FLAG_HIDDEN);
    }
    lv_label_set_text(popup_name, item.name);
    lv_label_set_text(popup_category, item.category);
    // Right under the name, which takes one or two lines.
    lv_obj_update_layout(popup_name);
    lv_obj_align_to(popup_category, popup_name, LV_ALIGN_OUT_BOTTOM_MID, 0, 4);
    char text[32];
    lv_color_t color;
    availability(item, text, sizeof(text), &color);
    lv_label_set_text(popup_availability, text);
    lv_obj_set_style_text_color(popup_availability, color, LV_PART_MAIN);
    craft_format_money(item.price, text, sizeof(text));
    lv_label_set_text(popup_price, text);
}

void on_card_clicked(lv_event_t *event)
{
    selected = reinterpret_cast<uintptr_t>(lv_event_get_user_data(event));
    refresh_popup();
    eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_SHOW_OVERLAY, eez::BooleanValue(true));
}

// One card: the photo at the top with a badge over its corner when the product is sold out,
// nearly gone or made to order, the name under it and the price at the bottom.
void create_card(size_t slot, size_t index)
{
    const CraftProduct &item = product(index);
    lv_obj_t *card = lv_obj_create(objects.shop_grid);
    lv_obj_set_pos(card, 4 + static_cast<int32_t>(slot % Columns) * CardStepX,
                   4 + static_cast<int32_t>(slot / Columns) * CardStepY);
    lv_obj_set_size(card, CardWidth, CardHeight);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(card, CardColor, LV_PART_MAIN);
    lv_obj_set_style_bg_color(card, CardPressed, LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(card, CardBorder, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(card, 16, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(card, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(card, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(card, on_card_clicked, LV_EVENT_CLICKED, reinterpret_cast<void *>(index));

    const int32_t photo_x = (CardWidth - PhotoWidth) / 2;
    lv_obj_t *no_photo = create_no_photo(card, PhotoWidth, PhotoHeight);
    lv_obj_set_pos(no_photo, photo_x, 10);
    lv_obj_t *photo = lv_image_create(card);
    lv_obj_set_pos(photo, photo_x, 10);
    lv_obj_add_flag(photo, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *name = create_label(card, Text, &lv_font_montserrat_16);
    lv_label_set_text(name, item.name);
    lv_obj_set_size(name, CardWidth - 16, 40);
    lv_label_set_long_mode(name, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_align(name, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_pos(name, 8, 112);

    lv_obj_t *pill = create_box(card, PillColor, 12);
    lv_obj_set_size(pill, LV_SIZE_CONTENT, 30);
    lv_obj_set_style_pad_hor(pill, 12, LV_PART_MAIN);
    lv_obj_align(pill, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_t *price = create_label(pill, Text, &lv_font_montserrat_20);
    char text[32];
    craft_format_money(item.price, text, sizeof(text));
    lv_label_set_text(price, text);
    lv_obj_center(price);

    lv_color_t color;
    availability(item, text, sizeof(text), &color);
    const char *badge_text = item.made_to_order ? "To order" : (item.on_hand <= 0 ? "Sold out" : nullptr);
    if (!badge_text && item.on_hand <= item.reorder_level) {
        badge_text = "Few left";
    }
    if (badge_text) {
        lv_obj_t *badge = create_box(card, color, 10);
        lv_obj_set_size(badge, LV_SIZE_CONTENT, 26);
        lv_obj_set_style_pad_hor(badge, 8, LV_PART_MAIN);
        lv_obj_align(badge, LV_ALIGN_TOP_RIGHT, -6, 6);
        lv_obj_t *badge_label = create_label(badge, Light, &lv_font_montserrat_16);
        lv_label_set_text(badge_label, badge_text);
        lv_obj_center(badge_label);
    }

    cards[slot] = {index, photo, no_photo};
}

void build_cards()
{
    lv_obj_clean(objects.shop_grid);
    card_count = 0;
    const CraftStore *store = craft_store();
    for (size_t i = 0; i < store->product_count; ++i) {
        if (store->products[i].active) {
            create_card(card_count++, i);
        }
    }
    refresh_photos();
}

void close_popup()
{
    eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_SHOW_OVERLAY, eez::BooleanValue(false));
}

void on_shop_load(lv_event_t *)
{
    close_popup();
}

}

void shop_init()
{
    lv_obj_t *grid = objects.shop_grid;
    lv_obj_set_scroll_dir(grid, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(grid, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_style_pad_bottom(grid, 8, LV_PART_MAIN);

    // The popup's text, in the places overlay-product.jpg leaves for it. The photo (108 x 133)
    // is overlay_item, from the EEZ page.
    lv_obj_t *popup = objects.shop_overlay;
    popup_no_photo = create_no_photo(popup, 108, 133);
    lv_obj_set_pos(popup_no_photo, lv_obj_get_x(objects.overlay_item), lv_obj_get_y(objects.overlay_item));
    lv_obj_move_to_index(popup_no_photo, lv_obj_get_index(objects.overlay_item));

    popup_name = create_label(popup, Text, &lv_font_montserrat_24);
    lv_obj_set_width(popup_name, PopupWidth);
    lv_label_set_long_mode(popup_name, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_align(popup_name, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_pos(popup_name, PopupLeft, 334);

    popup_category = create_label(popup, Muted, &lv_font_montserrat_16);
    lv_obj_set_width(popup_category, PopupWidth);
    lv_obj_set_style_text_align(popup_category, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

    popup_availability = create_label(popup, Text, &lv_font_montserrat_24);
    lv_obj_set_pos(popup_availability, PopupLeft, 452);

    popup_price = create_label(popup, Text, &lv_font_montserrat_28);
    lv_obj_set_width(popup_price, 220);
    lv_obj_set_style_text_align(popup_price, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_set_pos(popup_price, PopupLeft + PopupWidth - 220, 450);

    lv_obj_add_event_cb(objects.shop_page, on_shop_load, LV_EVENT_SCREEN_LOAD_START, nullptr);
}

void shop_tick()
{
    // The cards are built once the storage task has read the files, and again after every change
    // on the shop dashboard (which is its own screen, so the shop page is not showing then).
    if (craft_store() && (!built || craft_store_version() != shown_version)) {
        built = true;
        shown_version = craft_store_version();
        close_popup();
        build_cards();
    }
    // Photos arrive from the storage after start-up; show them as they do.
    if (screen_backgrounds_version() != shown_files) {
        shown_files = screen_backgrounds_version();
        refresh_photos();
        refresh_popup();
    }
}
