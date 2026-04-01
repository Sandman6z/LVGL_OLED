/* clang-format off */
#if 1 /*Set it to "1" to enable content*/

/*
 * COPY THIS FILE AS `lv_conf.h`
 */

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/*====================
   Graphical settings
 *====================*/

/* Horizontal and vertical resolution of the library.*/
#define LV_HOR_RES_MAX          128
#define LV_VER_RES_MAX          64

/* Color depth: 
 * - 1:  1 byte per pixel
 * - 8:  RGB332
 * - 16: RGB565
 * - 32: ARGB8888
 */
#define LV_COLOR_DEPTH     1

/* Disable assembly optimizations - not needed for small MCU */
#define LV_USE_DRAW_SW_ASM LV_DRAW_SW_ASM_NONE

/* Swap the 2 bytes of RGB565 color. Useful if the display has a 8-bit interface (e.g. SPI)*/
#define LV_COLOR_16_SWAP   0

/* 1: Enable screen transparency. Useful for OSD or other overlapping GUIs. 
 * Requires `LV_COLOR_DEPTH = 32` */
#define LV_COLOR_SCREEN_TRANSP    0

/* 1: Enable gradient support */
#define LV_USE_GRADIENT   1

/* 1: Enable opacity support */
#define LV_USE_OPA        1

/* Default display refresh period. LVG will redraw changed areas with this period time */
#define LV_DISP_DEF_REFR_PERIOD      30      /*[ms]*/

/* Dot Per Inch: used to calculate text size, scroll bar width, etc. (Not so important, you can adjust it to your liking)*/
#define LV_DPI_DEF                   130     /*[px/inch]*/

/*========================
   Memory manager settings
 *========================*/

/* 1: use custom malloc/free, 0: use the built-in `lv_mem_alloc` and `lv_mem_free` */
#define LV_MEM_CUSTOM      0
#if LV_MEM_CUSTOM == 0
    /* Size of the memory available for `lv_mem_alloc` in bytes (>= 2kB)*/
    #define LV_MEM_SIZE    (32U * 1024U)          /*[bytes]*/

    /* Set an address for the memory pool instead of allocating it as a normal array. Can be in external SRAM too. */
    #define LV_MEM_ADR      0     /*0: unused*/
#else       /*LV_MEM_CUSTOM*/
    #define LV_MEM_CUSTOM_INCLUDE <stdlib.h>   /*Header for the dynamic memory function*/
    #define LV_MEM_CUSTOM_ALLOC   malloc
    #define LV_MEM_CUSTOM_FREE    free
    #define LV_MEM_CUSTOM_REALLOC realloc
#endif     /*LV_MEM_CUSTOM*/

/* Use the standard `memcpy` and `memset` instead of LVGL's own functions. */
#define LV_MEMCPY_MEMSET_STD    0

/*====================
   Input device settings
 *====================*/

/* Input device settings */
#define LV_USE_INDEV                 1

/* 1: Enable evdev (for Linux based systems) */
#define LV_USE_INDEV_EVDEV           0
#if LV_USE_INDEV_EVDEV
    #define LV_INDEV_EVDEV_CUSTOM    0
    #if LV_INDEV_EVDEV_CUSTOM == 0
        #define LV_INDEV_EVDEV_INCLUDE  <linux/input.h>
    #endif
    #define LV_INDEV_EVDEV_MAX_POINTERS  5
#endif

/* 1: Enable libinput (for Linux based systems) */
#define LV_USE_INDEV_LIBINPUT        0
#if LV_USE_INDEV_LIBINPUT
    #define LV_INDEV_LIBINPUT_INCLUDE   <libinput.h>
    #define LV_INDEV_LIBINPUT_MAX_POINTERS  5
#endif

/* 1: Enable mouse (with cursor support) */
#define LV_USE_INDEV_MOUSE           0

/* 1: Enable touchpad */
#define LV_USE_INDEV_TOUCHPAD        0

/* 1: Enable keypad */
#define LV_USE_INDEV_KEYPAD          0

/* 1: Enable encoder */
#define LV_USE_INDEV_ENCODER         0

/* 1: Enable button */
#define LV_USE_INDEV_BUTTON          0

/*====================
   Display settings
 *====================*/

/* 1: Enable GPU interface*/
#define LV_USE_GPU          0   /*Only enables `gpu_fill_cb` and `gpu_blend_cb` */

/* 1: Enable Monochrome displays */
#define LV_USE_BMON          1

