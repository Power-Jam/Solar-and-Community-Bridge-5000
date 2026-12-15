/*******************************************************************************
 * Size: 9 px
 * Bpp: 4
 * Opts: --bpp 4 --size 9 --no-compress --font fonts/Quicksand-Bold.ttf --range 32-126 --format lvgl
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

#ifndef UI_FONT_QUICKSAND_BOLD_9
#define UI_FONT_QUICKSAND_BOLD_9 1
#endif

#if UI_FONT_QUICKSAND_BOLD_9

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */

    /* U+0021 "!" */
    0x4a, 0x5b, 0x4a, 0x29, 0x14, 0x4b,

    /* U+0022 "\"" */
    0x87, 0x87, 0xa3, 0xa3, 0x60, 0x70,

    /* U+0023 "#" */
    0x1, 0xb0, 0xa2, 0x3f, 0xff, 0xfd, 0x7, 0x70,
    0xe0, 0xa, 0x43, 0xb0, 0x7f, 0xff, 0xf6, 0xd,
    0x8, 0x50,

    /* U+0024 "$" */
    0x0, 0x83, 0x0, 0x1b, 0xff, 0x60, 0x7b, 0xd9,
    0x60, 0x4e, 0xf9, 0x0, 0x1, 0xff, 0xb0, 0x56,
    0xda, 0xf0, 0x3c, 0xff, 0x50, 0x0, 0xa4, 0x0,
    0x0, 0x0, 0x0,

    /* U+0025 "%" */
    0x5d, 0xb0, 0x2b, 0x0, 0xa4, 0xc2, 0xc3, 0x0,
    0x4c, 0x98, 0xcd, 0x60, 0x0, 0x4c, 0xc2, 0xe0,
    0x1, 0xd2, 0xc1, 0xe0, 0x7, 0x60, 0x5d, 0x70,

    /* U+0026 "&" */
    0x3, 0xde, 0xa0, 0x0, 0xb8, 0x6, 0x0, 0xc,
    0xe1, 0x1, 0x8, 0x96, 0xd9, 0x80, 0xaa, 0x19,
    0xf6, 0x1, 0xbf, 0xd7, 0xd0,

    /* U+0027 "'" */
    0x87, 0xa4, 0x60,

    /* U+0028 "(" */
    0x2, 0xc0, 0xe, 0x40, 0x7a, 0x0, 0xa6, 0x0,
    0xa6, 0x0, 0x7a, 0x0, 0xe, 0x40, 0x2, 0xc0,

    /* U+0029 ")" */
    0xa4, 0x2, 0xe2, 0x7, 0xa0, 0x3d, 0x3, 0xd0,
    0x7a, 0x2e, 0x2a, 0x40,

    /* U+002A "*" */
    0x37, 0x34, 0xe8, 0x27, 0x30,

    /* U+002B "+" */
    0x0, 0xb2, 0x0, 0x0, 0xe4, 0x0, 0x7e, 0xff,
    0xd0, 0x1, 0xf5, 0x0, 0x0, 0xd3, 0x0, 0x0,
    0x0, 0x0,

    /* U+002C "," */
    0x8b, 0x2c, 0x32,

    /* U+002D "-" */
    0x6f, 0xe0, 0x2, 0x10,

    /* U+002E "." */
    0x1, 0x6a,

    /* U+002F "/" */
    0x0, 0x0, 0x50, 0x0, 0x6a, 0x0, 0xd, 0x20,
    0x5, 0xa0, 0x0, 0xd3, 0x0, 0x5b, 0x0, 0xc,
    0x30, 0x4, 0xb0, 0x0, 0x94, 0x0, 0x0,

    /* U+0030 "0" */
    0x9, 0xfd, 0x30, 0x5e, 0x38, 0xe0, 0x99, 0x1,
    0xf2, 0x99, 0x1, 0xf2, 0x5e, 0x38, 0xe0, 0x9,
    0xfd, 0x30,

    /* U+0031 "1" */
    0x2b, 0xa9, 0xcb, 0x7, 0xb0, 0x7b, 0x7, 0xb0,
    0x5a,

    /* U+0032 "2" */
    0x1a, 0xfb, 0x14, 0x81, 0xc6, 0x0, 0xd, 0x40,
    0x9, 0xa0, 0x9, 0xc0, 0x4, 0xff, 0xf7,

    /* U+0033 "3" */
    0x8f, 0xff, 0x10, 0x2d, 0x50, 0xc, 0xfb, 0x0,
    0x1, 0xd5, 0x12, 0xd, 0x44, 0xee, 0x80,

    /* U+0034 "4" */
    0x0, 0x4e, 0x0, 0x3, 0xdf, 0x0, 0x2d, 0x2f,
    0x0, 0xcf, 0xff, 0xf0, 0x0, 0xf, 0x0, 0x0,
    0xd, 0x0,

    /* U+0035 "5" */
    0x1f, 0xff, 0x64, 0xb0, 0x0, 0x6f, 0xda, 0x1,
    0x42, 0xb8, 0x12, 0x1b, 0x83, 0xde, 0xa1,

    /* U+0036 "6" */
    0x1, 0xac, 0x0, 0xd8, 0x0, 0x5f, 0xda, 0x8,
    0xc2, 0xb8, 0x6b, 0x1a, 0x90, 0xaf, 0xb1,

    /* U+0037 "7" */
    0x5f, 0xff, 0x90, 0x0, 0xd4, 0x0, 0x5c, 0x0,
    0xd, 0x50, 0x5, 0xd0, 0x0, 0xa5, 0x0,

    /* U+0038 "8" */
    0x1b, 0xfb, 0x16, 0xc1, 0xd5, 0x1f, 0xee, 0x8,
    0x90, 0xb7, 0x8a, 0x1b, 0x71, 0xbf, 0xa0,

    /* U+0039 "9" */
    0xa, 0xfb, 0x6, 0xc1, 0xa7, 0x7a, 0x9, 0xa1,
    0xdf, 0xf7, 0x0, 0x6d, 0x0, 0x9b, 0x20,

    /* U+003A ":" */
    0x4b, 0x2, 0x0, 0x2, 0x4b,

    /* U+003B ";" */
    0x1e, 0x0, 0x20, 0x0, 0x0, 0x0, 0x4e, 0x10,
    0xc1, 0x14, 0x0,

    /* U+003C "<" */
    0x0, 0x18, 0x10, 0x6e, 0x80, 0xbf, 0x30, 0x2,
    0xad, 0x40, 0x0, 0x4d, 0x20,

    /* U+003D "=" */
    0x6e, 0xee, 0xd0, 0x1, 0x11, 0x10, 0x6e, 0xee,
    0xe0, 0x1, 0x11, 0x10,

    /* U+003E ">" */
    0x46, 0x0, 0x2, 0xcc, 0x30, 0x0, 0x7f, 0x50,
    0x6e, 0x91, 0x6c, 0x20, 0x0,

    /* U+003F "?" */
    0x4d, 0xf7, 0x5, 0x43, 0xe3, 0x0, 0xd, 0x40,
    0x6e, 0xa0, 0x8, 0x60, 0x0, 0x11, 0x0, 0x8,
    0x70, 0x0,

    /* U+0040 "@" */
    0x0, 0x4b, 0xcb, 0xb4, 0x0, 0xa8, 0xbd, 0xd4,
    0xb2, 0x58, 0x88, 0xf, 0x26, 0x49, 0x2b, 0x44,
    0xf0, 0xb0, 0x83, 0x4b, 0x7b, 0xa3, 0x2, 0xb1,
    0x0, 0x40, 0x0, 0x3, 0xab, 0xb7, 0x0, 0x0,

    /* U+0041 "A" */
    0x0, 0x0, 0x0, 0x0, 0xa7, 0x0, 0x2, 0xde,
    0x0, 0x9, 0x5a, 0x50, 0x1f, 0xff, 0xf0, 0x79,
    0x22, 0xd4, 0xc1, 0x0, 0x58,

    /* U+0042 "B" */
    0x4f, 0xff, 0xc0, 0x5d, 0x13, 0xf1, 0x5f, 0xff,
    0xd0, 0x5d, 0x0, 0xc6, 0x5d, 0x11, 0xc6, 0x4f,
    0xff, 0xb0,

    /* U+0043 "C" */
    0x4, 0xcf, 0xd2, 0x3f, 0x62, 0x41, 0x8a, 0x0,
    0x0, 0x8a, 0x0, 0x0, 0x3f, 0x62, 0x41, 0x4,
    0xcf, 0xd2,

    /* U+0044 "D" */
    0x4f, 0xff, 0xb1, 0x5, 0xd1, 0x1a, 0xb0, 0x5c,
    0x0, 0x2f, 0x5, 0xc0, 0x2, 0xf0, 0x5c, 0x11,
    0xab, 0x4, 0xff, 0xfc, 0x10,

    /* U+0045 "E" */
    0x4f, 0xff, 0xa5, 0xd1, 0x10, 0x5f, 0xfe, 0x35,
    0xd2, 0x10, 0x5c, 0x11, 0x4, 0xff, 0xfa,

    /* U+0046 "F" */
    0x4f, 0xff, 0x95, 0xd1, 0x10, 0x5f, 0xee, 0x25,
    0xd1, 0x10, 0x5c, 0x0, 0x4, 0xa0, 0x0,

    /* U+0047 "G" */
    0x3, 0xcf, 0xd4, 0x2f, 0x72, 0x30, 0x8a, 0x8,
    0xfb, 0x8a, 0x0, 0x6d, 0x2f, 0x72, 0x7d, 0x3,
    0xcf, 0xd5,

    /* U+0048 "H" */
    0x4b, 0x0, 0x3b, 0x5c, 0x0, 0x5c, 0x5f, 0xee,
    0xff, 0x5e, 0x11, 0x7d, 0x5c, 0x0, 0x5c, 0x4b,
    0x0, 0x4b,

    /* U+0049 "I" */
    0x4b, 0x5c, 0x5c, 0x5c, 0x5c, 0x4b,

    /* U+004A "J" */
    0x0, 0xb, 0x30, 0x0, 0xd4, 0x0, 0xd, 0x40,
    0x0, 0xd4, 0x45, 0x3f, 0x33, 0xdf, 0x70,

    /* U+004B "K" */
    0x4b, 0x0, 0x97, 0x5c, 0xa, 0xb0, 0x5d, 0xce,
    0x0, 0x5f, 0xbf, 0x30, 0x5d, 0x7, 0xe1, 0x4b,
    0x0, 0x97,

    /* U+004C "L" */
    0x4b, 0x0, 0x5, 0xc0, 0x0, 0x5c, 0x0, 0x5,
    0xc0, 0x0, 0x5d, 0x11, 0x4, 0xff, 0xf9,

    /* U+004D "M" */
    0x4d, 0x0, 0x7, 0x95, 0xf9, 0x3, 0xfb, 0x5c,
    0xe5, 0xdb, 0xb5, 0xb5, 0xfa, 0x6b, 0x5b, 0x7,
    0x16, 0xb4, 0x90, 0x0, 0x59,

    /* U+004E "N" */
    0x4d, 0x10, 0xd, 0x5f, 0xb0, 0xf, 0x5b, 0xc9,
    0xf, 0x5a, 0x1e, 0x7f, 0x5a, 0x3, 0xff, 0x49,
    0x0, 0x5d,

    /* U+004F "O" */
    0x4, 0xdf, 0xc3, 0x3, 0xf6, 0x28, 0xe1, 0x8a,
    0x0, 0xd, 0x58, 0xa0, 0x0, 0xd5, 0x3f, 0x62,
    0x8e, 0x10, 0x4d, 0xfc, 0x30,

    /* U+0050 "P" */
    0x4f, 0xff, 0x50, 0x5b, 0x14, 0xe0, 0x5b, 0x2,
    0xf0, 0x5f, 0xef, 0x70, 0x5b, 0x11, 0x0, 0x4a,
    0x0, 0x0,

    /* U+0051 "Q" */
    0x4, 0xdf, 0xc3, 0x0, 0x3f, 0x62, 0x8e, 0x10,
    0x8a, 0x0, 0xd, 0x50, 0x8a, 0x0, 0xd, 0x50,
    0x3f, 0x62, 0x8e, 0x10, 0x4, 0xdf, 0xd3, 0x0,
    0x4, 0xee, 0x41, 0x90, 0x2, 0x45, 0xdf, 0x80,

    /* U+0052 "R" */
    0x4f, 0xff, 0xc1, 0x5d, 0x11, 0xc8, 0x5c, 0x0,
    0xb7, 0x5f, 0xff, 0xf0, 0x5c, 0x0, 0xc5, 0x3b,
    0x0, 0x8a, 0x0, 0x0, 0x3,

    /* U+0053 "S" */
    0x1b, 0xfd, 0x60, 0x7b, 0x13, 0x60, 0x4e, 0x84,
    0x0, 0x1, 0x5b, 0xb0, 0x56, 0x15, 0xf0, 0x3c,
    0xfd, 0x50,

    /* U+0054 "T" */
    0x9f, 0xff, 0xf3, 0x1, 0xd7, 0x0, 0x0, 0xc6,
    0x0, 0x0, 0xc6, 0x0, 0x0, 0xc6, 0x0, 0x0,
    0xa5, 0x0,

    /* U+0055 "U" */
    0x4b, 0x0, 0x49, 0x5c, 0x0, 0x5a, 0x5c, 0x0,
    0x5a, 0x5d, 0x0, 0x6a, 0x2f, 0x53, 0xc7, 0x5,
    0xef, 0x90,

    /* U+0056 "V" */
    0x95, 0x0, 0x4b, 0x5d, 0x0, 0xb6, 0xe, 0x41,
    0xe0, 0x7, 0xb8, 0x80, 0x0, 0xff, 0x10, 0x0,
    0x89, 0x0,

    /* U+0057 "W" */
    0xb4, 0x0, 0x0, 0xc, 0x38, 0xa0, 0x4c, 0x2,
    0xf1, 0x3f, 0xb, 0xf4, 0x8a, 0x0, 0xd8, 0xe7,
    0xae, 0x50, 0x7, 0xf7, 0xf, 0xf0, 0x0, 0x2e,
    0x10, 0x89, 0x0,

    /* U+0058 "X" */
    0x79, 0x0, 0x95, 0x1d, 0x67, 0xc0, 0x2, 0xff,
    0x10, 0x2, 0xfe, 0x10, 0xd, 0x58, 0xc0, 0x78,
    0x0, 0xa5,

    /* U+0059 "Y" */
    0xb5, 0x0, 0xd2, 0x4f, 0x2a, 0xa0, 0x7, 0xfd,
    0x0, 0x0, 0xd5, 0x0, 0x0, 0xd4, 0x0, 0x0,
    0xb2, 0x0,

    /* U+005A "Z" */
    0x2f, 0xff, 0xf5, 0x0, 0x19, 0xc0, 0x0, 0x5e,
    0x10, 0x3, 0xe3, 0x0, 0x1e, 0x61, 0x0, 0x8f,
    0xff, 0xf4,

    /* U+005B "[" */
    0x3f, 0xe5, 0x4c, 0x0, 0x4c, 0x0, 0x4c, 0x0,
    0x4c, 0x0, 0x4c, 0x0, 0x4c, 0x0, 0x3f, 0xe5,

    /* U+005C "\\" */
    0x40, 0x0, 0x8, 0x70, 0x0, 0x1e, 0x0, 0x0,
    0x97, 0x0, 0x1, 0xe0, 0x0, 0x9, 0x60, 0x0,
    0x2d, 0x0, 0x0, 0xa6, 0x0, 0x2, 0xa0,

    /* U+005D "]" */
    0x9e, 0xe0, 0x1f, 0x1, 0xf0, 0x1f, 0x1, 0xf0,
    0x1f, 0x1, 0xf9, 0xee,

    /* U+005E "^" */
    0x0, 0x63, 0x0, 0x6, 0xfe, 0x10, 0x1f, 0x4b,
    0x90, 0x69, 0x1, 0xe0,

    /* U+005F "_" */
    0x5d, 0xdd, 0xda,

    /* U+0060 "`" */
    0x50, 0x6b,

    /* U+0061 "a" */
    0xa, 0xfb, 0xe0, 0x7c, 0x16, 0xf1, 0x97, 0x0,
    0xf1, 0x7b, 0x5, 0xf1, 0xa, 0xfb, 0xe0,

    /* U+0062 "b" */
    0x59, 0x0, 0x0, 0x6a, 0x0, 0x0, 0x6d, 0xde,
    0x50, 0x6e, 0x23, 0xf1, 0x6a, 0x0, 0xc4, 0x6f,
    0x23, 0xf1, 0x5c, 0xde, 0x50,

    /* U+0063 "c" */
    0x9, 0xfd, 0x36, 0xc1, 0x31, 0x97, 0x0, 0x7,
    0xc1, 0x21, 0xa, 0xfd, 0x30,

    /* U+0064 "d" */
    0x0, 0x0, 0xd0, 0x0, 0x0, 0xf1, 0xa, 0xfb,
    0xf1, 0x7c, 0x16, 0xf1, 0x97, 0x0, 0xf1, 0x7b,
    0x5, 0xf1, 0xa, 0xfb, 0xe0,

    /* U+0065 "e" */
    0x9, 0xfc, 0x16, 0xb1, 0x8b, 0xcf, 0xee, 0xc7,
    0xc1, 0x22, 0x9, 0xfe, 0x50,

    /* U+0066 "f" */
    0x4, 0xeb, 0xb, 0x70, 0x9f, 0xf8, 0xb, 0x50,
    0xb, 0x50, 0xb, 0x50, 0xa, 0x40,

    /* U+0067 "g" */
    0xa, 0xfb, 0xd1, 0x6c, 0x15, 0xf2, 0x97, 0x0,
    0xe2, 0x6c, 0x15, 0xf2, 0xa, 0xfb, 0xf2, 0x4,
    0x3, 0xf0, 0xc, 0xfd, 0x60,

    /* U+0068 "h" */
    0x59, 0x0, 0x6, 0xa0, 0x0, 0x6c, 0xde, 0x36,
    0xd1, 0x99, 0x6a, 0x6, 0xa6, 0xa0, 0x6b, 0x59,
    0x4, 0x90,

    /* U+0069 "i" */
    0x68, 0x68, 0x79, 0x79, 0x79, 0x68,

    /* U+006A "j" */
    0x3, 0xb0, 0x3b, 0x4, 0xc0, 0x4c, 0x4, 0xc0,
    0x4c, 0x7, 0xb1, 0xe4,

    /* U+006B "k" */
    0x3a, 0x0, 0x5, 0xc0, 0x0, 0x5c, 0x9, 0x75,
    0xc9, 0xb0, 0x5f, 0xf4, 0x5, 0xe6, 0xf2, 0x3a,
    0x7, 0x90,

    /* U+006C "l" */
    0x3a, 0x5c, 0x5c, 0x5c, 0x5c, 0x5c, 0x3a,

    /* U+006D "m" */
    0x5b, 0xde, 0x5c, 0xe4, 0x6d, 0x19, 0xe1, 0x8a,
    0x6a, 0x6, 0xb0, 0x5b, 0x6a, 0x6, 0xb0, 0x5b,
    0x59, 0x4, 0x90, 0x4a,

    /* U+006E "n" */
    0x5b, 0xdf, 0x46, 0xd1, 0x7b, 0x6a, 0x4, 0xc6,
    0xa0, 0x4c, 0x59, 0x3, 0xa0,

    /* U+006F "o" */
    0x8, 0xfd, 0x40, 0x6d, 0x14, 0xf1, 0x97, 0x0,
    0xe3, 0x6c, 0x14, 0xf1, 0x9, 0xfe, 0x40,

    /* U+0070 "p" */
    0x5b, 0xde, 0x50, 0x6e, 0x23, 0xf1, 0x6a, 0x0,
    0xc4, 0x6f, 0x23, 0xf1, 0x6e, 0xde, 0x50, 0x6a,
    0x0, 0x0, 0x59, 0x0, 0x0,

    /* U+0071 "q" */
    0xa, 0xfc, 0xf0, 0x7b, 0x5, 0xf1, 0x97, 0x0,
    0xf1, 0x7c, 0x16, 0xf1, 0xa, 0xfb, 0xf1, 0x0,
    0x0, 0xf1, 0x0, 0x0, 0xd0,

    /* U+0072 "r" */
    0x5c, 0xe8, 0x6e, 0x10, 0x6a, 0x0, 0x6a, 0x0,
    0x59, 0x0,

    /* U+0073 "s" */
    0x2d, 0xe8, 0x8, 0x90, 0x50, 0x2b, 0xe6, 0x6,
    0x22, 0xf0, 0x5d, 0xd7, 0x0,

    /* U+0074 "t" */
    0x0, 0x0, 0xe, 0x10, 0xbf, 0xf2, 0xf, 0x20,
    0xf, 0x20, 0xf, 0x20, 0xa, 0xe1,

    /* U+0075 "u" */
    0x59, 0x4, 0x96, 0xa0, 0x6b, 0x6a, 0x6, 0xb5,
    0xd1, 0x99, 0xa, 0xfc, 0x20,

    /* U+0076 "v" */
    0x95, 0x3, 0xa5, 0xc0, 0xa6, 0xe, 0x5e, 0x0,
    0x8f, 0x80, 0x1, 0xe1, 0x0, 0x0, 0x0,

    /* U+0077 "w" */
    0x95, 0x2, 0x6, 0x87, 0xb2, 0xf1, 0xc5, 0x1f,
    0x9e, 0x9f, 0x0, 0xbf, 0x4f, 0xa0, 0x5, 0xb0,
    0xc4, 0x0, 0x0, 0x0, 0x0,

    /* U+0078 "x" */
    0xb5, 0xc, 0x14, 0xfc, 0x90, 0xb, 0xf1, 0x3,
    0xec, 0xa0, 0xa5, 0x1d, 0x20,

    /* U+0079 "y" */
    0x59, 0x4, 0x96, 0xa0, 0x6b, 0x6a, 0x6, 0xb5,
    0xd1, 0x9b, 0x1c, 0xfd, 0xb0, 0x20, 0xa9, 0x1e,
    0xfb, 0x10,

    /* U+007A "z" */
    0x8f, 0xff, 0x0, 0xc, 0x90, 0x7, 0xc0, 0x3,
    0xf2, 0x0, 0xaf, 0xff, 0x0,

    /* U+007B "{" */
    0x0, 0x63, 0x8, 0xa0, 0xa, 0x50, 0xc, 0x40,
    0xbc, 0x0, 0xc, 0x40, 0xa, 0x50, 0x9, 0x70,
    0x2, 0xd5,

    /* U+007C "|" */
    0x13, 0x6a, 0x6a, 0x6a, 0x6a, 0x6a, 0x6a, 0x6a,
    0x59,

    /* U+007D "}" */
    0x8b, 0x0, 0xc, 0x40, 0xb, 0x50, 0x3, 0xf5,
    0xa, 0x60, 0xb, 0x40, 0xd, 0x30, 0xa9, 0x0,

    /* U+007E "~" */
    0x5f, 0x86, 0x46, 0x49, 0xf3
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 40, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 0, .adv_w = 38, .box_w = 2, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 6, .adv_w = 62, .box_w = 4, .box_h = 3, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 12, .adv_w = 100, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 30, .adv_w = 86, .box_w = 6, .box_h = 9, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 57, .adv_w = 118, .box_w = 8, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 81, .adv_w = 102, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 102, .adv_w = 31, .box_w = 2, .box_h = 3, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 105, .adv_w = 51, .box_w = 4, .box_h = 8, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 121, .adv_w = 51, .box_w = 3, .box_h = 8, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 133, .adv_w = 52, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 138, .adv_w = 83, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 156, .adv_w = 40, .box_w = 2, .box_h = 3, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 159, .adv_w = 57, .box_w = 4, .box_h = 2, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 163, .adv_w = 36, .box_w = 2, .box_h = 2, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 165, .adv_w = 82, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 188, .adv_w = 88, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 206, .adv_w = 56, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 215, .adv_w = 82, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 230, .adv_w = 77, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 245, .adv_w = 85, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 263, .adv_w = 83, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 278, .adv_w = 80, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 293, .adv_w = 79, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 308, .adv_w = 79, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 323, .adv_w = 82, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 338, .adv_w = 39, .box_w = 2, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 343, .adv_w = 42, .box_w = 3, .box_h = 7, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 354, .adv_w = 76, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 367, .adv_w = 89, .box_w = 6, .box_h = 4, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 379, .adv_w = 76, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 392, .adv_w = 76, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 410, .adv_w = 139, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 442, .adv_w = 92, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 463, .adv_w = 94, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 481, .adv_w = 90, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 499, .adv_w = 103, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 520, .adv_w = 82, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 535, .adv_w = 81, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 550, .adv_w = 100, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 568, .adv_w = 104, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 586, .adv_w = 40, .box_w = 2, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 592, .adv_w = 79, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 607, .adv_w = 94, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 625, .adv_w = 81, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 640, .adv_w = 118, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 661, .adv_w = 106, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 679, .adv_w = 109, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 700, .adv_w = 87, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 718, .adv_w = 109, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 750, .adv_w = 99, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 771, .adv_w = 86, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 789, .adv_w = 90, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 807, .adv_w = 102, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 825, .adv_w = 98, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 843, .adv_w = 136, .box_w = 9, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 870, .adv_w = 94, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 888, .adv_w = 86, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 906, .adv_w = 93, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 924, .adv_w = 59, .box_w = 4, .box_h = 8, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 940, .adv_w = 82, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 963, .adv_w = 59, .box_w = 3, .box_h = 8, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 975, .adv_w = 89, .box_w = 6, .box_h = 4, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 987, .adv_w = 101, .box_w = 6, .box_h = 1, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 990, .adv_w = 37, .box_w = 2, .box_h = 2, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 992, .adv_w = 90, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1007, .adv_w = 90, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1028, .adv_w = 75, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1041, .adv_w = 90, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1062, .adv_w = 85, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1075, .adv_w = 63, .box_w = 4, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1089, .adv_w = 92, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1110, .adv_w = 84, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1128, .adv_w = 34, .box_w = 2, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1134, .adv_w = 40, .box_w = 3, .box_h = 8, .ofs_x = -1, .ofs_y = -2},
    {.bitmap_index = 1146, .adv_w = 82, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1164, .adv_w = 39, .box_w = 2, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1171, .adv_w = 133, .box_w = 8, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1191, .adv_w = 86, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1204, .adv_w = 90, .box_w = 6, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1219, .adv_w = 90, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1240, .adv_w = 90, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1261, .adv_w = 62, .box_w = 4, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1271, .adv_w = 69, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1284, .adv_w = 59, .box_w = 4, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1298, .adv_w = 85, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1311, .adv_w = 81, .box_w = 5, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1326, .adv_w = 111, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1347, .adv_w = 70, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1360, .adv_w = 85, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1378, .adv_w = 70, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1391, .adv_w = 58, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1409, .adv_w = 36, .box_w = 2, .box_h = 9, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 1418, .adv_w = 58, .box_w = 4, .box_h = 8, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1434, .adv_w = 78, .box_w = 5, .box_h = 2, .ofs_x = 0, .ofs_y = 2}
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
    -2, -6, -10, 1, -6, -7, -4, -13,
    -6, -1, -2, -3, -2, -1, -4, -4,
    -2, 1, 1, 1, 1, 1, -1, 0,
    -4, -4, -3, -6, -3, -4, -10, 6,
    -6, -4, -3, -3, -3, -3, -3, -6,
    -4, -4, -1, -1, -1, -1, -7, -1,
    -13, -3, -6, 3, -1, -1, -4, -1,
    -4, -2, -1, -1, -2, -3, 0, 0,
    0, 0, -1, 0, 0, 0, 0, 0,
    0, -6, -1, -2, -3, -2, -1, -4,
    -4, -2, 1, 1, 1, 1, 1, -1,
    0, -1, -1, -1, -1, -1, -1, -1,
    -1, -2, -1, -5, -1, -1, -17, -1,
    -1, -1, 2, -1, -3, -2, -2, -2,
    -1, -1, -1, -2, -1, -2, -1, -1,
    -2, -1, -2, -1, -4, -2, -1, -3,
    2, -2, -4, -4, -1, -4, -4, -1,
    -2, -1, -1, 3, -3, -3, -3, -1,
    -1, -3, -1, -3, -1, -1, 0, -2,
    -1, -2, -3, -1, -1, -1, -1, -14,
    -3, -7, -4, -9, -1, -3, -1, -3,
    3, -6, -1, -2, -3, -2, -1, -4,
    -4, -2, 1, 1, 1, 1, 1, -1,
    0, -14, -14, -6, -11, 1, -2, -2,
    -1, -1, -1, -1, 1, -1, -1, -1,
    2, -1, 1, 2, 1, -6, -1, -2,
    -3, -2, -1, -4, -4, -2, 1, 1,
    1, 1, 1, -1, 0, -1, -1, -1,
    -1, -2, -1, -2, 0, -3, 1, -1,
    -1, -1, -1, -1, -1, -2, -2, -14,
    -7, -3, -3, -9, -3, -3, 4, 1,
    1, 1, -14, -17, -17, -17, -6, -9,
    -9, -17, -3, -17, -9, -14, -17, -1,
    -17, -2, -1, -17, -1, -1, -1, -1,
    -1, -1, -5, -2, -2, -8, -2, -2,
    -1, 1, -2, -3, -3, -3, -3, -2,
    -2, -3, -2, -3, -2, -2, -1, -1,
    -3, -1, -1, -4, -1, -1, -1, 1,
    -1, -2, -2, -2, -3, 0, 0, -2,
    0, -2, 0, -1, -4, -4, -4, -4,
    -2, -1, -2, -2, -2, 0, -2, -2,
    -1, -4, -2, -3, -6, -4, -4, -10,
    -4, -4, -4, 1, -1, -5, -6, -6,
    -6, -5, -3, -3, -6, -3, -6, -3,
    -5, -3, -1, -1, -3, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -13, 3, -3, -3, -3, -3,
    -9, -1, -4, -1, -8, 1, -1, -2,
    -1, -7, -3, -2, -2, -6, -1, -1,
    -1, -4, -2, -1, -1, -5, 2, -6,
    -3, -1, -1, -5, 1, -1, -1, -1,
    -3, 9, 8, 7, 7, 7, 7, -4,
    -4, -4, -4, -4, 0, 1, 0, 1,
    0, -2, -1, -1, -1, -1, -1, -2,
    -1, -3, -3, -3, 1, -3, -3, -1,
    -1, -4, -2, -4, -1, -1, -4, -4,
    -1, 1, -1, -1, -1, -1, -3, -1,
    -1, -3, -3, -3, -1, -1, -1, -1,
    -3, -3, -1, -1, -3, -3, -3, -3,
    -4, -4, -3, -4, -1, -1, -1, -1,
    -2, -1, -1, 0, -1, -4, -2, -2,
    -4, -2, -4, -1, -1, -4, -2, -4,
    -1, -1, -7, -3, -2, -2, -6, -1,
    -1, -1, -7, -3, -2, -2, -6, -1,
    -1, -1, -3, -1, -2, -17, -4, -1,
    -2, -2, -3, -3, -3, -2, -1, -3,
    -3, 7, 7, -1, -1, -1, -1, -6,
    -1, -1, -3, 1, -1, -1, -1, -1,
    -4, -1, -1, -1, 3, 6, -4, -1,
    -1, -2, -1, -4, -1, -4, -1, -3,
    0, -1, -1, -1, -1, -1, -1, -1,
    7, 7, -1, -1, -2, -1, -1, 1,
    -1, 7, 6, -1, -1, -1, -1, -2,
    -1, -3, -1, 7, -1, -4, -1, -3,
    -1, -1, -1, -1, -1, -2, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -6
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
const lv_font_t ui_font_quicksand_bold_9 = {
#else
lv_font_t ui_font_quicksand_bold_9 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 10,          /*The maximum line height required by the font*/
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



#endif /*#if UI_FONT_QUICKSAND_BOLD_9*/

