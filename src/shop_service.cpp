#include "shop_service.h"

#include "eez-flow.h"
#include "screen_backgrounds.h"
#include "screens.h"
#include "users_service.h"
#include "vars.h"

#include <lvgl.h>

#include <cstdio>
#include <cstring>

// The products come from assets/shop/items.csv, which the storage task reads shortly after
// start-up; until then the shop is empty. The shop keeps its own copy of the list, which the shop
// dashboard can change (shop_replace_items): that rewrites items.csv on the storage. The cards are
// built here, in the shop page's shop_grid container, in the order of the list.
namespace
{
const lv_color_t CardColor = lv_color_hex(0xFEFDF8);
const lv_color_t CardPressed = lv_color_hex(0xECE8DC);
const lv_color_t CardBorder = lv_color_hex(0xDCDCD4);
const lv_color_t PillColor = lv_color_hex(0xF4C95D);
const lv_color_t BadgeColor = lv_color_hex(0x2F6B45);
const lv_color_t BadgeText = lv_color_hex(0xFFFDF7);
const lv_color_t Text = lv_color_hex(0x18352A);

// The grid the cards were drawn in before they came from the list: four to a row.
constexpr int32_t CardWidth = 124;
constexpr int32_t CardHeight = 126;
constexpr int32_t CardStepX = 136;
constexpr int32_t CardStepY = 141;
constexpr int32_t Columns = 4;

// Where a card's picture sits, as on the old baked-in cards; a product without pictures shows its
// name there instead.
constexpr int32_t PictureX = 22;
constexpr int32_t PictureY = 14;
constexpr int32_t PictureWidth = 77;
constexpr int32_t PictureHeight = 96;

bool loaded = false;
ShopItemInfo products[ShopMaxItems];
size_t product_count = 0;

struct Card {
    lv_obj_t *card;
    lv_obj_t *picture;
    lv_obj_t *name;
    lv_obj_t *price_label;
    lv_obj_t *badge;
    lv_obj_t *badge_label;
};
Card cards[ShopMaxItems];
size_t card_count = 0;

// In the Buy & wear popup, where the picture goes, for a product without one.
lv_obj_t *popup_name;

// The profile's Outfit preview has one slot per place, in ShopPlace order.
lv_obj_t *const *outfit_images[ShopPlaceCount] = {
    &objects.outfit_item_1, &objects.outfit_item_2, &objects.outfit_item_3,
    &objects.outfit_item_4, &objects.outfit_item_5, &objects.outfit_item_6,
};

// The dress-up figure on Profile and Shop: layers drawn bottom to top, all on one 200x300 canvas.
enum FigureLayer : uint8_t { BagBack, HairBack, Base, Shoes, TopLayer, NeckLayer, ScarfLayer, BagFront, HairFront, Hat, LayerCount };
constexpr uint8_t SeatedAvatar = 5;  // uses a wheelchair, so its shoes sit higher
lv_obj_t *figure_layers[2][LayerCount];

size_t selected = 0;  // index of the product in the popup
uint32_t shown_files = UINT32_MAX;

const ShopItemInfo &item(size_t index)
{
    return products[index];
}

// A learner's owned and worn items are saved by id, so changing the list keeps them right.
uint32_t item_bit(size_t index)
{
    return 1u << (item(index).id - 1);
}

int32_t coins()
{
    return eez::flow::getGlobalVariable(FLOW_GLOBAL_VARIABLE_CURRENT_COINS).getInt32();
}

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

// A product's name in the place of its picture, for products without one.
lv_obj_t *create_name(lv_obj_t *parent, int32_t width, const lv_font_t *font)
{
    lv_obj_t *name = lv_label_create(parent);
    lv_obj_set_width(name, width);
    lv_label_set_long_mode(name, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_align(name, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_color(name, Text, LV_PART_MAIN);
    lv_obj_set_style_text_font(name, font, LV_PART_MAIN);
    lv_obj_add_flag(name, LV_OBJ_FLAG_HIDDEN);
    return name;
}

void refresh_pictures()
{
    char path[ShopPathSize];
    for (size_t i = 0; i < card_count; ++i) {
        snprintf(path, sizeof(path), "S:/assets/shop/item-%u-card.jpg", static_cast<unsigned>(item(i).id));
        if (set_sd_image(cards[i].picture, path)) {
            lv_obj_add_flag(cards[i].name, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_remove_flag(cards[i].name, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

void refresh_prices()
{
    for (size_t i = 0; i < card_count; ++i) {
        lv_label_set_text_fmt(cards[i].price_label, "%d", static_cast<int>(item(i).price));
    }
}

void refresh_cards()
{
    const uint32_t owned = users_owned_items();
    const uint32_t worn = users_worn_items();
    for (size_t i = 0; i < card_count; ++i) {
        if (owned & item_bit(i)) {
            lv_label_set_text(cards[i].badge_label, worn & item_bit(i) ? "Wearing" : "Owned");
            lv_obj_remove_flag(cards[i].badge, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(cards[i].badge, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

void refresh_outfit()
{
    for (lv_obj_t *const *image : outfit_images) {
        set_sd_image(*image, "S:/assets/shop/outfit-empty.jpg");
    }
    const uint32_t worn = users_worn_items();
    for (size_t i = 0; i < product_count; ++i) {
        if (worn & item_bit(i)) {
            char path[ShopPathSize];
            snprintf(path, sizeof(path), "S:/assets/shop/item-%u-outfit.jpg", static_cast<unsigned>(item(i).id));
            // A product without an outfit picture leaves its slot empty.
            if (!set_sd_image(*outfit_images[item(i).place], path)) {
                set_sd_image(*outfit_images[item(i).place], "S:/assets/shop/outfit-empty.jpg");
            }
        }
    }
}

// The id of the item worn in a place that has a picture on the figure, or -1. Products added on
// the shop dashboard have no pictures, so the figure looks as if nothing is worn there.
int worn_in(ShopPlace place)
{
    const uint32_t worn = users_worn_items();
    for (size_t i = 0; i < product_count; ++i) {
        if (item(i).place == place && (worn & item_bit(i))) {
            char path[ShopPathSize];
            snprintf(path, sizeof(path), "S:/assets/figure/item-%u.lay", static_cast<unsigned>(item(i).id));
            return screen_backgrounds_image(path) ? item(i).id : -1;
        }
    }
    return -1;
}

void refresh_figures()
{
    const unsigned avatar = users_current_avatar();
    const bool seated = avatar == SeatedAvatar;
    const char *const under_hat = worn_in(PlaceHead) >= 0 ? "-hat" : "";
    char paths[LayerCount][ShopPathSize] = {};
    if (avatar) {
        const auto item_layer = [&paths](FigureLayer layer, int id, const char *suffix) {
            if (id >= 0) {
                snprintf(paths[layer], sizeof(paths[layer]), "S:/assets/figure/item-%d%s.lay", id, suffix);
            }
        };
        const int bag = worn_in(PlaceBack);
        item_layer(BagBack, bag, "-back");
        item_layer(BagFront, bag, "");
        snprintf(paths[HairBack], sizeof(paths[HairBack]), "S:/assets/figure/hair-back-%u%s.lay", avatar, under_hat);
        snprintf(paths[Base], sizeof(paths[Base]), "S:/assets/figure/base-%u.lay", avatar);
        const int shoes = worn_in(PlaceFeet);
        if (shoes >= 0) {
            item_layer(Shoes, shoes, seated ? "-seated" : "");
        } else {
            snprintf(paths[Shoes], sizeof(paths[Shoes]), "S:/assets/figure/shoes-default%s.lay", seated ? "-seated" : "");
        }
        item_layer(TopLayer, worn_in(PlaceTop), "");
        item_layer(NeckLayer, worn_in(PlaceNeck), "");
        item_layer(ScarfLayer, worn_in(PlaceScarf), "");
        snprintf(paths[HairFront], sizeof(paths[HairFront]), "S:/assets/figure/hair-front-%u%s.lay", avatar, under_hat);
        item_layer(Hat, worn_in(PlaceHead), "");
    }
    for (lv_obj_t *(&layers)[LayerCount] : figure_layers) {
        for (size_t layer = 0; layer < LayerCount; ++layer) {
            int16_t x = 0;
            int16_t y = 0;
            const void *image = paths[layer][0] ? screen_backgrounds_layer(paths[layer], &x, &y) : nullptr;
            if (image) {
                lv_image_set_src(layers[layer], image);
                lv_obj_set_pos(layers[layer], x, y);
                lv_obj_remove_flag(layers[layer], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_add_flag(layers[layer], LV_OBJ_FLAG_HIDDEN);
            }
        }
    }
}

void refresh_popup()
{
    if (selected >= product_count) {
        return;
    }
    char path[ShopPathSize];
    snprintf(path, sizeof(path), "S:/assets/shop/item-%u.jpg", static_cast<unsigned>(item(selected).id));
    if (set_sd_image(objects.overlay_item, path)) {
        lv_obj_add_flag(popup_name, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_label_set_text(popup_name, item(selected).name);
        lv_obj_remove_flag(popup_name, LV_OBJ_FLAG_HIDDEN);
    }

    char detail[48];
    lv_obj_t *action = objects.overlay_action;
    lv_obj_remove_state(action, LV_STATE_DISABLED);
    if (!(users_owned_items() & item_bit(selected))) {
        set_sd_image(objects.overlay_action_icon, "S:/assets/shop/icon-buy.jpg");
        lv_label_set_text(objects.overlay_action_title, "Buy");
        const int32_t cost = item(selected).price;
        if (coins() >= cost) {
            snprintf(detail, sizeof(detail), "%d coins", static_cast<int>(cost));
        } else {
            snprintf(detail, sizeof(detail), "You need %d more coins", static_cast<int>(cost - coins()));
            lv_obj_add_state(action, LV_STATE_DISABLED);
        }
    } else {
        set_sd_image(objects.overlay_action_icon, "S:/assets/shop/icon-wear.jpg");
        if (users_worn_items() & item_bit(selected)) {
            lv_label_set_text(objects.overlay_action_title, "Take off");
            snprintf(detail, sizeof(detail), "You are wearing this item");
        } else {
            lv_label_set_text(objects.overlay_action_title, "Wear");
            snprintf(detail, sizeof(detail), "Put it on your avatar");
        }
    }
    lv_label_set_text(objects.overlay_action_detail, detail);
}

void close_popup()
{
    eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_SHOW_OVERLAY, eez::BooleanValue(false));
}

void on_card_clicked(lv_event_t *event)
{
    selected = reinterpret_cast<uintptr_t>(lv_event_get_user_data(event));
    eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_ITEM_COST, eez::Value(static_cast<int>(item(selected).price)));
    refresh_popup();
    eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_SHOW_OVERLAY, eez::BooleanValue(true));
}

void on_action(lv_event_t *)
{
    if (selected >= product_count) {
        return;
    }
    uint32_t owned = users_owned_items();
    uint32_t worn = users_worn_items();
    if (!(owned & item_bit(selected))) {
        const int32_t cost = item(selected).price;
        if (coins() < cost) {
            return;
        }
        // users_service saves the new balance on its next tick.
        eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_CURRENT_COINS, eez::Value(static_cast<int>(coins() - cost)));
        owned |= item_bit(selected);
    } else if (worn & item_bit(selected)) {
        worn &= ~item_bit(selected);
    } else {
        for (size_t i = 0; i < product_count; ++i) {
            if (item(i).place == item(selected).place) {
                worn &= ~item_bit(i);
            }
        }
        worn |= item_bit(selected);
    }
    users_set_items(owned, worn);
    refresh_cards();
    refresh_figures();
    close_popup();
}

// One card: the product's picture (or name), its price at the bottom right, and the Owned badge
// over the price.
void create_card(size_t index)
{
    lv_obj_t *card = lv_obj_create(objects.shop_grid);
    lv_obj_set_pos(card, 3 + static_cast<int32_t>(index % Columns) * CardStepX,
                   4 + static_cast<int32_t>(index / Columns) * CardStepY);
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

    lv_obj_t *picture = lv_image_create(card);
    lv_obj_set_pos(picture, PictureX, PictureY);
    lv_obj_add_flag(picture, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *name = create_name(card, PictureWidth + 20, &lv_font_montserrat_16);
    lv_label_set_text(name, item(index).name);
    lv_obj_align(name, LV_ALIGN_TOP_MID, 0, PictureY + PictureHeight / 3);

    lv_obj_t *pill = create_box(card, PillColor, 12);
    lv_obj_set_size(pill, LV_SIZE_CONTENT, 31);
    lv_obj_set_style_min_width(pill, 39, LV_PART_MAIN);
    lv_obj_set_style_pad_hor(pill, 8, LV_PART_MAIN);
    lv_obj_align(pill, LV_ALIGN_BOTTOM_RIGHT, -8, -5);
    lv_obj_t *price_label = lv_label_create(pill);
    lv_obj_set_style_text_color(price_label, Text, LV_PART_MAIN);
    lv_obj_set_style_text_font(price_label, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_center(price_label);

    lv_obj_t *badge = create_box(card, BadgeColor, 12);
    lv_obj_set_size(badge, 72, 33);
    lv_obj_align(badge, LV_ALIGN_BOTTOM_RIGHT, -7, -5);
    lv_obj_t *badge_label = lv_label_create(badge);
    lv_obj_set_style_text_color(badge_label, BadgeText, LV_PART_MAIN);
    lv_obj_center(badge_label);
    lv_obj_add_flag(badge, LV_OBJ_FLAG_HIDDEN);

    cards[index] = {card, picture, name, price_label, badge, badge_label};
}

void create_cards()
{
    lv_obj_clean(objects.shop_grid);
    card_count = 0;
    for (size_t i = 0; i < product_count; ++i) {
        create_card(i);
        ++card_count;
    }
    lv_obj_scroll_to_y(objects.shop_grid, 0, LV_ANIM_OFF);
}

void refresh_all()
{
    refresh_pictures();
    refresh_prices();
    refresh_cards();
    refresh_outfit();
    refresh_figures();
}

bool has_id(const ShopItemInfo *list, size_t count, uint8_t id)
{
    for (size_t i = 0; i < count; ++i) {
        if (list[i].id == id) {
            return true;
        }
    }
    return false;
}

// A deleted product's pictures leave the storage and PSRAM. Nothing may show them by then.
void forget_pictures(uint8_t id)
{
    shop_catalog_delete_pictures(id);
    const char *const formats[] = {
        "S:/assets/shop/item-%u.jpg",       "S:/assets/shop/item-%u-card.jpg",
        "S:/assets/shop/item-%u-outfit.jpg", "S:/assets/figure/item-%u.lay",
        "S:/assets/figure/item-%u-back.lay", "S:/assets/figure/item-%u-seated.lay",
    };
    char path[ShopPathSize];
    for (const char *format : formats) {
        snprintf(path, sizeof(path), format, static_cast<unsigned>(id));
        screen_backgrounds_forget(path);
    }
}

void on_shop_load(lv_event_t *)
{
    refresh_prices();
    refresh_cards();
    refresh_figures();
}

void on_profile_load(lv_event_t *)
{
    refresh_outfit();
    refresh_figures();
}
}

void shop_init()
{
    lv_obj_t *grid = objects.shop_grid;
    lv_obj_set_scroll_dir(grid, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(grid, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_style_pad_bottom(grid, 8, LV_PART_MAIN);

    // Over the popup's picture, which is 108 x 133.
    popup_name = create_name(objects.shop_overlay, 108, &lv_font_montserrat_20);
    lv_obj_set_pos(popup_name, lv_obj_get_x(objects.overlay_item), lv_obj_get_y(objects.overlay_item) + 50);

    lv_obj_add_event_cb(objects.overlay_action, on_action, LV_EVENT_CLICKED, nullptr);
    lv_obj_set_style_opa(objects.overlay_action, LV_OPA_50, LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_add_event_cb(objects.shop_page, on_shop_load, LV_EVENT_SCREEN_LOAD_START, nullptr);
    lv_obj_add_event_cb(objects.profile_page, on_profile_load, LV_EVENT_SCREEN_LOAD_START, nullptr);
    lv_obj_t *const figures[] = {objects.profile_figure, objects.shop_figure};
    for (size_t f = 0; f < 2; ++f) {
        lv_obj_remove_flag(figures[f], LV_OBJ_FLAG_SCROLLABLE);
        for (lv_obj_t *&layer : figure_layers[f]) {
            layer = lv_image_create(figures[f]);
            lv_obj_add_flag(layer, LV_OBJ_FLAG_HIDDEN);
        }
    }
    refresh_outfit();
    refresh_figures();
}

void shop_tick()
{
    const ShopCatalog *catalog = shop_catalog();
    if (!loaded && catalog) {
        loaded = true;
        product_count = catalog->count;
        memcpy(products, catalog->items, sizeof(ShopItemInfo) * product_count);
        create_cards();
        shown_files = UINT32_MAX;
    }
    // Pictures arrive from the storage after start-up; show them as they do.
    if (screen_backgrounds_version() != shown_files) {
        shown_files = screen_backgrounds_version();
        refresh_all();
    }
}

bool shop_items_loaded()
{
    return loaded;
}

const ShopItemInfo *shop_items(size_t *count)
{
    *count = product_count;
    return products;
}

bool shop_replace_items(const ShopItemInfo *list, size_t count)
{
    if (!loaded || count > ShopMaxItems) {
        return false;
    }
    // New products (id 0) get the lowest free ids. A deleted product's id can be given out again:
    // its pictures are deleted and no learner owns it any more.
    ShopItemInfo next[ShopMaxItems];
    memcpy(next, list, sizeof(ShopItemInfo) * count);
    for (size_t i = 0; i < count; ++i) {
        if (next[i].id == 0) {
            uint8_t id = 1;
            while (has_id(next, count, id)) {
                ++id;
            }
            next[i].id = id;
        }
    }
    if (!shop_catalog_write(next, count)) {
        return false;
    }

    close_popup();
    // The cards still show the pictures about to be freed.
    lv_obj_clean(objects.shop_grid);
    card_count = 0;
    for (size_t i = 0; i < product_count; ++i) {
        if (!has_id(next, count, products[i].id)) {
            forget_pictures(products[i].id);
            users_forget_item(products[i].id);
        }
    }
    memcpy(products, next, sizeof(ShopItemInfo) * count);
    product_count = count;
    selected = 0;
    create_cards();
    refresh_all();
    return true;
}