/* 1: Use `lv_area_set` function from lvgl instead of own implementation. 
 * May be useful if the MCU doesn't support unaligned memory accesses.*/
#define LV_USE_AREA_SET     0

/*==================
   Feature settings
 *==================*/

/* 1: Enable animations */
#define LV_USE_ANIMATION            1

/* 1: Enable anti-aliasing */
#define LV_USE_ANTIALIAS            1

/* 1: Enable opacity for images */
#define LV_USE_IMAGE_OPA            1

/* 1: Enable transformations */
#define LV_USE_TRANSFORM            0

/* 1: Enable object groups (for keyboard/encoder navigation) */
#define LV_USE_GROUP                1

/* 1: Enable canvas (drawing on images) */
#define LV_USE_CANVAS               1

/* 1: Enable shadow */
#define LV_USE_SHADOW               1

/* 1: Enable pattern fill (dithering) */
#define LV_USE_PATTERN              1

/* 1: Enable gradient with transparency */
#define LV_USE_GRADIENT_WITH_ALPHA  1

/* 1: Enable API for getting the distance between objects */
#define LV_USE_DISTANCE             1

/* 1: Enable opacity and shadow on layers */
#define LV_USE_LAYER                1

/* 1: Enable file system (required for images) */
#define LV_USE_FS                   0

/* 1: Enable PNG decoder */
#define LV_USE_PNG                  0

/* 1: Enable JPG decoder */
#define LV_USE_JPG                  0

/* 1: Enable GIF decoder */
#define LV_USE_GIF                  0

/* 1: Enable BMP decoder */
#define LV_USE_BMP                  0

/* 1: Enable TTF decoder */
#define LV_USE_TTF                  0

/* 1: Enable Arabic/Persian processing */
#define LV_USE_BIDI                 0

/* 1: Enable right-to-left text support */
#define LV_USE_RTL                  0

/* 1: Enable line wrap for long texts */
#define LV_USE_LINE_WRAP            1

/* 1: Enable text scrolling */
#define LV_USE_TEXT_SCROLL          1

/* 1: Enable keyboard navigation */
#define LV_USE_KEYBOARD_NAV         1

/* 1: Enable auto-reload of images */
#define LV_USE_IMAGE_RELOAD         0

/* 1: Enable 3D support */
#define LV_USE_3D                   0

/* 1: Enable PNG chunk information reading */
#define LV_USE_PNG_INFO             0

/* 1: Enable JPEG progressive decoding */
#define LV_USE_JPEG_PROGRESSIVE     0

/* 1: Enable image transform support */
#define LV_USE_IMAGE_TRANSFORM      0

/* 1: Enable image rotation support */
#define LV_USE_IMAGE_ROTATE         0

/* 1: Enable image zoom support */
#define LV_USE_IMAGE_ZOOM           0

/* 1: Enable image blur support */
#define LV_USE_IMAGE_BLUR           0

/* 1: Enable image shadow support */
#define LV_USE_IMAGE_SHADOW         0

/* 1: Enable image border support */
#define LV_USE_IMAGE_BORDER         0

/* 1: Enable image background support */
#define LV_USE_IMAGE_BACKGROUND     0

/* 1: Enable image tiling support */
#define LV_USE_IMAGE_TILE           0

/* 1: Enable image alpha blending support */
#define LV_USE_IMAGE_ALPHA          0

/* 1: Enable image color key support */
#define LV_USE_IMAGE_COLOR_KEY      0

/* 1: Enable image color replace support */
#define LV_USE_IMAGE_COLOR_REPLACE  0

/* 1: Enable image grayscale support */
#define LV_USE_IMAGE_GRAYSCALE      0

/* 1: Enable image dithering support */
#define LV_USE_IMAGE_DITHER         0

/* 1: Enable image anti-aliasing support */
#define LV_USE_IMAGE_ANTIALIAS      0

/* 1: Enable image cache support */
#define LV_USE_IMAGE_CACHE          0

/* 1: Enable image header cache support */
#define LV_USE_IMAGE_HEADER_CACHE   0

/* 1: Enable font cache support */
#define LV_USE_FONT_CACHE           0

/* 1: Enable text cache support */
#define LV_USE_TEXT_CACHE           0

/* 1: Enable style cache support */
#define LV_USE_STYLE_CACHE          0

/* 1: Enable object cache support */
#define LV_USE_OBJECT_CACHE         0

/* 1: Enable animation cache support */
#define LV_USE_ANIMATION_CACHE      0

