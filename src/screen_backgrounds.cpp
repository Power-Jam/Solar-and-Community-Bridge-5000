#include "screen_backgrounds.h"

#include "eez-flow.h"
#include "screens.h"
#include "sd_service.h"
#include "craft_store.h"
#include "splash_screen.h"

#include <cstdlib>
#include <cstring>
#include <lvgl.h>

namespace
{
struct Background {
    lv_obj_t *const *widget;
    const char *path;
};

// Transparent layers, so every level shares them and the road shows through around the oval
// (made by tools/make_level_layers.py).
#define LEVEL_POINT_IMAGES(n)                                                       \
    {&objects.level_point_##n##__level_image, "S:/assets/level.lay"},                \
    {&objects.level_point_##n##__level_done_image, "S:/assets/level-done.lay"},      \
    {&objects.level_point_##n##__level_ongoing_image, "S:/assets/level-ongoing.lay"}

// The nav bar itself and its title are drawn by EEZ; only the buttons are pictures, the same on
// every screen (the NavBar shows the ones its layout needs).
#define NAV_BAR_IMAGES(screen)                                                                   \
    {&objects.nav_bar_##screen##__back_image, "S:/assets/nav/back.jpg"},                         \
    {&objects.nav_bar_##screen##__user_selection_image, "S:/assets/nav/user-selection.jpg"},     \
    {&objects.nav_bar_##screen##__battery_image, "S:/assets/nav/battery.jpg"},                   \
    {&objects.nav_bar_##screen##__battery_image_no_coins, "S:/assets/nav/battery.jpg"},          \
    {&objects.nav_bar_##screen##__help_image, "S:/assets/nav/help.jpg"},                         \
    {&objects.nav_bar_##screen##__help_image_no_coins, "S:/assets/nav/help.jpg"},                \
    {&objects.nav_bar_##screen##__coins_image, "S:/assets/nav/coins.jpg"}

#define USER_ROW_ARROW(n) {&objects.user_row_##n##_arrow, "S:/assets/arrow-row.jpg"}

// Every avatar in every size a screen shows it; users_service picks them per learner.
#define AVATAR_FILES(n)                                                                  "S:/assets/avatars/avatar-" #n "-210.jpg", "S:/assets/avatars/avatar-" #n "-90.jpg",     "S:/assets/avatars/avatar-" #n "-42.jpg", "S:/assets/avatars/avatar-" #n "-nav.jpg"

// Dress-up figure layers (see avatar_shop); every avatar's are kept, so switching learners is instant.
#define FIGURE_AVATAR_FILES(n)                                                              \
    "S:/assets/figure/base-" #n ".lay", "S:/assets/figure/hair-back-" #n ".lay",          \
    "S:/assets/figure/hair-back-" #n "-hat.lay", "S:/assets/figure/hair-front-" #n ".lay", \
    "S:/assets/figure/hair-front-" #n "-hat.lay"
// The avatar shop's items (see avatar_shop): on the figure, in its popup and in the profile's outfit.
#define FIGURE_ITEM_FILE(name) "S:/assets/figure/item-" #name ".lay"
#define SHOP_ITEM_FILE(n) "S:/assets/shop/item-" #n ".jpg", "S:/assets/shop/item-" #n "-outfit.jpg"
// "S:" is LV_FS_POSIX_LETTER; LVGL resolves these paths under LV_FS_POSIX_PATH (/sdcard).
// Files load in this order, so what the user sees first belongs at the top.
const Background backgrounds[] = {
    {&objects.homepage_background, "S:/assets/homepage-background.jpg"},
    {&objects.user_list_background, "S:/assets/user-list-background.jpg"},
    {&objects.user_creation_background, "S:/assets/user-creation-background.jpg"},
    {&objects.chapter_background, "S:/assets/chapter-background.jpg"},
    {&objects.roadmap_background, "S:/assets/roadmap-background.jpg"},
    {&objects.profile_background, "S:/assets/profile-background.jpg"},
    {&objects.shop_background, "S:/assets/shop-background.jpg"},
    {&objects.overlay_buy_wear, "S:/assets/overlay-product.jpg"},
    {&objects.avatar_shop_background, "S:/assets/avatar-shop-background.jpg"},
    {&objects.avatar_overlay_buy_wear, "S:/assets/overlay-buy-wear.jpg"},
    // Title, card and text of each tutorial; tutorial_service plays the GIF over the card.
    {&objects.tutorial_add_user_background, "S:/assets/tutorial/add-user-background.jpg"},
    {&objects.tutorial_energy_overview_background, "S:/assets/tutorial/energy-overview-background.jpg"},
    {&objects.tutorial_shop_background, "S:/assets/tutorial/shop-background.jpg"},
    {&objects.tutorial_level_background, "S:/assets/tutorial/level-background.jpg"},
    NAV_BAR_IMAGES(chapters),
    NAV_BAR_IMAGES(roadmap),
    NAV_BAR_IMAGES(level),
    NAV_BAR_IMAGES(profile),
    NAV_BAR_IMAGES(shop),
    NAV_BAR_IMAGES(avatar_shop),
    NAV_BAR_IMAGES(ai_forecast),
    LEVEL_POINT_IMAGES(1),
    LEVEL_POINT_IMAGES(2),
    LEVEL_POINT_IMAGES(3),
    LEVEL_POINT_IMAGES(4),
    LEVEL_POINT_IMAGES(5),
    LEVEL_POINT_IMAGES(6),
    LEVEL_POINT_IMAGES(7),
    LEVEL_POINT_IMAGES(8),
    {&objects.home_arrow_prev, "S:/assets/arrow-back.jpg"},
    {&objects.home_arrow_next, "S:/assets/arrow-next.jpg"},
    USER_ROW_ARROW(1),
    USER_ROW_ARROW(2),
    USER_ROW_ARROW(3),
    USER_ROW_ARROW(4),
    USER_ROW_ARROW(5),
    USER_ROW_ARROW(6),
    USER_ROW_ARROW(7),
    USER_ROW_ARROW(8),
    USER_ROW_ARROW(9),
    USER_ROW_ARROW(10),
    USER_ROW_ARROW(11),
    USER_ROW_ARROW(12),
#include "lesson1_backgrounds.inc"
};

// Loaded after the backgrounds, without a fixed widget.
const char *const preloaded[] = {
    AVATAR_FILES(1), AVATAR_FILES(2), AVATAR_FILES(3), AVATAR_FILES(4), AVATAR_FILES(5),
    AVATAR_FILES(6), AVATAR_FILES(7), AVATAR_FILES(8), AVATAR_FILES(9),
    // Avatar shop popup and profile outfit; the craft products' photos come from the craft store.
    SHOP_ITEM_FILE(1), SHOP_ITEM_FILE(2), SHOP_ITEM_FILE(3), SHOP_ITEM_FILE(4),
    SHOP_ITEM_FILE(5), SHOP_ITEM_FILE(6), SHOP_ITEM_FILE(7), SHOP_ITEM_FILE(8),
    SHOP_ITEM_FILE(9), SHOP_ITEM_FILE(10), SHOP_ITEM_FILE(11), SHOP_ITEM_FILE(12),
    "S:/assets/shop/icon-buy.jpg", "S:/assets/shop/icon-wear.jpg", "S:/assets/shop/outfit-empty.jpg",
    FIGURE_ITEM_FILE(1), FIGURE_ITEM_FILE(2), FIGURE_ITEM_FILE(3), FIGURE_ITEM_FILE(4),
    FIGURE_ITEM_FILE(5), FIGURE_ITEM_FILE(6), FIGURE_ITEM_FILE(7), FIGURE_ITEM_FILE(8),
    FIGURE_ITEM_FILE(9), FIGURE_ITEM_FILE(10), FIGURE_ITEM_FILE(11), FIGURE_ITEM_FILE(12),
    FIGURE_ITEM_FILE(10-seated), FIGURE_ITEM_FILE(11-seated), FIGURE_ITEM_FILE(12-seated),
    FIGURE_ITEM_FILE(5-back),
    FIGURE_AVATAR_FILES(1), FIGURE_AVATAR_FILES(2), FIGURE_AVATAR_FILES(3), FIGURE_AVATAR_FILES(4),
    FIGURE_AVATAR_FILES(5), FIGURE_AVATAR_FILES(6), FIGURE_AVATAR_FILES(7), FIGURE_AVATAR_FILES(8),
    FIGURE_AVATAR_FILES(9),
    "S:/assets/figure/shoes-default.lay", "S:/assets/figure/shoes-default-seated.lay",
    "S:/assets/lesson1/keep-up.lay",
};

// +1 for the splash screen logo.
constexpr size_t RegisteredFiles =
    1 + sizeof(backgrounds) / sizeof(backgrounds[0]) + sizeof(preloaded) / sizeof(preloaded[0]);
// The craft products' photos follow the registered files, numbered as the SD service loads them.
constexpr size_t MaxFiles = RegisteredFiles + CraftMaxFiles;

struct LoadedFile {
    const char *path;
    uint16_t *pixels;
    int16_t x;
    int16_t y;
    lv_image_dsc_t descriptor;
};

// One entry per distinct file: widgets showing the same file share its pixels.
LoadedFile files[MaxFiles];
const char *file_paths[RegisteredFiles];
size_t file_count = 0;
size_t registered_count = 0;
bool catalog_added = false;
uint32_t loaded_version = 0;

LoadedFile *find_file(const char *path)
{
    for (size_t i = 0; i < file_count; ++i) {
        if (strcmp(files[i].path, path) == 0) {
            return &files[i];
        }
    }
    return nullptr;
}

// The generated lookup only knows images[], which is empty in this project and
// dereferences a null name, so answer SD paths from flows here. Files that are
// not in PSRAM (yet) fall back to LVGL decoding them from the card.
const void *find_flow_image(const char *name)
{
    if (strncmp(name, "S:/", 3) != 0) {
        return nullptr;
    }
    const LoadedFile *file = find_file(name);
    if (file && file->pixels) {
        return &file->descriptor;
    }
    return name;
}

void add_file(const char *path)
{
    if (!find_file(path)) {
        files[file_count].path = path;
        // The SD service reads through the VFS, which has no "S:" drive letter.
        file_paths[file_count] = path + 2;
        ++file_count;
    }
}

// Adds the craft products' photos, without merging duplicates, so their numbers match the SD
// service's. Their paths live in the craft store, which is never freed.
void add_catalog_files()
{
    const CraftStore *store = craft_store();
    if (catalog_added || !store) {
        return;
    }
    for (size_t i = 0; i < store->file_count; ++i) {
        files[registered_count + i].path = store->files[i];
    }
    file_count = registered_count + store->file_count;
    catalog_added = true;
}

void apply_loaded_file(const SdBackground &loaded)
{
    // The craft store is published before its photos are queued.
    add_catalog_files();
    if (loaded.index >= file_count) {
        free(loaded.image.pixels);
        return;
    }
    LoadedFile &file = files[loaded.index];
    uint16_t *old_pixels = file.pixels;

    const bool alpha = loaded.image.format == SdImageFormat::Rgb565A8;
    file.pixels = loaded.image.pixels;
    file.x = loaded.image.x;
    file.y = loaded.image.y;
    file.descriptor.header.magic = LV_IMAGE_HEADER_MAGIC;
    file.descriptor.header.cf = alpha ? LV_COLOR_FORMAT_RGB565A8 : LV_COLOR_FORMAT_RGB565;
    file.descriptor.header.flags = 0;
    file.descriptor.header.w = loaded.image.width;
    file.descriptor.header.h = loaded.image.height;
    // RGB565A8 keeps its alpha bytes after the colour plane; the stride covers the colours only.
    file.descriptor.header.stride = loaded.image.width * sizeof(uint16_t);
    file.descriptor.data_size = static_cast<uint32_t>(
        loaded.image.width * loaded.image.height * (sizeof(uint16_t) + (alpha ? 1 : 0)));
    file.descriptor.data = reinterpret_cast<const uint8_t *>(file.pixels);

    for (const Background &background : backgrounds) {
        if (strcmp(background.path, file.path) == 0) {
            lv_image_set_src(*background.widget, &file.descriptor);
        }
    }
    ++loaded_version;
    // Flows can show this descriptor on widgets outside the table.
    lv_obj_invalidate(lv_screen_active());

    // LVGL draws on this task, so nothing is still reading the old pixels.
    free(old_pixels);
}
}

void screen_backgrounds_init()
{
    eez::flow::getLvglImageByNameHook = find_flow_image;

    // The splash screen is up while everything else loads, so its logo goes first.
    add_file(SPLASH_LOGO_PATH);
    for (const Background &background : backgrounds) {
        add_file(background.path);
    }
    for (const char *path : preloaded) {
        add_file(path);
    }
    registered_count = file_count;
    sd_service_set_backgrounds(file_paths, file_count);
}

const void *screen_backgrounds_image(const char *path)
{
    const LoadedFile *file = find_file(path);
    return file && file->pixels ? &file->descriptor : nullptr;
}

const void *screen_backgrounds_layer(const char *path, int16_t *x, int16_t *y)
{
    const LoadedFile *file = find_file(path);
    if (!file || !file->pixels) {
        return nullptr;
    }
    *x = file->x;
    *y = file->y;
    return &file->descriptor;
}

void screen_backgrounds_forget(const char *path)
{
    LoadedFile *file = find_file(path);
    if (file && file->pixels) {
        free(file->pixels);
        file->pixels = nullptr;
        ++loaded_version;
    }
}

uint32_t screen_backgrounds_version()
{
    return loaded_version;
}

void screen_backgrounds_tick()
{
    add_catalog_files();
    SdBackground loaded;
    while (sd_service_take_background(&loaded)) {
        apply_loaded_file(loaded);
    }
}
