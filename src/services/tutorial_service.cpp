#include "tutorial_service.h"

#include "screens.h"

#include <lvgl.h>

namespace
{
struct Tutorial {
    lv_obj_t *const *screen;
    // An empty container in the EEZ project, over the card in the background picture.
    lv_obj_t *const *placeholder;
    const char *path;
};

// "S:" is LV_FS_POSIX_LETTER, like the pictures in screen_backgrounds.
// The GIFs are re-encoded smaller (with a local helper script, not in git) so they fit in flash.
const Tutorial tutorials[] = {
    {&objects.tutorial_add_user, &objects.tutorial_add_user_gif, "S:/assets/tutorial/add-user.gif"},
    {&objects.tutorial_energy_overview, &objects.tutorial_energy_overview_gif,
     "S:/assets/tutorial/energy-overview.gif"},
    {&objects.tutorial_shop, &objects.tutorial_shop_gif, "S:/assets/tutorial/shop.gif"},
    {&objects.tutorial_level, &objects.tutorial_level_gif, "S:/assets/tutorial/level.gif"},
};

// LVGL sends UNLOAD_START to the old screen before LOAD_START to the new one, so the previous
// GIF is gone before the next one allocates its frame buffer.
void on_load_start(lv_event_t *e)
{
    const auto *tutorial = static_cast<const Tutorial *>(lv_event_get_user_data(e));
    lv_obj_t *gif = lv_gif_create(*tutorial->placeholder);
    // The display is RGB565: half the memory of the default ARGB8888.
    lv_gif_set_color_format(gif, LV_COLOR_FORMAT_RGB565);
    lv_gif_set_src(gif, tutorial->path);
}

void on_unload_start(lv_event_t *e)
{
    const auto *tutorial = static_cast<const Tutorial *>(lv_event_get_user_data(e));
    // Until the next visit the background picture shows a still of the clip in the same place.
    lv_obj_clean(*tutorial->placeholder);
}
}

void tutorial_init()
{
    for (const Tutorial &tutorial : tutorials) {
        // The GIF is 2px larger than the space inside the card's border; don't let that scroll.
        lv_obj_remove_flag(*tutorial.placeholder, LV_OBJ_FLAG_SCROLLABLE);
        void *user_data = const_cast<Tutorial *>(&tutorial);
        lv_obj_add_event_cb(*tutorial.screen, on_load_start, LV_EVENT_SCREEN_LOAD_START, user_data);
        lv_obj_add_event_cb(*tutorial.screen, on_unload_start, LV_EVENT_SCREEN_UNLOAD_START, user_data);
    }
}