/* 1: Enable memory monitor */
#define LV_USE_MEM_MONITOR          0

/* 1: Enable profiler */
#define LV_USE_PROFILER             0

/* 1: Enable log */
#define LV_USE_LOG                  0

/* 1: Enable assert */
#define LV_USE_ASSERT               1

/* 1: Enable debug */
#define LV_USE_DEBUG                0

/* 1: Enable trace */
#define LV_USE_TRACE                0

/*==================
   Widget settings
 *==================*/

/* 1: Enable button widget */
#define LV_USE_BUTTON               1

/* 1: Enable label widget */
#define LV_USE_LABEL                1

/* 1: Enable image widget */
#define LV_USE_IMAGE                1

/* 1: Enable line widget */
#define LV_USE_LINE                 1

/* 1: Enable arc widget */
#define LV_USE_ARC                  1

/* 1: Enable checkbox widget */
#define LV_USE_CHECKBOX             1

/* 1: Enable switch widget */
#define LV_USE_SWITCH               1

/* 1: Enable slider widget */
#define LV_USE_SLIDER               1

/* 1: Enable bar widget */
#define LV_USE_BAR                  1

/* 1: Enable spinner widget */
#define LV_USE_SPINNER              1

/* 1: Enable gauge widget */
#define LV_USE_GAUGE                1

/* 1: Enable meter widget */
#define LV_USE_METER                1

/* 1: Enable calendar widget */
#define LV_USE_CALENDAR             1

/* 1: Enable textarea widget */
#define LV_USE_TEXTAREA             1

/* 1: Enable keyboard widget */
#define LV_USE_KEYBOARD             1

/* 1: Enable list widget */
#define LV_USE_LIST                 1

/* 1: Enable table widget */
#define LV_USE_TABLE                1

/* 1: Enable tile view widget */
#define LV_USE_TILEVIEW             1

/* 1: Enable tabview widget */
#define LV_USE_TABVIEW              1

/* 1: Enable list widget */
#define LV_USE_LIST                 1

/* 1: Enable dropdown widget */
#define LV_USE_DROPDOWN             1

/* 1: Enable roller widget */
#define LV_USE_ROLLER               1

/* 1: Enable canvas widget */
#define LV_USE_CANVAS               1

/* 1: Enable image button widget */
#define LV_USE_IMAGEBUTTON          1

/* 1: Enable button matrix widget */
#define LV_USE_BUTTONMATRIX         0

/* 1: Enable keyboard widget */
#define LV_USE_KEYBOARD             1

/* 1: Enable chart widget */
#define LV_USE_CHART                1

/* 1: Enable msgbox widget */
#define LV_USE_MSGBOX               1

/* 1: Enable tooltip widget */
#define LV_USE_TOOLTIP              1

/* 1: Enable list widget */
#define LV_USE_LIST                 1

/* 1: Enable spinbox widget */
#define LV_USE_SPINBOX              1

/* 1: Enable slider widget */
#define LV_USE_SLIDER               1

/* 1: Enable bar widget */
#define LV_USE_BAR                  1

/* 1: Enable label widget */
#define LV_USE_LABEL                1

/* 1: Enable image widget */
#define LV_USE_IMAGE                1

/* 1: Enable line widget */
#define LV_USE_LINE                 1

/* 1: Enable arc widget */
#define LV_USE_ARC                  1

/* 1: Enable checkbox widget */
#define LV_USE_CHECKBOX             1

/* 1: Enable switch widget */
#define LV_USE_SWITCH               1

/* 1: Enable spinner widget */
#define LV_USE_SPINNER              1

/* 1: Enable gauge widget */
#define LV_USE_GAUGE                1

/* 1: Enable meter widget */
#define LV_USE_METER                1

/* 1: Enable calendar widget */
#define LV_USE_CALENDAR             1

/* 1: Enable textarea widget */
#define LV_USE_TEXTAREA             1

/* 1: Enable keyboard widget */
#define LV_USE_KEYBOARD             1

/* 1: Enable list widget */
#define LV_USE_LIST                 1

/* 1: Enable table widget */
#define LV_USE_TABLE                1

/* 1: Enable tile view widget */
#define LV_USE_TILEVIEW             1

/* 1: Enable tabview widget */
#define LV_USE_TABVIEW              1

/* 1: Enable dropdown widget */
#define LV_USE_DROPDOWN             1

/* 1: Enable roller widget */
#define LV_USE_ROLLER               1

