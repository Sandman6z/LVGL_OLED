/**
 * @file lv_conf.h
 * Configuration file for LVGL v9.5.0
 */

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/*====================
   COLOR SETTINGS
 *====================*/

/* Color depth: 1 (1 byte per pixel), 8 (RGB332), 16 (RGB565), 24 (RGB888), 32 (XRGB8888) */
#define LV_COLOR_DEPTH 1

/*=========================
   MEMORY SETTINGS
 *=========================*/

/* Size of the memory available for `lv_malloc()` in bytes (>= 2kB) */
#define LV_MEM_SIZE (8U * 1024U)  /* 8KB */

/* Set an address for the memory pool instead of allocating it as a normal array. Can be in external SRAM too. */
#define LV_MEM_ADR 0     /*0: unused*/

/*====================
   HAL SETTINGS
 *====================*/

/* Default display refresh period. LVG will redraw changed areas with this period time */
#define LV_DEF_REFR_PERIOD  30      /*[ms]*/

/* Input device read period in milliseconds */
#define LV_INDEV_DEF_READ_PERIOD 30 /*[ms]*/

/*=================
   FONT USAGE
 ==================*/

/* Montserrat fonts with ASCII range and some symbols */
#define LV_FONT_MONTSERRAT_8  0
#define LV_FONT_MONTSERRAT_10 0
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 0
#define LV_FONT_MONTSERRAT_16 0
#define LV_FONT_MONTSERRAT_18 0
#define LV_FONT_MONTSERRAT_20 0
#define LV_FONT_MONTSERRAT_22 0
#define LV_FONT_MONTSERRAT_24 0
#define LV_FONT_MONTSERRAT_26 0
#define LV_FONT_MONTSERRAT_28 0
#define LV_FONT_MONTSERRAT_30 0
#define LV_FONT_MONTSERRAT_32 0
#define LV_FONT_MONTSERRAT_34 0
#define LV_FONT_MONTSERRAT_36 0
#define LV_FONT_MONTSERRAT_38 0
#define LV_FONT_MONTSERRAT_40 0
#define LV_FONT_MONTSERRAT_42 0
#define LV_FONT_MONTSERRAT_44 0
#define LV_FONT_MONTSERRAT_46 0
#define LV_FONT_MONTSERRAT_48 0

/* Demonstrate special features */
#define LV_FONT_MONTSERRAT_28_COMPRESSED 0  /*bpp = 3*/
#define LV_FONT_DEJAVU_16_PERSIAN_HEBREW 0  /*Hebrew, Arabic, Persian letters and all their forms*/
#define LV_FONT_SIMSUN_16_CJK            0  /*1000 most common CJK radicals*/

/* Pixel perfect monospace fonts */
#define LV_FONT_UNSCII_8  0
#define LV_FONT_UNSCII_16 0

/* Default font */
#define LV_FONT_DEFAULT &lv_font_montserrat_12

/*===================
   TEXT SETTINGS
 *===================*/

/* Select a character encoding for strings */
#define LV_TXT_ENC LV_TXT_ENC_UTF8

/*=================
   WIDGET USAGE
 ==================*/

/* Documentation of the widgets: https://docs.lvgl.io/latest/en/html/widgets/index.html */

#define LV_USE_ANIMIMG        0
#define LV_USE_ARC            0
#define LV_USE_BAR            0
#define LV_USE_BTN            1
#define LV_USE_BTNMATRIX      0
#define LV_USE_BUTTON         1
#define LV_USE_CALENDAR       0
#define LV_USE_CANVAS         0
#define LV_USE_CHART          0
#define LV_USE_CHECKBOX       0
#define LV_USE_DROPDOWN       0
#define LV_USE_IMAGE          0
#define LV_USE_IMAGEBUTTON    0
#define LV_USE_KEYBOARD       0
#define LV_USE_LABEL          1
#define LV_USE_LED            0
#define LV_USE_LINE           0
#define LV_USE_LIST           0
#define LV_USE_MENU           0
#define LV_USE_METER          0
#define LV_USE_MSGBOX         0
#define LV_USE_ROLLER         0
#define LV_USE_SCALE          0
#define LV_USE_SLIDER         0
#define LV_USE_SPAN           0
#define LV_USE_SPINBOX        0
#define LV_USE_SPINNER        0
#define LV_USE_SWITCH         0
#define LV_USE_TEXTAREA       0
#define LV_USE_TABLE          0
#define LV_USE_TABVIEW        0
#define LV_USE_TILEVIEW       0
#define LV_USE_WIN            0

/*==================
 * EXAMPLES
 *==================*/

/* Enable the examples to be built with the library */
#define LV_BUILD_EXAMPLES 0

/*===================
 * DEMO USAGE
 ====================*/

/* Show some widget. It might be required to increase `LV_MEM_SIZE` */
#define LV_USE_DEMO_WIDGETS 0

/*--END OF LV_CONF_H--*/

#endif /*LV_CONF_H*/
