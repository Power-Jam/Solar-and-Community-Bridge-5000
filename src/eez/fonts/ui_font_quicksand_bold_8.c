/*******************************************************************************
 * Size: 8 px
 * Bpp: 4
 * Opts: --bpp 4 --size 8 --no-compress --font fonts/Quicksand-Bold.ttf --range 32-126 --format lvgl
 ******************************************************************************/

#ifdef __has_include
    #if __has_include("lvgl.h")
        #ifndef LV_LVGL_H_INCLUDE_SIMPLE
            #define LV_LVGL_H_INCLUDE_SIMPLE
        #endif
    #endif
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl.h"
#endif

#ifndef UI_FONT_QUICKSAND_BOLD_8
#define UI_FONT_QUICKSAND_BOLD_8 1
#endif

#if UI_FONT_QUICKSAND_BOLD_8

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */

    /* U+0021 "!" */
    0x57, 0x57, 0x46, 0x12, 0x57,

    /* U+0022 "\"" */
    0x94, 0xc1, 0xa0, 0xb0, 0x0, 0x0,

    /* U+0023 "#" */
    0x5, 0x62, 0x90, 0x3f, 0xff, 0xf1, 0xb, 0x19,
    0x40, 0x7f, 0xcf, 0xb0, 0x1b, 0xc, 0x0,

    /* U+0024 "$" */
    0x0, 0x80, 0x2, 0xcf, 0xc1, 0x88, 0xf2, 0x1,
    0xaf, 0x91, 0x21, 0xfa, 0x65, 0xdf, 0xb1, 0x0,
    0xa0, 0x0,

    /* U+0025 "%" */
    0x5b, 0x70, 0xb1, 0xb, 0x1c, 0x77, 0x0, 0x4b,
    0x9b, 0xa9, 0x0, 0x1c, 0x58, 0x93, 0x9, 0x31,
    0xbb, 0x0,

    /* U+0026 "&" */
    0x6, 0xcc, 0x40, 0xc, 0x30, 0x10, 0x5d, 0xd3,
    0x80, 0xb5, 0x2f, 0xf0, 0x3d, 0xdc, 0xc4,

    /* U+0027 "'" */
    0x94, 0xa0, 0x0,

    /* U+0028 "(" */
    0x7, 0x84, 0xb0, 0xa4, 0xa, 0x40, 0x4b, 0x0,
    0x78,

    /* U+0029 ")" */
    0x95, 0x0, 0xc2, 0x7, 0x80, 0x78, 0xd, 0x2a,
    0x50,

    /* U+002A "*" */
    0x48, 0x35, 0xb4, 0x2, 0x0,

    /* U+002B "+" */
    0x0, 0x70, 0x0, 0x2e, 0x0, 0x7f, 0xfc, 0x40,
    0x2e, 0x0, 0x0, 0x40, 0x0,

    /* U+002C "," */
    0x76, 0x57, 0x0,

    /* U+002D "-" */
    0x6e, 0x80,

    /* U+002E "." */
    0x0, 0x66,

    /* U+002F "/" */
    0x0, 0x9, 0x30, 0x2, 0xc0, 0x0, 0xa4, 0x0,
    0x2b, 0x0, 0xb, 0x30, 0x3, 0xb0, 0x0, 0x92,
    0x0, 0x0,

    /* U+0030 "0" */
    0xb, 0xea, 0x7, 0x90, 0xb6, 0xa6, 0x7, 0x87,
    0x90, 0xb6, 0xb, 0xea, 0x0,

    /* U+0031 "1" */
    0x4d, 0x56, 0xb7, 0x9, 0x70, 0x97, 0x8, 0x50,

    /* U+0032 "2" */
    0x2c, 0xd7, 0x3, 0x21, 0xe0, 0x0, 0x79, 0x0,
    0x8b, 0x0, 0x5f, 0xdc, 0x0,

    /* U+0033 "3" */
    0x7d, 0xf9, 0x5, 0xd1, 0xd, 0xf6, 0x0, 0x2e,
    0x5d, 0xc5,

    /* U+0034 "4" */
    0x0, 0x88, 0x0, 0x6e, 0x90, 0x4c, 0x69, 0xb,
    0xdf, 0xf4, 0x0, 0x48, 0x0,

    /* U+0035 "5" */
    0x3e, 0xdb, 0x6, 0xfc, 0x50, 0x11, 0x1e, 0x0,
    0x1, 0xe0, 0x4d, 0xd5, 0x0,

    /* U+0036 "6" */
    0x4, 0xa3, 0x2, 0xfc, 0x50, 0x88, 0xe, 0x8,
    0x70, 0xe0, 0x1c, 0xd7, 0x0,

    /* U+0037 "7" */
    0x5d, 0xdf, 0x10, 0x5, 0xa0, 0x0, 0xd2, 0x0,
    0x6a, 0x0, 0xb, 0x20, 0x0,

    /* U+0038 "8" */
    0x2c, 0xd6, 0x7, 0x82, 0xd0, 0x3f, 0xd9, 0x9,
    0x60, 0xe0, 0x3c, 0xd7, 0x0,

    /* U+0039 "9" */
    0x2c, 0xd7, 0x8, 0x70, 0xe1, 0x2c, 0xcf, 0x0,
    0x9, 0xa0, 0xc, 0xa0, 0x0,

    /* U+003A ":" */
    0x58, 0x0, 0x0, 0x58,

    /* U+003B ";" */
    0x2b, 0x0, 0x0, 0x49, 0x2a, 0x0,

    /* U+003C "<" */
    0x0, 0x57, 0x4c, 0x91, 0x8f, 0x50, 0x1, 0x99,

    /* U+003D "=" */
    0x5c, 0xcc, 0x55, 0xcc, 0xc5,

    /* U+003E ">" */
    0x56, 0x0, 0x8, 0xd6, 0x3, 0xdd, 0x6b, 0x30,

    /* U+003F "?" */
    0x6e, 0xd5, 0x21, 0x6c, 0xb, 0x92, 0x2, 0x0,
    0xa, 0x20,

    /* U+0040 "@" */
    0x1, 0x89, 0x9a, 0x60, 0x1a, 0x5b, 0xb8, 0x83,
    0x82, 0xc1, 0x87, 0x45, 0x90, 0xe0, 0xc5, 0x81,
    0x57, 0x79, 0x7b, 0x40, 0x5, 0x98, 0x82, 0x0,

    /* U+0041 "A" */
    0x0, 0x0, 0x0, 0x1, 0xe2, 0x0, 0x7, 0xc9,
    0x0, 0xd, 0xd, 0x10, 0x6f, 0xdf, 0x80, 0xb1,
    0x0, 0xc0,

    /* U+0042 "B" */
    0x5f, 0xee, 0x56, 0xa0, 0x88, 0x6e, 0xcf, 0x56,
    0xa0, 0x3d, 0x5f, 0xde, 0x70,

    /* U+0043 "C" */
    0x8, 0xde, 0x86, 0xb0, 0x0, 0xa6, 0x0, 0x6,
    0xb0, 0x0, 0x8, 0xde, 0x80,

    /* U+0044 "D" */
    0x5e, 0xdd, 0x70, 0x69, 0x1, 0xe2, 0x69, 0x0,
    0xa5, 0x69, 0x1, 0xe3, 0x5e, 0xde, 0x60,

    /* U+0045 "E" */
    0x5f, 0xdd, 0x16, 0x90, 0x0, 0x6f, 0xda, 0x6,
    0x90, 0x0, 0x5e, 0xdd, 0x10,

    /* U+0046 "F" */
    0x5f, 0xdc, 0x6, 0x90, 0x0, 0x6f, 0xd9, 0x6,
    0x90, 0x0, 0x58, 0x0, 0x0,

    /* U+0047 "G" */
    0x7, 0xde, 0x90, 0x5c, 0x10, 0x0, 0xa6, 0xc,
    0xe2, 0x6c, 0x10, 0xd3, 0x7, 0xde, 0xb1,

    /* U+0048 "H" */
    0x58, 0x0, 0xc1, 0x69, 0x0, 0xd2, 0x6f, 0xdd,
    0xf2, 0x69, 0x0, 0xd2, 0x58, 0x0, 0xc1,

    /* U+0049 "I" */
    0x58, 0x69, 0x69, 0x69, 0x58,

    /* U+004A "J" */
    0x0, 0x2b, 0x0, 0x3d, 0x0, 0x3d, 0x20, 0x4c,
    0x5d, 0xd3,

    /* U+004B "K" */
    0x58, 0x4, 0xb6, 0x96, 0xc1, 0x6f, 0xf6, 0x6,
    0xc2, 0xe4, 0x58, 0x3, 0xc0,

    /* U+004C "L" */
    0x58, 0x0, 0x6, 0x90, 0x0, 0x69, 0x0, 0x6,
    0x90, 0x0, 0x5f, 0xdd, 0x0,

    /* U+004D "M" */
    0x5b, 0x0, 0x3d, 0x6f, 0x70, 0xdf, 0x68, 0xdc,
    0x6f, 0x68, 0x38, 0xf, 0x57, 0x0, 0xd,

    /* U+004E "N" */
    0x5c, 0x0, 0x83, 0x6f, 0xa0, 0x94, 0x67, 0xa8,
    0x94, 0x67, 0xc, 0xe4, 0x56, 0x1, 0xd3,

    /* U+004F "O" */
    0x8, 0xee, 0x80, 0x6c, 0x0, 0xb7, 0xa6, 0x0,
    0x5b, 0x6b, 0x0, 0xb7, 0x8, 0xee, 0x90,

    /* U+0050 "P" */
    0x5e, 0xdc, 0x16, 0x80, 0x86, 0x6e, 0xdb, 0x16,
    0x80, 0x0, 0x57, 0x0, 0x0,

    /* U+0051 "Q" */
    0x8, 0xee, 0x80, 0x6, 0xc0, 0xb, 0x70, 0xa6,
    0x0, 0x5b, 0x6, 0xb0, 0xb, 0x70, 0x8, 0xff,
    0x90, 0x0, 0x5c, 0xdc, 0xb1,

    /* U+0052 "R" */
    0x5f, 0xdd, 0x70, 0x69, 0x2, 0xe0, 0x6e, 0xce,
    0x70, 0x69, 0x3, 0xc0, 0x58, 0x0, 0xa1,

    /* U+0053 "S" */
    0x2c, 0xdc, 0x18, 0x80, 0x20, 0x1a, 0xc9, 0x12,
    0x10, 0xa6, 0x5d, 0xdb, 0x10,

    /* U+0054 "T" */
    0x8d, 0xfd, 0x80, 0xf, 0x0, 0x0, 0xf0, 0x0,
    0xf, 0x0, 0x0, 0xe0, 0x0,

    /* U+0055 "U" */
    0x58, 0x0, 0xc0, 0x69, 0x0, 0xe0, 0x69, 0x0,
    0xe0, 0x5c, 0x2, 0xe0, 0x9, 0xdd, 0x40,

    /* U+0056 "V" */
    0xa4, 0x0, 0xc1, 0x4c, 0x4, 0xb0, 0xd, 0x3b,
    0x30, 0x5, 0xdb, 0x0, 0x0, 0xd4, 0x0,

    /* U+0057 "W" */
    0xb3, 0x0, 0x0, 0xa4, 0x89, 0xb, 0x51, 0xf1,
    0x2e, 0x3d, 0xc6, 0xa0, 0xb, 0xe3, 0xbe, 0x40,
    0x5, 0xb0, 0x3d, 0x0,

    /* U+0058 "X" */
    0x77, 0x3, 0xa0, 0xc7, 0xd2, 0x2, 0xf7, 0x0,
    0xc7, 0xd2, 0x76, 0x4, 0xa0,

    /* U+0059 "Y" */
    0xb4, 0x6, 0x82, 0xe6, 0xd1, 0x4, 0xf3, 0x0,
    0x1e, 0x0, 0x0, 0xc0, 0x0,

    /* U+005A "Z" */
    0x3d, 0xdf, 0xb0, 0x3, 0xe2, 0x1, 0xd3, 0x1,
    0xd5, 0x0, 0x9f, 0xdd, 0x80,

    /* U+005B "[" */
    0x5d, 0xa0, 0x59, 0x0, 0x59, 0x0, 0x59, 0x0,
    0x59, 0x0, 0x5d, 0xa0,

    /* U+005C "\\" */
    0x92, 0x0, 0x3, 0xa0, 0x0, 0xb, 0x30, 0x0,
    0x3b, 0x0, 0x0, 0xa3, 0x0, 0x2, 0xb0, 0x0,
    0x9, 0x20,

    /* U+005D "]" */
    0x8c, 0x90, 0x49, 0x4, 0x90, 0x49, 0x4, 0x98,
    0xc9,

    /* U+005E "^" */
    0x5, 0xf4, 0x1, 0xe6, 0xe0, 0x77, 0x8, 0x60,

    /* U+005F "_" */
    0x5b, 0xbb, 0xa1,

    /* U+0060 "`" */
    0x85,

    /* U+0061 "a" */
    0x1c, 0xdd, 0x79, 0x60, 0x98, 0x96, 0x9, 0x81,
    0xbc, 0xc7,

    /* U+0062 "b" */
    0x66, 0x0, 0x7, 0xdd, 0xc1, 0x79, 0x6, 0x97,
    0x90, 0x69, 0x6d, 0xdc, 0x10,

    /* U+0063 "c" */
    0x1b, 0xda, 0x97, 0x0, 0x97, 0x0, 0x1c, 0xdb,

    /* U+0064 "d" */
    0x0, 0x6, 0x71, 0xcd, 0xe8, 0x96, 0x9, 0x89,
    0x60, 0x98, 0x1b, 0xcc, 0x70,

    /* U+0065 "e" */
    0x1b, 0xca, 0xc, 0xfb, 0xd4, 0x96, 0x2, 0x1,
    0xbc, 0xb0,

    /* U+0066 "f" */
    0x8, 0xd4, 0x8f, 0xe1, 0xe, 0x10, 0xe, 0x10,
    0xc, 0x0,

    /* U+0067 "g" */
    0x1c, 0xdc, 0x89, 0x60, 0x89, 0x96, 0x8, 0x91,
    0xcd, 0xd8, 0x1d, 0xcc, 0x20,

    /* U+0068 "h" */
    0x66, 0x0, 0x7, 0xcd, 0xc0, 0x79, 0xd, 0x27,
    0x70, 0xc2, 0x66, 0xb, 0x20,

    /* U+0069 "i" */
    0x64, 0x75, 0x86, 0x86, 0x75,

    /* U+006A "j" */
    0x4, 0x70, 0x48, 0x5, 0x90, 0x59, 0x6, 0x90,
    0xd4,

    /* U+006B "k" */
    0x58, 0x0, 0x6, 0x93, 0xc0, 0x6d, 0xe2, 0x6,
    0xee, 0x60, 0x58, 0x1d, 0x10,

    /* U+006C "l" */
    0x58, 0x69, 0x69, 0x69, 0x58,

    /* U+006D "m" */
    0x6b, 0xdc, 0x9e, 0x77, 0x90, 0xd4, 0x2d, 0x77,
    0xc, 0x21, 0xd6, 0x60, 0xb2, 0x1c,

    /* U+006E "n" */
    0x6b, 0xcc, 0x7, 0x90, 0xc3, 0x77, 0xb, 0x46,
    0x60, 0xa3,

    /* U+006F "o" */
    0x1b, 0xcb, 0x19, 0x70, 0x79, 0x97, 0x7, 0x91,
    0xbd, 0xb1,

    /* U+0070 "p" */
    0x6c, 0xdc, 0x17, 0x90, 0x69, 0x79, 0x6, 0x97,
    0xed, 0xc1, 0x66, 0x0, 0x0,

    /* U+0071 "q" */
    0x1b, 0xbd, 0x79, 0x60, 0x98, 0x96, 0x9, 0x81,
    0xcd, 0xd8, 0x0, 0x6, 0x70,

    /* U+0072 "r" */
    0x6c, 0xc2, 0x79, 0x0, 0x77, 0x0, 0x66, 0x0,

    /* U+0073 "s" */
    0x4c, 0xc3, 0x7a, 0x40, 0x24, 0xa6, 0x6c, 0xb3,

    /* U+0074 "t" */
    0xb, 0xa, 0xfa, 0x1e, 0x0, 0xe0, 0xd, 0x80,

    /* U+0075 "u" */
    0x66, 0xb, 0x27, 0x70, 0xc2, 0x78, 0xd, 0x21,
    0xcd, 0x90,

    /* U+0076 "v" */
    0xa4, 0xa, 0x24, 0xc2, 0xc0, 0xc, 0xd4, 0x0,
    0x4c, 0x0, 0x0, 0x0, 0x0,

    /* U+0077 "w" */
    0xa3, 0x12, 0x1c, 0x6a, 0x9c, 0x88, 0xe, 0xcb,
    0xf2, 0x9, 0x75, 0xb0, 0x0, 0x0, 0x0,

    /* U+0078 "x" */
    0xb4, 0x59, 0x2e, 0xe1, 0x1f, 0xe1, 0xa4, 0x69,

    /* U+0079 "y" */
    0x66, 0xb, 0x27, 0x70, 0xc2, 0x78, 0xd, 0x22,
    0xdc, 0xf2, 0x2d, 0xd9, 0x0,

    /* U+007A "z" */
    0x7d, 0xf8, 0x4, 0xd1, 0x2d, 0x20, 0xae, 0xc7,

    /* U+007B "{" */
    0x4, 0xa0, 0xc, 0x20, 0xd, 0x0, 0xaa, 0x0,
    0xd, 0x0, 0xc, 0x10, 0x5, 0xb0,

    /* U+007C "|" */
    0x55, 0x77, 0x77, 0x77, 0x77, 0x77, 0x66,

    /* U+007D "}" */
    0x6a, 0x0, 0xd, 0x0, 0x7, 0xc0, 0xd, 0x10,
    0xe, 0x0, 0x98, 0x0,

    /* U+007E "~" */
    0x5c, 0xc9
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 36, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 0, .adv_w = 34, .box_w = 2, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 5, .adv_w = 55, .box_w = 4, .box_h = 3, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 11, .adv_w = 89, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 26, .adv_w = 76, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 44, .adv_w = 104, .box_w = 7, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 62, .adv_w = 91, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 77, .adv_w = 27, .box_w = 2, .box_h = 3, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 80, .adv_w = 46, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 89, .adv_w = 46, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 98, .adv_w = 46, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 103, .adv_w = 74, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 116, .adv_w = 35, .box_w = 2, .box_h = 3, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 119, .adv_w = 51, .box_w = 3, .box_h = 1, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 121, .adv_w = 32, .box_w = 2, .box_h = 2, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 123, .adv_w = 73, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 141, .adv_w = 79, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 154, .adv_w = 50, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 162, .adv_w = 73, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 175, .adv_w = 69, .box_w = 4, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 185, .adv_w = 75, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 198, .adv_w = 74, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 211, .adv_w = 71, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 224, .adv_w = 70, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 237, .adv_w = 70, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 250, .adv_w = 73, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 263, .adv_w = 35, .box_w = 2, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 267, .adv_w = 38, .box_w = 2, .box_h = 6, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 273, .adv_w = 67, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 281, .adv_w = 79, .box_w = 5, .box_h = 2, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 286, .adv_w = 67, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 294, .adv_w = 67, .box_w = 4, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 304, .adv_w = 123, .box_w = 8, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 328, .adv_w = 82, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 346, .adv_w = 84, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 359, .adv_w = 80, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 372, .adv_w = 92, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 387, .adv_w = 73, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 400, .adv_w = 72, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 413, .adv_w = 89, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 428, .adv_w = 92, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 443, .adv_w = 35, .box_w = 2, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 448, .adv_w = 71, .box_w = 4, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 458, .adv_w = 84, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 471, .adv_w = 72, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 484, .adv_w = 105, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 499, .adv_w = 94, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 514, .adv_w = 97, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 529, .adv_w = 77, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 542, .adv_w = 97, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 563, .adv_w = 88, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 578, .adv_w = 76, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 591, .adv_w = 80, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 604, .adv_w = 90, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 619, .adv_w = 87, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 634, .adv_w = 121, .box_w = 8, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 654, .adv_w = 84, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 667, .adv_w = 76, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 680, .adv_w = 83, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 693, .adv_w = 52, .box_w = 4, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 705, .adv_w = 73, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 723, .adv_w = 52, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 732, .adv_w = 79, .box_w = 5, .box_h = 3, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 740, .adv_w = 90, .box_w = 6, .box_h = 1, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 743, .adv_w = 33, .box_w = 2, .box_h = 1, .ofs_x = 0, .ofs_y = 4},
    {.bitmap_index = 744, .adv_w = 80, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 754, .adv_w = 80, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 767, .adv_w = 67, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 775, .adv_w = 80, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 788, .adv_w = 76, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 798, .adv_w = 56, .box_w = 4, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 808, .adv_w = 82, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 821, .adv_w = 75, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 834, .adv_w = 30, .box_w = 2, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 839, .adv_w = 35, .box_w = 3, .box_h = 6, .ofs_x = -1, .ofs_y = -1},
    {.bitmap_index = 848, .adv_w = 73, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 861, .adv_w = 35, .box_w = 2, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 866, .adv_w = 118, .box_w = 7, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 880, .adv_w = 76, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 890, .adv_w = 80, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 900, .adv_w = 80, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 913, .adv_w = 80, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 926, .adv_w = 56, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 934, .adv_w = 62, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 942, .adv_w = 52, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 950, .adv_w = 75, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 960, .adv_w = 72, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 973, .adv_w = 98, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 988, .adv_w = 62, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 996, .adv_w = 75, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1009, .adv_w = 62, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1017, .adv_w = 51, .box_w = 4, .box_h = 7, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1031, .adv_w = 32, .box_w = 2, .box_h = 7, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1038, .adv_w = 51, .box_w = 4, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1050, .adv_w = 69, .box_w = 4, .box_h = 1, .ofs_x = 0, .ofs_y = 2}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/