/* 1: Enable canvas widget */
#define LV_USE_CANVAS               1

/* 1: Enable image button widget */
#define LV_USE_IMAGEBUTTON          1

/* 1: Enable button matrix widget */
#define LV_USE_BUTTONMATRIX         0

/* 1: Enable keyboard widget */
#define LV_USE_KEYBOARD             1

/* 1: Enable chart widget */
#define LV_USE_CHART                1

/* 1: Enable msgbox widget */
#define LV_USE_MSGBOX               1

/* 1: Enable tooltip widget */
#define LV_USE_TOOLTIP              1

/* 1: Enable list widget */
#define LV_USE_LIST                 1

/* 1: Enable spinbox widget */
#define LV_USE_SPINBOX              1

/* 1: Enable slider widget */
#define LV_USE_SLIDER               1

/* 1: Enable bar widget */
#define LV_USE_BAR                  1

/*==================
   Theme settings
 *==================*/

/* 1: Enable built-in themes */
#define LV_USE_THEME_DEFAULT        0
#define LV_USE_THEME_MONO           0
#define LV_USE_THEME_SIMPLE         0

/*==================
   Misc settings
 *==================*/

/* 1: Enable API to take snapshot of the screen */
#define LV_USE_SNAPSHOT             0

/* 1: Enable API to get the active screen */
#define LV_USE_ACTIVE_SCREEN        1

/* 1: Enable API to get the screen by index */
#define LV_USE_SCREEN_BY_INDEX      1

/* 1: Enable API to get the screen count */
#define LV_USE_SCREEN_COUNT         1

/* 1: Enable API to get the screen size */
#define LV_USE_SCREEN_SIZE          1

/* 1: Enable API to set the screen size */
#define LV_USE_SCREEN_SET_SIZE      1

/* 1: Enable API to set the screen rotation */
#define LV_USE_SCREEN_ROTATION      0

/* 1: Enable API to set the screen brightness */
#define LV_USE_SCREEN_BRIGHTNESS    0

/* 1: Enable API to set the screen contrast */
#define LV_USE_SCREEN_CONTRAST      0

/* 1: Enable API to set the screen backlight */
#define LV_USE_SCREEN_BACKLIGHT     0

/* 1: Enable API to set the screen power */
#define LV_USE_SCREEN_POWER         0

/* 1: Enable API to set the screen refresh rate */
#define LV_USE_SCREEN_REFRESH_RATE  0

/* 1: Enable API to set the screen color format */
#define LV_USE_SCREEN_COLOR_FORMAT  0

/* 1: Enable API to set the screen draw buffer */
#define LV_USE_SCREEN_DRAW_BUFFER   0

/* 1: Enable API to set the screen flush callback */
#define LV_USE_SCREEN_FLUSH_CB      0

/* 1: Enable API to set the screen clear color */
#define LV_USE_SCREEN_CLEAR_COLOR   0

/* 1: Enable API to set the screen rotation */
#define LV_USE_SCREEN_ROTATION      0

/* 1: Enable API to set the screen brightness */
#define LV_USE_SCREEN_BRIGHTNESS    0

/* 1: Enable API to set the screen contrast */
#define LV_USE_SCREEN_CONTRAST      0

/* 1: Enable API to set the screen backlight */
#define LV_USE_SCREEN_BACKLIGHT     0

/* 1: Enable API to set the screen power */
#define LV_USE_SCREEN_POWER         0

/* 1: Enable API to set the screen refresh rate */
#define LV_USE_SCREEN_REFRESH_RATE  0

/* 1: Enable API to set the screen color format */
#define LV_USE_SCREEN_COLOR_FORMAT  0

/* 1: Enable API to set the screen draw buffer */
#define LV_USE_SCREEN_DRAW_BUFFER   0

/* 1: Enable API to set the screen flush callback */
#define LV_USE_SCREEN_FLUSH_CB      0

/* 1: Enable API to set the screen clear color */
#define LV_USE_SCREEN_CLEAR_COLOR   0

/*==================
   HAL settings
 *==================*/

/* 1: Enable HAL for STM32 */
#define LV_USE_HAL_STM32            0

/* 1: Enable HAL for NXP */
#define LV_USE_HAL_NXP              0

/* 1: Enable HAL for Nordic */
#define LV_USE_HAL_NORDIC           0

/* 1: Enable HAL for ESP32 */
#define LV_USE_HAL_ESP32            0

