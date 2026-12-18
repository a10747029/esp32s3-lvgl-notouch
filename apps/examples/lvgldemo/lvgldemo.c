#include <nuttx/config.h>
#include <nuttx/lcd/lcd_dev.h>

#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <lvgl/lvgl.h>

/*******************************************************************************
 * Size: 16 px
 * Bpp: 1
 * Opts: --bpp 1 --size 16 --no-compress --stride 1 --align 1 --font 安卓幼圆字体.ttf --symbols 枪车辆需求充电信息时间分钟允许最大电流池类型磷酸铁锂量功率详情停止:B --format lvgl -o my_chinese_16.c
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
    #include "lvgl/lvgl.h"
#endif



#ifndef MY_CHINESE_16
#define MY_CHINESE_16 1
#endif

#if MY_CHINESE_16

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+003A ":" */
    0xf0, 0xf,

    /* U+0042 "B" */
    0xfc, 0x8d, 0xa, 0x14, 0x6f, 0x91, 0xa1, 0x42,
    0x85, 0x1f, 0xe0,

    /* U+4FE1 "信" */
    0x10, 0x0, 0x10, 0x80, 0x10, 0x40, 0x2f, 0xfe,
    0x20, 0x0, 0x27, 0xfc, 0x60, 0x0, 0x60, 0x0,
    0xe7, 0xfc, 0xa0, 0x0, 0x27, 0xfc, 0x24, 0x4,
    0x24, 0x4, 0x24, 0x4, 0x24, 0x4, 0x27, 0xfc,
    0x0, 0x0,

    /* U+505C "停" */
    0x0, 0x0, 0x21, 0x80, 0xff, 0xf9, 0x0, 0x2,
    0x7f, 0xc4, 0x80, 0x99, 0x1, 0x33, 0xfe, 0xe7,
    0xfd, 0x50, 0x4, 0xbf, 0xf9, 0x2, 0x12, 0x4,
    0x4, 0x8, 0x8, 0xf0, 0x10, 0x40,

    /* U+5141 "允" */
    0x0, 0x0, 0x10, 0x0, 0x80, 0x2, 0x10, 0x10,
    0x20, 0x80, 0x47, 0xff, 0x82, 0x23, 0x8, 0x84,
    0x22, 0x0, 0x88, 0x4, 0x21, 0x10, 0x84, 0x82,
    0x16, 0x8, 0x60, 0x3e,

    /* U+5145 "充" */
    0x1, 0x0, 0x1, 0x80, 0x7f, 0xfe, 0x2, 0x20,
    0x6, 0x10, 0xc, 0x18, 0x18, 0x8, 0x3f, 0xfc,
    0x6, 0x46, 0x4, 0x40, 0x4, 0x40, 0x4, 0x42,
    0x8, 0x42, 0x18, 0x42, 0x60, 0x7c,

    /* U+5206 "分" */
    0x4, 0x40, 0x4, 0x20, 0xc, 0x30, 0x8, 0x10,
    0x10, 0x8, 0x30, 0xc, 0xdf, 0xfa, 0x2, 0x9,
    0x6, 0x8, 0x4, 0x8, 0x4, 0x8, 0xc, 0x8,
    0x18, 0x8, 0x31, 0x10, 0xc1, 0xf0,

    /* U+529F "功" */
    0x0, 0x0, 0x0, 0x41, 0xf8, 0x80, 0x9f, 0xf1,
    0x2, 0x22, 0x4, 0x44, 0x8, 0x88, 0x11, 0x10,
    0x42, 0x20, 0x84, 0x41, 0x8, 0x94, 0x11, 0xd8,
    0x2f, 0x60, 0xd1, 0x81, 0x6, 0x3e,

    /* U+578B "型" */
    0x0, 0x2, 0x7f, 0xd2, 0x11, 0x12, 0x11, 0x12,
    0x7f, 0xd2, 0x11, 0x12, 0x11, 0x12, 0x31, 0x12,
    0x61, 0x2, 0x41, 0x9e, 0x0, 0x80, 0x3f, 0xfc,
    0x0, 0x80, 0x0, 0x80, 0x7f, 0xff,

    /* U+5927 "大" */
    0x1, 0x0, 0x1, 0x0, 0x1, 0x0, 0x1, 0x0,
    0xff, 0xfe, 0x1, 0x0, 0x1, 0x80, 0x3, 0x80,
    0x2, 0x80, 0x2, 0x40, 0x6, 0x40, 0xc, 0x20,
    0x18, 0x10, 0x30, 0x8, 0xe0, 0x6,

    /* U+606F "息" */
    0x0, 0x0, 0x1, 0x80, 0x3f, 0xfc, 0x20, 0x4,
    0x3f, 0xfc, 0x20, 0x4, 0x3f, 0xfc, 0x20, 0x4,
    0x3f, 0xfc, 0x4, 0x88, 0x34, 0x84, 0x24, 0xce,
    0x64, 0x4a, 0x44, 0xb, 0x7, 0xf0,

    /* U+60C5 "情" */
    0x0, 0x0, 0x20, 0x40, 0x27, 0xfe, 0x20, 0x40,
    0x77, 0xfc, 0xf0, 0x40, 0xb7, 0xfe, 0xb8, 0x0,
    0xa7, 0xfc, 0xa4, 0x4, 0x27, 0xfc, 0x24, 0x4,
    0x27, 0xfc, 0x24, 0x4, 0x24, 0x4, 0x24, 0x3c,
    0x0, 0x0,

    /* U+65F6 "时" */
    0x0, 0x10, 0xf0, 0x22, 0x20, 0x44, 0x7f, 0xf8,
    0x81, 0x11, 0x2, 0x22, 0xc4, 0x7c, 0xc8, 0x88,
    0x91, 0x11, 0xa2, 0x21, 0x44, 0x40, 0x88, 0x81,
    0x11, 0x22, 0x3e, 0x3c, 0x0,

    /* U+6700 "最" */
    0x1f, 0xf8, 0x20, 0x8, 0x3f, 0xf8, 0x20, 0x8,
    0x3f, 0xf8, 0x0, 0x0, 0xff, 0xfe, 0x21, 0x0,
    0x3f, 0xfc, 0x21, 0x64, 0x3f, 0x28, 0x21, 0x18,
    0x3f, 0xb8, 0x71, 0x6e, 0x1, 0x82, 0x0, 0x0,

    /* U+67AA "枪" */
    0x10, 0x20, 0x10, 0x70, 0x10, 0xd0, 0x7c, 0x88,
    0x11, 0x6, 0x3e, 0x3, 0x39, 0xfc, 0x3d, 0x4,
    0x75, 0x4, 0x51, 0x4, 0x91, 0x4, 0x11, 0x3c,
    0x11, 0x1, 0x11, 0x3, 0x11, 0xfe, 0x0, 0x0,

    /* U+6B62 "止" */
    0x0, 0x80, 0x0, 0x80, 0x0, 0x80, 0x10, 0x80,
    0x10, 0x80, 0x10, 0xfc, 0x10, 0x80, 0x10, 0x80,
    0x10, 0x80, 0x10, 0x80, 0x10, 0x80, 0x10, 0x80,
    0x10, 0x80, 0x10, 0x80, 0x7f, 0xff,

    /* U+6C42 "求" */
    0x1, 0x0, 0x2, 0xe0, 0x4, 0x67, 0xff, 0xf0,
    0x10, 0xc, 0x20, 0xc8, 0x63, 0x8, 0xcc, 0xb,
    0xf0, 0xe, 0x80, 0x34, 0x80, 0xc9, 0x83, 0x11,
    0x8d, 0x21, 0x83, 0xc0, 0x80,

    /* U+6C60 "池" */
    0x0, 0x0, 0x0, 0x81, 0x11, 0x1, 0xa2, 0x61,
    0x47, 0xc0, 0xf9, 0xa7, 0x93, 0x3a, 0x26, 0x34,
    0x4c, 0x8, 0x98, 0x51, 0xb0, 0xa3, 0xc2, 0x44,
    0x6c, 0x80, 0xd1, 0x1, 0x43, 0xfe,

    /* U+6D41 "流" */
    0x0, 0x0, 0x40, 0x80, 0x60, 0x40, 0x3f, 0xfe,
    0x1, 0x80, 0x1, 0x18, 0xc3, 0x8, 0x36, 0xc,
    0x17, 0xfc, 0x2, 0x4e, 0x12, 0x48, 0x32, 0x48,
    0x22, 0x4a, 0x44, 0x4a, 0xcc, 0x4a, 0x98, 0x4c,
    0x0, 0x0,

    /* U+7387 "率" */
    0x1, 0x0, 0x2, 0x1, 0xff, 0xfa, 0x8, 0x6,
    0x20, 0xc6, 0xd3, 0x5, 0xe8, 0xc, 0xd0, 0x32,
    0xf0, 0xcf, 0x91, 0x14, 0xb0, 0x8, 0xf, 0xff,
    0xe0, 0x20, 0x0, 0x40, 0x0, 0x80,

    /* U+7535 "电" */
    0x0, 0x0, 0x4, 0x0, 0x8, 0x7, 0xff, 0xc8,
    0x20, 0x90, 0x41, 0x20, 0x82, 0x7f, 0xfc, 0x82,
    0x9, 0x4, 0x12, 0x8, 0x27, 0xff, 0xc0, 0x20,
    0x20, 0x40, 0x40, 0x81, 0x1, 0xfe,

    /* U+78F7 "磷" */
    0x2, 0x20, 0x3e, 0x93, 0x5, 0xff, 0xc6, 0xff,
    0xe2, 0xf, 0x81, 0xcf, 0xe0, 0xbc, 0x9c, 0xd7,
    0x4a, 0x6a, 0x7f, 0x17, 0x3a, 0xb, 0xb9, 0x5,
    0x74, 0x82, 0x9b, 0xf1, 0xd8, 0x20, 0x18, 0x10,
    0x0, 0x8,

    /* U+7C7B "类" */
    0x0, 0x0, 0x42, 0x30, 0x44, 0xc0, 0x49, 0x7,
    0xff, 0xe0, 0x70, 0x3, 0xd8, 0x1c, 0x9c, 0x61,
    0xc, 0x2, 0x0, 0x4, 0x7, 0xff, 0xf0, 0x38,
    0x0, 0x58, 0x3, 0x18, 0x3c, 0xe, 0x0, 0x6,

    /* U+8BB8 "许" */
    0x31, 0x0, 0x19, 0x0, 0x9, 0xfe, 0x1, 0x20,
    0xf2, 0x20, 0x16, 0x20, 0x10, 0x20, 0x10, 0x20,
    0x17, 0xfe, 0x10, 0x20, 0x12, 0x20, 0x16, 0x20,
    0x1c, 0x20, 0x18, 0x20, 0x0, 0x20, 0x0, 0x20,

    /* U+8BE6 "详" */
    0x0, 0x0, 0x21, 0x84, 0x10, 0x8c, 0x8, 0xc8,
    0x3, 0xfe, 0x70, 0x20, 0x10, 0x20, 0x10, 0x20,
    0x11, 0xfe, 0x10, 0x20, 0x10, 0x20, 0x17, 0xff,
    0x1c, 0x20, 0x18, 0x20, 0x0, 0x20, 0x0, 0x20,

    /* U+8F66 "车" */
    0x2, 0x0, 0x2, 0x0, 0x7f, 0xfe, 0x4, 0x0,
    0xc, 0x80, 0x8, 0x80, 0x18, 0x80, 0x1f, 0xfc,
    0x0, 0x80, 0x0, 0x80, 0x7f, 0xfe, 0x0, 0x80,
    0x0, 0x80, 0x0, 0x80, 0x0, 0x80,

    /* U+8F86 "辆" */
    0x0, 0x0, 0x8, 0x0, 0x1b, 0xff, 0x7c, 0x48,
    0x10, 0x48, 0x3b, 0xfe, 0x2b, 0x4a, 0x6b, 0x6a,
    0x7f, 0x6a, 0xb, 0xfe, 0xb, 0x96, 0x7f, 0x92,
    0xb, 0x2, 0xb, 0x2, 0xb, 0xe, 0x8, 0x0,

    /* U+9178 "酸" */
    0x0, 0x20, 0x7f, 0x68, 0x14, 0x44, 0x14, 0xc6,
    0x7f, 0xfe, 0x55, 0x4c, 0x55, 0x86, 0x55, 0xc2,
    0x75, 0x7c, 0x63, 0xc4, 0x41, 0xec, 0x7f, 0x28,
    0x41, 0x30, 0x41, 0x7c, 0x7f, 0xc7,

    /* U+91CF "量" */
    0xf, 0xf0, 0x3f, 0xf8, 0x3f, 0xfc, 0x20, 0xc,
    0x1f, 0xf8, 0x7f, 0xff, 0x1f, 0xf8, 0x30, 0x8c,
    0x3f, 0xfc, 0x20, 0x84, 0x3f, 0xfc, 0x0, 0x80,
    0x3f, 0xfc, 0x0, 0x80, 0x7f, 0xff,

    /* U+949F "钟" */
    0x20, 0x20, 0x40, 0x40, 0xf8, 0x82, 0xf, 0xf4,
    0x12, 0x2f, 0xe4, 0x44, 0x48, 0x88, 0x91, 0x11,
    0x22, 0xfe, 0x44, 0x47, 0xf8, 0x81, 0x1, 0x2,
    0x3, 0x84, 0x6, 0x8, 0x0, 0x0,

    /* U+94C1 "铁" */
    0x40, 0x0, 0x41, 0x20, 0x7d, 0x20, 0x43, 0xfc,
    0x82, 0x20, 0xfa, 0x20, 0x24, 0x20, 0x20, 0x20,
    0xfb, 0xfe, 0x20, 0x60, 0x20, 0x50, 0x20, 0xd0,
    0x29, 0x88, 0x3b, 0xc, 0x4, 0x2,

    /* U+9502 "锂" */
    0x20, 0x0, 0x21, 0xfe, 0x3f, 0x22, 0x41, 0x22,
    0x41, 0xfe, 0x3d, 0x22, 0x11, 0x22, 0x11, 0xfe,
    0x7e, 0x20, 0x10, 0x20, 0x11, 0xfe, 0x10, 0x20,
    0x14, 0x20, 0x18, 0x20, 0x3, 0xff,

    /* U+95F4 "间" */
    0x80, 0x2, 0x7f, 0xd8, 0x3, 0x0, 0x19, 0xfe,
    0xc8, 0x16, 0x40, 0xb2, 0x5, 0x9f, 0xec, 0x81,
    0x64, 0xb, 0x20, 0x59, 0xfe, 0xc0, 0x6, 0x1,
    0xf0, 0x0,

    /* U+9700 "需" */
    0x7f, 0xfc, 0x1, 0x0, 0xff, 0xfe, 0xbf, 0x7a,
    0xbd, 0x7e, 0x1, 0x0, 0xff, 0xfe, 0x1, 0x0,
    0x3, 0x0, 0x7f, 0xfc, 0x44, 0x44, 0x44, 0x44,
    0x44, 0x44, 0x44, 0x5c, 0x40, 0x0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 134, .box_w = 2, .box_h = 8, .ofs_x = 3, .ofs_y = 3},
    {.bitmap_index = 2, .adv_w = 134, .box_w = 7, .box_h = 12, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 13, .adv_w = 263, .box_w = 16, .box_h = 17, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 47, .adv_w = 263, .box_w = 15, .box_h = 16, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 77, .adv_w = 263, .box_w = 14, .box_h = 16, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 105, .adv_w = 265, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 135, .adv_w = 264, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 165, .adv_w = 265, .box_w = 15, .box_h = 16, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 195, .adv_w = 264, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 225, .adv_w = 265, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 255, .adv_w = 263, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 285, .adv_w = 262, .box_w = 16, .box_h = 17, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 319, .adv_w = 262, .box_w = 15, .box_h = 15, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 348, .adv_w = 265, .box_w = 16, .box_h = 16, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 380, .adv_w = 263, .box_w = 16, .box_h = 16, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 412, .adv_w = 263, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 442, .adv_w = 264, .box_w = 15, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 471, .adv_w = 263, .box_w = 15, .box_h = 16, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 501, .adv_w = 265, .box_w = 16, .box_h = 17, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 535, .adv_w = 265, .box_w = 15, .box_h = 16, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 565, .adv_w = 262, .box_w = 15, .box_h = 16, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 595, .adv_w = 264, .box_w = 17, .box_h = 16, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 629, .adv_w = 265, .box_w = 15, .box_h = 17, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 661, .adv_w = 264, .box_w = 16, .box_h = 16, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 693, .adv_w = 264, .box_w = 16, .box_h = 16, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 725, .adv_w = 265, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 755, .adv_w = 265, .box_w = 16, .box_h = 16, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 787, .adv_w = 264, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 817, .adv_w = 264, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 847, .adv_w = 264, .box_w = 15, .box_h = 16, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 877, .adv_w = 264, .box_w = 16, .box_h = 15, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 907, .adv_w = 264, .box_w = 16, .box_h = 15, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 937, .adv_w = 262, .box_w = 13, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 963, .adv_w = 264, .box_w = 16, .box_h = 15, .ofs_x = 1, .ofs_y = 0}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_0[] = {
    0x0, 0x8, 0x4fa7, 0x5022, 0x5107, 0x510b, 0x51cc, 0x5265,
    0x5751, 0x58ed, 0x6035, 0x608b, 0x65bc, 0x66c6, 0x6770, 0x6b28,
    0x6c08, 0x6c26, 0x6d07, 0x734d, 0x74fb, 0x78bd, 0x7c41, 0x8b7e,
    0x8bac, 0x8f2c, 0x8f4c, 0x913e, 0x9195, 0x9465, 0x9487, 0x94c8,
    0x95ba, 0x96c6
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 58, .range_length = 38599, .glyph_id_start = 1,
        .unicode_list = unicode_list_0, .glyph_id_ofs_list = NULL, .list_length = 34, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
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
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 1,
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
const lv_font_t my_chinese_16 = {
#else
lv_font_t my_chinese_16 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 17,          /*The maximum line height required by the font*/
    .base_line = 0,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 3,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = &lv_font_montserrat_14,
#endif
    .user_data = NULL,
};



#endif /*#if MY_CHINESE_16*/


#if LV_COLOR_DEPTH != 16
#  error "This example requires LV_COLOR_DEPTH=16"
#endif

#if LV_DRAW_BUF_STRIDE_ALIGN != 1
#  error "This example requires LV_DRAW_BUF_STRIDE_ALIGN=1"
#endif

#define LCD_WIDTH  240
#define LCD_HEIGHT 296

#define UI_COLOR_BG       0x080D35
#define UI_COLOR_PANEL    0x111044
#define UI_COLOR_BORDER   0x00AFFF
#define UI_COLOR_CYAN     0x00C8FF
#define UI_COLOR_WHITE    0xF5F5FF
#define UI_COLOR_BATTERY  0xDDEEFF

static int g_lcd_fd = -1;

/*
 * GC9A01 框架直接按字节发送像素。
 * 屏幕需要 RGB565 高字节在前，LVGL 在 ESP32-S3 上生成低字节在前。
 */
static void lcd_flush(lv_display_t *disp, const lv_area_t *area,
                      uint8_t *pixels)
{
  struct lcddev_area_s lcd_area;
  uint32_t width = area->x2 - area->x1 + 1;
  uint32_t height = area->y2 - area->y1 + 1;
  uint32_t count = width * height;
  uint32_t i;
  static bool error_reported;

  for (i = 0; i < count; i++)
    {
      uint8_t tmp = pixels[i * 2];
      pixels[i * 2] = pixels[i * 2 + 1];
      pixels[i * 2 + 1] = tmp;
    }

  lcd_area.row_start = area->y1;
  lcd_area.row_end = area->y2;
  lcd_area.col_start = area->x1;
  lcd_area.col_end = area->x2;
  lcd_area.stride = width * 2;
  lcd_area.data = pixels;

  if (ioctl(g_lcd_fd, LCDDEVIO_PUTAREA,
            (unsigned long)(uintptr_t)&lcd_area) < 0 &&
      !error_reported)
    {
      perror("LCDDEVIO_PUTAREA");
      error_reported = true;
    }

  /* 恢复 LVGL 缓冲区原来的字节序。 */

  for (i = 0; i < count; i++)
    {
      uint8_t tmp = pixels[i * 2];
      pixels[i * 2] = pixels[i * 2 + 1];
      pixels[i * 2 + 1] = tmp;
    }

  lv_display_flush_ready(disp);
}

static lv_obj_t *ui_create_label(lv_obj_t *parent, const char *text,
                                 int x, int y, int w, int h,
                                 const lv_font_t *font, uint32_t color)
{
  lv_obj_t *label = lv_label_create(parent);

  lv_label_set_text(label, text);
  lv_obj_set_pos(label, x, y);
  lv_obj_set_size(label, w, h);
  lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
  lv_obj_set_style_text_color(label, lv_color_hex(color), LV_PART_MAIN);
  lv_obj_set_style_text_opa(label, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(label, LV_OPA_TRANSP, LV_PART_MAIN);
  lv_obj_set_style_border_width(label, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(label, 0, LV_PART_MAIN);

  return label;
}

static void ui_create_row(lv_obj_t *parent, const char *title,
                          const char *value, int y, int value_x,
                          int value_width, const lv_font_t *value_font)
{
  ui_create_label(parent, title, 17, y, value_x - 17, 21,
                  &my_chinese_16, UI_COLOR_CYAN);

  ui_create_label(parent, value, value_x, y, value_width, 21,
                  value_font, UI_COLOR_WHITE);
}

static void ui_create_battery(lv_obj_t *parent)
{
  lv_obj_t *battery = lv_obj_create(parent);
  lv_obj_t *cap;
  lv_obj_t *fill;
  lv_obj_t *bottom;

  lv_obj_set_pos(battery, 22, 177);
  lv_obj_set_size(battery, 34, 49);
  lv_obj_set_style_radius(battery, 3, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(battery, LV_OPA_TRANSP, LV_PART_MAIN);
  lv_obj_set_style_border_color(battery, lv_color_hex(UI_COLOR_CYAN),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(battery, 3, LV_PART_MAIN);
  lv_obj_set_style_pad_all(battery, 2, LV_PART_MAIN);
  lv_obj_remove_flag(battery, LV_OBJ_FLAG_SCROLLABLE);

  cap = lv_obj_create(parent);
  lv_obj_set_pos(cap, 31, 173);
  lv_obj_set_size(cap, 16, 5);
  lv_obj_set_style_radius(cap, 2, LV_PART_MAIN);
  lv_obj_set_style_bg_color(cap, lv_color_hex(UI_COLOR_CYAN), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(cap, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_width(cap, 0, LV_PART_MAIN);

  fill = lv_obj_create(battery);
  lv_obj_set_size(fill, LV_PCT(100), LV_PCT(80));
  lv_obj_align(fill, LV_ALIGN_BOTTOM_MID, 0, 0);
  lv_obj_set_style_radius(fill, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_color(fill, lv_color_hex(UI_COLOR_BATTERY),
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(fill, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_width(fill, 0, LV_PART_MAIN);
  lv_obj_remove_flag(fill, LV_OBJ_FLAG_SCROLLABLE);

  bottom = lv_obj_create(parent);
  lv_obj_set_pos(bottom, 18, 226);
  lv_obj_set_size(bottom, 42, 3);
  lv_obj_set_style_bg_color(bottom, lv_color_hex(UI_COLOR_CYAN),
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(bottom, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_width(bottom, 0, LV_PART_MAIN);
  lv_obj_set_style_radius(bottom, 1, LV_PART_MAIN);
}

static void ui_create(void)
{
  lv_obj_t *screen = lv_screen_active();
  lv_obj_t *panel;

  lv_obj_set_style_bg_color(screen, lv_color_hex(UI_COLOR_BG), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

  ui_create_label(screen, "B枪", 100, 3, 100, 25,
                  &my_chinese_16, UI_COLOR_CYAN);

  panel = lv_obj_create(screen);
  lv_obj_set_pos(panel, 5, 25);
  lv_obj_set_size(panel, 230, 246);
  lv_obj_set_style_radius(panel, 25, LV_PART_MAIN);
  lv_obj_set_style_bg_color(panel, lv_color_hex(UI_COLOR_PANEL),
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(panel, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_color(panel, lv_color_hex(UI_COLOR_BORDER),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(panel, 3, LV_PART_MAIN);
  lv_obj_set_style_pad_all(panel, 0, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(panel, 10, LV_PART_MAIN);
  lv_obj_set_style_shadow_color(panel, lv_color_hex(UI_COLOR_BORDER),
                                LV_PART_MAIN);
  lv_obj_set_style_shadow_opa(panel, LV_OPA_40, LV_PART_MAIN);
  lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLLABLE);

  ui_create_row(panel, "车辆需求:", "424.7V/101.2A",
                43 - 25, 98 - 5, 125, &lv_font_montserrat_14);

  ui_create_row(panel, "充电信息:", "394.3V/101.1A",
                68 - 25, 98 - 5, 125, &lv_font_montserrat_14);

  ui_create_label(panel, "充电时间:", 17 - 5, 93 - 25, 80, 21,
                  &my_chinese_16, UI_COLOR_CYAN);
  ui_create_label(panel, "20", 100 - 5, 93 - 25, 35, 21,
                  &lv_font_montserrat_16, UI_COLOR_WHITE);
  ui_create_label(panel, "分钟", 153 - 5, 93 - 25, 65, 21,
                  &my_chinese_16, UI_COLOR_CYAN);

  ui_create_label(panel, "车辆允许最大电流:", 17 - 5, 118 - 25, 147, 21,
                  &my_chinese_16, UI_COLOR_CYAN);
  ui_create_label(panel, "400.0A", 163 - 5, 118 - 25, 65, 21,
                  &lv_font_montserrat_14, UI_COLOR_WHITE);

  ui_create_label(panel, "电池类型:", 17 - 5, 143 - 25, 80, 21,
                  &my_chinese_16, UI_COLOR_CYAN);
  ui_create_label(panel, "磷酸铁锂电池", 98 - 5, 143 - 25, 125, 21,
                  &my_chinese_16, UI_COLOR_WHITE);

  ui_create_label(panel, "充电电量:", 17 - 5, 168 - 25, 80, 21,
                  &my_chinese_16, UI_COLOR_CYAN);
  ui_create_label(panel, "33.914", 98 - 5, 168 - 25, 75, 21,
                  &lv_font_montserrat_16, UI_COLOR_WHITE);
  ui_create_label(panel, "kWh", 174 - 5, 168 - 25, 45, 21,
                  &lv_font_montserrat_16, UI_COLOR_CYAN);

  ui_create_battery(panel);

  ui_create_label(panel, "充电功率:", 70 - 5, 198 - 25, 80, 23,
                  &my_chinese_16, UI_COLOR_CYAN);
  ui_create_label(panel, "39.9", 148 - 5, 198 - 25, 45, 23,
                  &lv_font_montserrat_16, UI_COLOR_WHITE);
  ui_create_label(panel, "kW", 193 - 5, 198 - 25, 30, 23,
                  &lv_font_montserrat_16, UI_COLOR_CYAN);

  ui_create_label(panel, "SOC", 80 - 5, 220 - 25, 65, 34,
                  &lv_font_montserrat_28, UI_COLOR_CYAN);
  ui_create_label(panel, "80", 145 - 5, 220 - 25, 65, 34,
                  &lv_font_montserrat_28, UI_COLOR_WHITE);
  ui_create_label(panel, "%", 204 - 5, 220 - 25, 30, 34,
                  &lv_font_montserrat_28, UI_COLOR_CYAN);
}

int main(int argc, FAR char *argv[])
{
  lv_nuttx_dsc_t info;
  lv_nuttx_result_t result;

  if (lv_is_initialized())
    {
      fprintf(stderr, "LVGL is already initialized\n");
      return 1;
    }

  lv_init();
  lv_nuttx_dsc_init(&info);
  info.fb_path = "/dev/lcd0";

  lv_nuttx_init(&info, &result);

  if (result.disp == NULL)
    {
      fprintf(stderr, "Failed to initialize /dev/lcd0\n");
      lv_nuttx_deinit(&result);
      lv_deinit();
      return 1;
    }

  if (lv_display_get_horizontal_resolution(result.disp) != LCD_WIDTH ||
      lv_display_get_vertical_resolution(result.disp) != LCD_HEIGHT)
    {
      fprintf(stderr, "LCD resolution is not 240x296\n");
      lv_nuttx_deinit(&result);
      lv_deinit();
      return 1;
    }

  g_lcd_fd = open("/dev/lcd0", O_RDWR);
  if (g_lcd_fd < 0)
    {
      perror("open /dev/lcd0");
      lv_nuttx_deinit(&result);
      lv_deinit();
      return 1;
    }

  lv_display_set_flush_cb(result.disp, lcd_flush);
  ui_create();

  for (;;)
    {
      uint32_t delay_ms = lv_timer_handler();

      if (delay_ms == 0)
        {
          delay_ms = 1;
        }
      else if (delay_ms > 100)
        {
          delay_ms = 100;
        }

      usleep(delay_ms * 1000);
    }
}
