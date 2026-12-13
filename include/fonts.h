#ifndef EEZ_LVGL_UI_FONTS_H
#define EEZ_LVGL_UI_FONTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_font_t ui_font_quicksand_bold_38;
extern const lv_font_t ui_font_quicksand_bold_24;
extern const lv_font_t ui_font_quicksand_semi_bold_13;
extern const lv_font_t ui_font_quicksand_semi_bold_14;
extern const lv_font_t ui_font_quicksand_medium_13;
extern const lv_font_t ui_font_quicksand_semi_bold_10;
extern const lv_font_t ui_font_quicksand_semi_bold_12;
extern const lv_font_t ui_font_quicksand_bold_8;
extern const lv_font_t ui_font_quicksand_bold_9;
extern const lv_font_t ui_font_quicksand_bold_13;
extern const lv_font_t ui_font_quicksand_bold_14;
extern const lv_font_t ui_font_quicksand_bold_15;
extern const lv_font_t ui_font_quicksand_bold_18;
extern const lv_font_t ui_font_quicksand_bold_20;
extern const lv_font_t ui_font_quicksand_bold_22;
extern const lv_font_t ui_font_quicksand_bold_25;
extern const lv_font_t ui_font_quicksand_bold_28;

#ifndef EXT_FONT_DESC_T
#define EXT_FONT_DESC_T
typedef struct _ext_font_desc_t {
    const char *name;
    const void *font_ptr;
} ext_font_desc_t;
#endif

extern ext_font_desc_t fonts[];

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_FONTS_H*/