/* 1: Enable HAL for Raspberry Pi */
#define LV_USE_HAL_RPI              0

/* 1: Enable HAL for Windows */
#define LV_USE_HAL_WINDOWS          0

/* 1: Enable HAL for Linux */
#define LV_USE_HAL_LINUX            0

/* 1: Enable HAL for MacOS */
#define LV_USE_HAL_MACOS            0

/* 1: Enable HAL for FreeRTOS */
#define LV_USE_HAL_FREERTOS         0

/* 1: Enable HAL for Zephyr */
#define LV_USE_HAL_ZEPHYR           0

/* 1: Enable HAL for Mynewt */
#define LV_USE_HAL_MYNEWT           0

/* 1: Enable HAL for Mbed */
#define LV_USE_HAL_MBED             0

/* 1: Enable HAL for QP */
#define LV_USE_HAL_QP               0

/* 1: Enable HAL for RT-Thread */
#define LV_USE_HAL_RTTHREAD         0

/* 1: Enable HAL for UCOS-III */
#define LV_USE_HAL_UCOSIII          0

/* 1: Enable HAL for ThreadX */
#define LV_USE_HAL_THREADX          0

/* 1: Enable HAL for Azure RTOS */
#define LV_USE_HAL_AZURE_RTOS       0

/* 1: Enable HAL for AWS FreeRTOS */
#define LV_USE_HAL_AWS_FREERTOS     0

/* 1: Enable HAL for Google Fuchsia */
#define LV_USE_HAL_FUCHSIA          0

/* 1: Enable HAL for Apple iOS */
#define LV_USE_HAL_IOS              0

/* 1: Enable HAL for Apple macOS */
#define LV_USE_HAL_MACOS            0

/* 1: Enable HAL for Google Android */
#define LV_USE_HAL_ANDROID          0

/* 1: Enable HAL for Google Chrome OS */
#define LV_USE_HAL_CHROME_OS        0

/* 1: Enable HAL for Microsoft Windows */
#define LV_USE_HAL_WINDOWS          0

/* 1: Enable HAL for Microsoft Xbox */
#define LV_USE_HAL_XBOX             0

/* 1: Enable HAL for Sony PlayStation */
#define LV_USE_HAL_PLAYSTATION      0

/* 1: Enable HAL for Nintendo Switch */
#define LV_USE_HAL_NINTENDO_SWITCH  0

/* 1: Enable HAL for OpenHarmony */
#define LV_USE_HAL_OPENHARMONY      0

/* 1: Enable HAL for AliOS Things */
#define LV_USE_HAL_ALIOS_THINGS     0

/* 1: Enable HAL for TencentOS Tiny */
#define LV_USE_HAL_TENCENTOS_TINY   0

/* 1: Enable HAL for RT-Thread */
#define LV_USE_HAL_RTTHREAD         0

/* 1: Enable HAL for Zephyr */
#define LV_USE_HAL_ZEPHYR           0

/* 1: Enable HAL for Mbed */
#define LV_USE_HAL_MBED             0

/* 1: Enable HAL for QP */
#define LV_USE_HAL_QP               0

/* 1: Enable HAL for UCOS-III */
#define LV_USE_HAL_UCOSIII          0

/* 1: Enable HAL for ThreadX */
#define LV_USE_HAL_THREADX          0

/* 1: Enable HAL for Azure RTOS */
#define LV_USE_HAL_AZURE_RTOS       0

/* 1: Enable HAL for AWS FreeRTOS */
#define LV_USE_HAL_AWS_FREERTOS     0

/* 1: Enable HAL for Google Fuchsia */
#define LV_USE_HAL_FUCHSIA          0

/* 1: Enable HAL for Apple iOS */
#define LV_USE_HAL_IOS              0

/* 1: Enable HAL for Apple macOS */
#define LV_USE_HAL_MACOS            0

/* 1: Enable HAL for Google Android */
#define LV_USE_HAL_ANDROID          0

/* 1: Enable HAL for Google Chrome OS */
#define LV_USE_HAL_CHROME_OS        0

/* 1: Enable HAL for Microsoft Windows */
#define LV_USE_HAL_WINDOWS          0

/* 1: Enable HAL for Microsoft Xbox */
#define LV_USE_HAL_XBOX             0

/* 1: Enable HAL for Sony PlayStation */
#define LV_USE_HAL_PLAYSTATION      0

/* 1: Enable HAL for Nintendo Switch */
#define LV_USE_HAL_NINTENDO_SWITCH  0