/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};

/*-----------------
 *    KERNING
 *----------------*/


/*Pair left and right glyphs for kerning*/
static const uint8_t kern_pair_glyph_ids[] =
{
    7, 10,
    12, 18,
    13, 18,
    13, 75,
    14, 18,
    15, 18,
    15, 21,
    16, 16,
    17, 24,
    17, 34,
    17, 43,
    17, 53,
    17, 55,
    17, 56,
    17, 57,
    17, 58,
    17, 59,
    17, 68,
    17, 69,
    17, 70,
    17, 80,
    17, 82,
    17, 89,
    17, 91,
    21, 18,
    21, 24,
    21, 26,
    22, 15,
    23, 18,
    24, 13,
    24, 15,
    24, 18,
    24, 21,
    24, 23,
    24, 36,
    24, 40,
    24, 48,
    24, 50,
    26, 13,
    26, 15,
    26, 24,
    31, 18,
    34, 36,
    34, 40,
    34, 48,
    34, 50,
    34, 53,
    34, 54,
    34, 55,
    34, 56,
    34, 58,
    34, 66,
    34, 85,
    34, 86,
    34, 87,
    34, 88,
    34, 90,
    35, 53,
    35, 55,
    35, 56,
    35, 57,
    35, 58,
    35, 67,
    35, 68,
    35, 69,
    35, 70,
    35, 72,
    35, 73,
    35, 76,
    35, 77,
    35, 80,
    35, 82,
    35, 89,
    37, 24,
    37, 34,
    37, 43,
    37, 53,
    37, 55,
    37, 56,
    37, 57,
    37, 58,
    37, 59,
    37, 68,
    37, 69,
    37, 70,
    37, 80,
    37, 82,
    37, 89,
    37, 91,
    38, 43,
    38, 68,
    38, 69,
    38, 70,
    38, 72,
    38, 80,
    38, 82,
    38, 86,
    38, 87,
    38, 90,
    39, 34,
    39, 36,
    39, 40,
    39, 43,
    39, 48,
    39, 50,
    39, 52,
    39, 53,
    39, 57,
    39, 66,
    39, 68,
    39, 69,
    39, 70,
    39, 72,
    39, 78,
    39, 79,
    39, 80,
    39, 81,
    39, 82,
    39, 83,
    39, 84,
    39, 86,
    39, 87,
    39, 89,
    39, 91,
    40, 53,
    40, 55,
    40, 56,
    40, 58,
    40, 66,
    43, 34,
    44, 36,
    44, 40,
    44, 43,
    44, 48,
    44, 50,
    44, 52,
    44, 54,
    44, 55,
    44, 56,
    44, 58,
    44, 68,
    44, 69,
    44, 70,
    44, 78,
    44, 79,
    44, 80,
    44, 81,
    44, 82,
    44, 83,
    44, 84,
    44, 85,
    44, 86,
    44, 87,
    44, 88,
    44, 90,
    45, 36,
    45, 40,
    45, 48,
    45, 50,
    45, 53,
    45, 54,
    45, 55,
    45, 56,
    45, 58,
    45, 85,
    45, 87,
    45, 88,
    45, 90,
    45, 91,
    48, 24,
    48, 34,
    48, 43,
    48, 53,
    48, 55,
    48, 56,
    48, 57,
    48, 58,
    48, 59,
    48, 68,
    48, 69,
    48, 70,
    48, 80,
    48, 82,
    48, 89,
    48, 91,
    49, 13,
    49, 15,
    49, 34,
    49, 43,
    49, 56,
    49, 57,
    49, 59,
    49, 66,
    49, 68,
    49, 69,
    49, 70,
    49, 71,
    49, 72,
    49, 80,
    49, 82,
    49, 85,
    49, 86,
    49, 87,
    49, 88,
    49, 90,
    50, 24,
    50, 34,
    50, 43,
    50, 53,
    50, 55,
    50, 56,
    50, 57,
    50, 58,
    50, 59,
    50, 68,
    50, 69,
    50, 70,
    50, 80,
    50, 82,
    50, 89,
    50, 91,
    51, 36,
    51, 40,
    51, 48,
    51, 50,
    51, 53,
    51, 54,
    51, 55,
    51, 56,
    51, 58,
    51, 66,
    51, 68,
    51, 69,
    51, 70,
    51, 80,
    51, 82,
    51, 86,
    52, 57,
    52, 58,
    53, 15,
    53, 34,
    53, 36,
    53, 40,
    53, 43,
    53, 48,
    53, 50,
    53, 53,
    53, 55,
    53, 56,
    53, 58,
    53, 66,
    53, 68,
    53, 69,
    53, 70,
    53, 72,
    53, 78,
    53, 79,
    53, 80,
    53, 81,
    53, 82,
    53, 83,
    53, 84,
    53, 86,
    53, 87,
    53, 88,
    53, 89,
    53, 90,
    53, 91,
    54, 34,
    54, 43,
    54, 52,
    54, 57,
    54, 58,
    54, 89,
    55, 34,
    55, 36,
    55, 40,
    55, 43,
    55, 48,
    55, 50,
    55, 52,
    55, 53,
    55, 66,
    55, 68,
    55, 69,
    55, 70,
    55, 72,
    55, 78,
    55, 79,
    55, 80,
    55, 81,
    55, 82,
    55, 83,
    55, 84,
    55, 86,
    55, 91,
    56, 34,
    56, 36,
    56, 40,
    56, 43,
    56, 48,
    56, 50,
    56, 52,
    56, 53,
    56, 66,
    56, 68,
    56, 69,
    56, 70,
    56, 72,
    56, 78,
    56, 79,
    56, 80,
    56, 81,
    56, 82,
    56, 83,
    56, 86,
    57, 36,
    57, 40,
    57, 48,
    57, 50,
    57, 52,
    57, 54,
    57, 68,
    57, 69,
    57, 70,
    57, 72,
    57, 80,
    57, 82,
    57, 86,
    57, 87,
    57, 88,
    57, 90,
    58, 34,
    58, 36,
    58, 40,
    58, 43,
    58, 48,
    58, 50,
    58, 52,
    58, 53,
    58, 54,
    58, 66,
    58, 68,
    58, 69,
    58, 70,
    58, 72,
    58, 78,
    58, 79,
    58, 80,
    58, 81,
    58, 82,
    58, 83,
    58, 84,
    58, 86,
    58, 87,
    58, 88,
    58, 89,
    58, 90,
    58, 91,
    59, 36,
    59, 40,
    59, 48,
    59, 50,
    59, 68,
    59, 69,
    59, 70,
    59, 80,
    59, 82,
    59, 86,
    59, 87,
    61, 61,
    66, 34,
    66, 36,
    66, 40,
    66, 48,
    66, 50,
    66, 53,
    66, 54,
    66, 55,
    66, 56,
    66, 58,
    66, 66,
    66, 86,
    66, 87,
    66, 88,
    67, 53,
    67, 55,
    67, 56,
    67, 57,
    67, 58,
    67, 59,
    67, 87,
    67, 91,
    68, 53,
    68, 55,
    68, 56,
    68, 57,
    68, 58,
    69, 86,
    70, 53,
    70, 55,
    70, 56,
    70, 57,
    70, 58,
    70, 66,
    70, 72,
    70, 87,
    70, 90,
    71, 34,
    71, 53,
    71, 55,
    71, 56,
    71, 57,
    71, 58,
    71, 59,
    71, 68,
    71, 69,
    71, 70,
    71, 80,
    71, 82,
    71, 85,
    71, 87,
    71, 88,
    71, 91,
    72, 13,
    72, 34,
    72, 36,
    72, 40,
    72, 48,
    72, 50,
    72, 52,
    72, 58,
    72, 66,
    72, 68,
    72, 69,
    72, 70,
    72, 75,
    72, 80,
    72, 82,
    72, 84,
    72, 86,
    73, 53,
    73, 55,
    73, 58,
    73, 87,
    73, 90,
    74, 53,
    75, 53,
    75, 54,
    75, 75,
    76, 36,
    76, 40,
    76, 48,
    76, 50,
    76, 58,
    76, 66,
    76, 67,
    76, 68,
    76, 69,
    76, 70,
    76, 73,
    76, 75,
    76, 76,
    76, 77,
    76, 80,
    76, 82,
    76, 84,
    76, 86,
    77, 36,
    77, 40,
    77, 48,
    77, 50,
    77, 53,
    77, 55,
    77, 56,
    77, 58,
    77, 68,
    77, 69,
    77, 70,
    77, 72,
    77, 75,
    77, 80,
    77, 82,
    77, 85,
    77, 86,
    77, 87,
    77, 88,
    77, 90,
    78, 53,
    78, 55,
    78, 58,
    78, 87,
    78, 90,
    79, 53,
    79, 55,
    79, 58,
    79, 87,
    79, 90,
    80, 53,
    80, 55,
    80, 56,
    80, 57,
    80, 58,
    80, 59,
    80, 87,
    80, 91,
    81, 53,
    81, 55,
    81, 56,
    81, 57,
    81, 58,
    81, 59,
    81, 87,
    81, 91,
    82, 53,
    82, 55,
    82, 58,
    83, 15,
    83, 34,
    83, 53,
    83, 57,
    83, 66,
    83, 68,
    83, 69,
    83, 70,
    83, 72,
    83, 75,
    83, 80,
    83, 82,
    83, 87,
    83, 88,
    84, 36,
    84, 40,
    84, 48,
    84, 50,
    84, 53,
    84, 55,
    84, 57,
    84, 58,
    84, 66,
    84, 89,
    85, 68,
    85, 69,
    85, 70,
    85, 71,
    85, 72,
    85, 80,
    85, 82,
    85, 84,
    85, 88,
    86, 53,
    86, 55,
    86, 56,
    86, 58,
    86, 72,
    87, 34,
    87, 53,
    87, 57,
    87, 58,
    87, 59,
    87, 66,
    87, 68,
    87, 69,
    87, 70,
    87, 72,
    87, 80,
    87, 82,
    87, 84,
    87, 85,
    87, 87,
    88, 34,
    88, 53,
    88, 57,
    88, 58,
    88, 59,
    88, 66,
    88, 84,
    88, 85,
    88, 87,
    89, 36,
    89, 40,
    89, 48,
    89, 50,
    89, 53,
    89, 54,
    89, 58,
    89, 84,
    89, 85,
    89, 86,
    90, 34,
    90, 53,
    90, 57,
    90, 58,
    90, 59,
    90, 68,
    90, 69,
    90, 70,
    90, 72,
    90, 80,
    90, 82,
    90, 84,
    91, 53,
    91, 58,
    91, 68,
    91, 69,
    91, 70,
    91, 80,
    91, 82,
    95, 18
};

