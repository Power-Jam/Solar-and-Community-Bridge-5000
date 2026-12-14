#include "app_keyboard.h"

lv_obj_t *app_keyboard_create(lv_obj_t *parent, int32_t height)
{
    lv_obj_t *keyboard = lv_keyboard_create(parent);
    lv_obj_set_size(keyboard, 1024, height);
    lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_keyboard_set_textarea(keyboard, nullptr);
    return keyboard;
}