/* 1: Enable HAL for OpenHarmony */
#define LV_USE_HAL_OPENHARMONY      0

/* 1: Enable HAL for AliOS Things */
#define LV_USE_HAL_ALIOS_THINGS     0

/* 1: Enable HAL for TencentOS Tiny */
#define LV_USE_HAL_TENCENTOS_TINY   0

/*==================
   OS settings
 *==================*/

/* 1: Enable OS (operating system) support */
#define LV_USE_OS                   0

#if LV_USE_OS
    /* 1: Enable FreeRTOS */
    #define LV_USE_OS_FREERTOS         0
    
    /* 1: Enable Zephyr */
    #define LV_USE_OS_ZEPHYR           0
    
    /* 1: Enable Mbed */
    #define LV_USE_OS_MBED             0
    
    /* 1: Enable QP */
    #define LV_USE_OS_QP               0
    
    /* 1: Enable RT-Thread */
    #define LV_USE_OS_RTTHREAD         0
    
    /* 1: Enable UCOS-III */
    #define LV_USE_OS_UCOSIII          0
    
    /* 1: Enable ThreadX */
    #define LV_USE_OS_THREADX          0
    
    /* 1: Enable Azure RTOS */
    #define LV_USE_OS_AZURE_RTOS       0
    
    /* 1: Enable AWS FreeRTOS */
    #define LV_USE_OS_AWS_FREERTOS     0
    
    /* 1: Enable Google Fuchsia */
    #define LV_USE_OS_FUCHSIA          0
    
    /* 1: Enable Apple iOS */
    #define LV_USE_OS_IOS              0
    
    /* 1: Enable Apple macOS */
    #define LV_USE_OS_MACOS            0
    
    /* 1: Enable Google Android */
    #define LV_USE_OS_ANDROID          0
    
    /* 1: Enable Google Chrome OS */
    #define LV_USE_OS_CHROME_OS        0
    
    /* 1: Enable Microsoft Windows */
    #define LV_USE_OS_WINDOWS          0
    
    /* 1: Enable Microsoft Xbox */
    #define LV_USE_OS_XBOX             0
    
    /* 1: Enable Sony PlayStation */
    #define LV_USE_OS_PLAYSTATION      0
    
    /* 1: Enable Nintendo Switch */
    #define LV_USE_OS_NINTENDO_SWITCH  0
    
    /* 1: Enable OpenHarmony */
    #define LV_USE_OS_OPENHARMONY      0
    
    /* 1: Enable AliOS Things */
    #define LV_USE_OS_ALIOS_THINGS     0
    
    /* 1: Enable TencentOS Tiny */
    #define LV_USE_OS_TENCENTOS_TINY   0
#endif

/*==================
   Log settings
 *==================*/

/* 1: Enable log */
#define LV_USE_LOG                  0

#if LV_USE_LOG
    /* How important log should be added: 
     * LV_LOG_LEVEL_TRACE       A lot of logs to give detailed information
     * LV_LOG_LEVEL_INFO        Log important events
     * LV_LOG_LEVEL_WARN        Log if something unwanted happened but didn't cause a problem
     * LV_LOG_LEVEL_ERROR       Only critical issues
     * LV_LOG_LEVEL_NONE        Do not log anything
     */
    #define LV_LOG_LEVEL    LV_LOG_LEVEL_WARN
    
    /* 1: Print the log with `printf` */
    #define LV_LOG_PRINTF   1
    
    /* 1: Print date and time */
    #define LV_LOG_USE_DATE 0
    
    /* 1: Use a custom print function */
    #define LV_LOG_CUSTOM   0
    #if LV_LOG_CUSTOM
        #define LV_LOG_PRINTF(level, fmt, ...)  my_print(level, fmt, ##__VA_ARGS__)
    #endif
#endif

/*==================
   Assert settings
 *==================*/

/* 1: Enable assert */
#define LV_USE_ASSERT               1

#if LV_USE_ASSERT
    /* 1: Print assert message */
    #define LV_ASSERT_PRINTF 1
    
    /* 1: Stop the execution on assert */
    #define LV_ASSERT_STOP   1
    
    /* Custom assert handler */
    #define LV_ASSERT_HANDLER_INCLUDE <stdint.h>
    #define LV_ASSERT_HANDLER while(1);
#endif

/*==================
   Debug settings
 *==================*/

/* 1: Enable debug */
#define LV_USE_DEBUG                0