/* Kerning between the respective left and right glyphs
 * 4.4 format which needs to scaled with `kern_scale`*/
static const int8_t kern_pair_values[] =
{
    -2, -5, -9, 1, -5, -6, -4, -12,
    -5, -1, -2, -3, -1, -1, -4, -3,
    -2, 1, 1, 1, 1, 1, -1, 0,
    -4, -4, -3, -5, -3, -4, -9, 5,
    -5, -4, -3, -3, -3, -3, -3, -5,
    -4, -4, -1, -1, -1, -1, -6, -1,
    -12, -3, -6, 3, -1, -1, -4, -1,
    -3, -2, -1, -1, -2, -3, 0, 0,
    0, 0, -1, 0, 0, 0, 0, 0,
    0, -5, -1, -2, -3, -1, -1, -4,
    -3, -2, 1, 1, 1, 1, 1, -1,
    0, -1, -1, -1, -1, -1, -1, -1,
    -1, -2, -1, -4, -1, -1, -15, -1,
    -1, -1, 2, -1, -3, -2, -2, -2,
    -1, -1, -1, -2, -1, -2, -1, -1,
    -2, -1, -2, -1, -3, -2, -1, -3,
    2, -2, -4, -4, -1, -4, -4, -1,
    -2, -1, -1, 3, -3, -3, -3, -1,
    -1, -3, -1, -3, -1, -1, 0, -2,
    -1, -2, -3, -1, -1, -1, -1, -13,
    -3, -6, -4, -8, -1, -3, -1, -3,
    3, -5, -1, -2, -3, -1, -1, -4,
    -3, -2, 1, 1, 1, 1, 1, -1,
    0, -13, -13, -5, -10, 1, -2, -2,
    -1, -1, -1, -1, 1, -1, -1, -1,
    2, -1, 1, 2, 1, -5, -1, -2,
    -3, -1, -1, -4, -3, -2, 1, 1,
    1, 1, 1, -1, 0, -1, -1, -1,
    -1, -2, -1, -2, 0, -3, 1, -1,
    -1, -1, -1, -1, -1, -2, -2, -13,
    -6, -3, -3, -8, -3, -3, 4, 1,
    1, 1, -13, -15, -15, -15, -6, -8,
    -8, -15, -3, -15, -8, -13, -15, -1,
    -15, -2, -1, -15, -1, -1, -1, -1,
    -1, -1, -4, -1, -1, -7, -1, -1,
    -1, 1, -2, -3, -3, -3, -3, -2,
    -2, -3, -2, -3, -2, -2, -1, -1,
    -3, -1, -1, -4, -1, -1, -1, 1,
    -1, -2, -2, -2, -3, 0, 0, -2,
    0, -2, 0, -1, -3, -3, -3, -3,
    -2, -1, -2, -2, -2, 0, -2, -2,
    -1, -3, -2, -3, -6, -3, -3, -9,
    -3, -3, -3, 1, -1, -4, -5, -5,
    -5, -5, -3, -3, -5, -3, -5, -3,
    -5, -3, -1, -1, -3, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -12, 3, -3, -3, -3, -3,
    -8, -1, -4, -1, -7, 1, -1, -2,
    -1, -6, -3, -2, -2, -5, -1, -1,
    -1, -4, -2, -1, -1, -4, 2, -6,
    -3, -1, -1, -4, 1, -1, -1, -1,
    -3, 8, 7, 6, 6, 6, 6, -4,
    -4, -4, -4, -4, 0, 1, 0, 1,
    0, -2, -1, -1, -1, -1, -1, -2,
    -1, -3, -3, -3, 1, -3, -3, -1,
    -1, -4, -2, -3, -1, -1, -4, -4,
    -1, 1, -1, -1, -1, -1, -3, -1,
    -1, -3, -3, -3, -1, -1, -1, -1,
    -3, -3, -1, -1, -3, -3, -3, -3,
    -3, -4, -3, -4, -1, -1, -1, -1,
    -2, -1, -1, 0, -1, -3, -2, -2,
    -4, -2, -3, -1, -1, -4, -2, -3,
    -1, -1, -6, -3, -2, -2, -5, -1,
    -1, -1, -6, -3, -2, -2, -5, -1,
    -1, -1, -3, -1, -2, -15, -4, -1,
    -2, -2, -3, -3, -3, -2, -1, -3,
    -3, 6, 6, -1, -1, -1, -1, -6,
    -1, -1, -3, 1, -1, -1, -1, -1,
    -3, -1, -1, -1, 3, 5, -4, -1,
    -1, -2, -1, -3, -1, -3, -1, -3,
    0, -1, -1, -1, -1, -1, -1, -1,
    6, 6, -1, -1, -2, -1, -1, 1,
    -1, 6, 5, -1, -1, -1, -1, -2,
    -1, -3, -1, 6, -1, -3, -1, -3,
    -1, -1, -1, -1, -1, -2, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -5
};

/*Collect the kern pair's data in one place*/
static const lv_font_fmt_txt_kern_pair_t kern_pairs =
{
    .glyph_ids = kern_pair_glyph_ids,
    .values = kern_pair_values,
    .pair_cnt = 609,
    .glyph_ids_size = 0
};

/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = &kern_pairs,
    .kern_scale = 16,
    .cmap_num = 1,
    .bpp = 4,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t ui_font_quicksand_bold_8 = {
#else
lv_font_t ui_font_quicksand_bold_8 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 8,          /*The maximum line height required by the font*/
    .base_line = 2,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 0,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if UI_FONT_QUICKSAND_BOLD_8*/