#if LV_USE_DEBUG
    /* 1: Enable debug for memory */
    #define LV_DEBUG_MEMORY            0
    
    /* 1: Enable debug for timers */
    #define LV_DEBUG_TIMER             0
    
    /* 1: Enable debug for objects */
    #define LV_DEBUG_OBJECT            0
    
    /* 1: Enable debug for styles */
    #define LV_DEBUG_STYLE             0
    
    /* 1: Enable debug for animations */
    #define LV_DEBUG_ANIMATION         0
    
    /* 1: Enable debug for inputs */
    #define LV_DEBUG_INDEV             0
    
    /* 1: Enable debug for displays */
    #define LV_DEBUG_DISPLAY           0
    
    /* 1: Enable debug for files */
    #define LV_DEBUG_FILE              0
    
    /* 1: Enable debug for images */
    #define LV_DEBUG_IMAGE             0
    
    /* 1: Enable debug for fonts */
    #define LV_DEBUG_FONT              0
    
    /* 1: Enable debug for text */
    #define LV_DEBUG_TEXT              0
    
    /* 1: Enable debug for draw */
    #define LV_DEBUG_DRAW              0
    
    /* 1: Enable debug for blend */
    #define LV_DEBUG_BLEND             0
    
    /* 1: Enable debug for gradient */
    #define LV_DEBUG_GRADIENT          0
    
    /* 1: Enable debug for mask */
    #define LV_DEBUG_MASK              0
    
    /* 1: Enable debug for matrix */
    #define LV_DEBUG_MATRIX            0
    
    /* 1: Enable debug for cache */
    #define LV_DEBUG_CACHE             0
    
    /* 1: Enable debug for profiler */
    #define LV_DEBUG_PROFILER          0
    
    /* 1: Enable debug for trace */
    #define LV_DEBUG_TRACE             0
#endif

/*==================
   Trace settings
 *==================*/

/* 1: Enable trace */
#define LV_USE_TRACE                0

#if LV_USE_TRACE
    /* 1: Trace object creation */
    #define LV_TRACE_OBJ_CREATE        0
    
    /* 1: Trace object deletion */
    #define LV_TRACE_OBJ_DELETE        0
    
    /* 1: Trace object event handling */
    #define LV_TRACE_OBJ_EVENT         0
    
    /* 1: Trace object drawing */
    #define LV_TRACE_OBJ_DRAW          0
    
    /* 1: Trace object style */
    #define LV_TRACE_OBJ_STYLE         0
    
    /* 1: Trace object layout */
    #define LV_TRACE_OBJ_LAYOUT        0
    
    /* 1: Trace display refresh */
    #define LV_TRACE_DISP_REFRESH      0
    
    /* 1: Trace display flush */
    #define LV_TRACE_DISP_FLUSH        0
    
    /* 1: Trace input device */
    #define LV_TRACE_INDEV             0
    
    /* 1: Trace animation */
    #define LV_TRACE_ANIM              0
    
    /* 1: Trace timer */
    #define LV_TRACE_TIMER             0
    
    /* 1: Trace memory */
    #define LV_TRACE_MEM               0
    
    /* 1: Trace file */
    #define LV_TRACE_FILE              0
    
    /* 1: Trace image */
    #define LV_TRACE_IMAGE             0
    
    /* 1: Trace font */
    #define LV_TRACE_FONT              0
    
    /* 1: Trace text */
    #define LV_TRACE_TEXT              0
    
    /* 1: Trace draw */
    #define LV_TRACE_DRAW              0
    
    /* 1: Trace blend */
    #define LV_TRACE_BLEND             0
    
    /* 1: Trace gradient */
    #define LV_TRACE_GRADIENT          0
    
    /* 1: Trace mask */
    #define LV_TRACE_MASK              0
    
    /* 1: Trace matrix */
    #define LV_TRACE_MATRIX            0
    
    /* 1: Trace cache */
    #define LV_TRACE_CACHE             0
    
    /* 1: Trace profiler */
    #define LV_TRACE_PROFILER          0
#endif

/*==================
   Profiler settings
 *==================*/

/* 1: Enable profiler */
#define LV_USE_PROFILER             0

#if LV_USE_PROFILER
    /* 1: Profile CPU usage */
    #define LV_PROFILER_CPU            0
    
    /* 1: Profile memory usage */
    #define LV_PROFILER_MEM            0
    
    /* 1: Profile draw time */
    #define LV_PROFILER_DRAW           0
    
    /* 1: Profile refresh time */
    #define LV_PROFILER_REFRESH        0
    
    /* 1: Profile input device */
    #define LV_PROFILER_INDEV          0
    
    /* 1: Profile animation */
    #define LV_PROFILER_ANIM           0
    
    /* 1: Profile timer */
    #define LV_PROFILER_TIMER          0
    
    /* 1: Profile file */
    #define LV_PROFILER_FILE           0
    
    /* 1: Profile image */
    #define LV_PROFILER_IMAGE          0
    
    /* 1: Profile font */
    #define LV_PROFILER_FONT           0
    
    /* 1: Profile text */
    #define LV_PROFILER_TEXT           0
    
    /* 1: Profile draw */
    #define LV_PROFILER_DRAW           0
    
    /* 1: Profile blend */
    #define LV_PROFILER_BLEND          0
    
    /* 1: Profile gradient */
    #define LV_PROFILER_GRADIENT       0
    
    /* 1: Profile mask */
    #define LV_PROFILER_MASK           0
    
    /* 1: Profile matrix */
    #define LV_PROFILER_MATRIX         0
    
    /* 1: Profile cache */
    #define LV_PROFILER_CACHE          0
#endif

/*==================
   Memory monitor settings
 *==================*/

/* 1: Enable memory monitor */
#define LV_USE_MEM_MONITOR          0

#if LV_USE_MEM_MONITOR
    /* Memory monitor update period [ms] */
    #define LV_MEM_MONITOR_PERIOD      1000
    
    /* Memory monitor show threshold [bytes] */
    #define LV_MEM_MONITOR_THRESHOLD   (LV_MEM_SIZE / 10)
#endif

/*==================
   Disable optional libraries to reduce FLASH
 *==================*/
#define LV_USE_QRCODE               0
#define LV_USE_BARCODE              0

/*==================
   End of configuration
 *==================*/

/* Minimal override for STM32F103C8 (64KB flash) - keep only essentials */
/* Reduce memory usage */
#undef LV_MEM_SIZE
#define LV_MEM_SIZE                (4 * 1024U)

/* Monochrome OLED */
#undef LV_COLOR_DEPTH
#define LV_COLOR_DEPTH            1

/* Disable heavy libraries and decoders */
#undef LV_USE_QRCODE
#undef LV_USE_BARCODE
#undef LV_USE_FREETYPE
#undef LV_USE_RLOTTIE
#undef LV_USE_TINY_TTF

/* Disable themes, complex drawing and optional features */
#undef LV_USE_THEME_DEFAULT
#define LV_USE_THEME_DEFAULT       0
#undef LV_USE_THEME_SIMPLE
#define LV_USE_THEME_SIMPLE        0
#undef LV_USE_ANIMATION
#define LV_USE_ANIMATION          0
#undef LV_USE_OPA
#define LV_USE_OPA                0
#undef LV_USE_GRADIENT
#define LV_USE_GRADIENT           0
#undef LV_USE_TRANSFORM
#define LV_USE_TRANSFORM          0
#undef LV_USE_ANTIALIAS
#define LV_USE_ANTIALIAS          0

/* Widgets: keep only label and button (add more only if needed) */
#undef LV_USE_BUTTON
#define LV_USE_BUTTON              1
#undef LV_USE_LABEL
#define LV_USE_LABEL               1
#undef LV_USE_IMAGE
#define LV_USE_IMAGE               0
#undef LV_USE_CANVAS
#define LV_USE_CANVAS              0
#undef LV_USE_TABLE
#define LV_USE_TABLE               0
#undef LV_USE_CHART
#define LV_USE_CHART               0
#undef LV_USE_TEXTAREA
#define LV_USE_TEXTAREA            0
#undef LV_USE_KEYBOARD
#define LV_USE_KEYBOARD            0
#undef LV_USE_DROPDOWN
#define LV_USE_DROPDOWN            0
#undef LV_USE_LIST
#define LV_USE_LIST                0
#undef LV_USE_SPAN
#define LV_USE_SPAN                0

/* Disable file systems, codecs and examples/demos */
#undef LV_USE_FS
#define LV_USE_FS                  0
#undef CONFIG_LV_BUILD_EXAMPLES
#define CONFIG_LV_BUILD_EXAMPLES   OFF
#undef CONFIG_LV_BUILD_DEMOS
#define CONFIG_LV_BUILD_DEMOS      OFF

#endif /*LV_CONF_H*/

#endif /*End of "1" to enable content*/
/* clang-format on */
