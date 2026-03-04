/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    lv_port_disp.c
  * @brief   This file provides code for the configuration
  *          of the LVGL display port.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "lv_port_disp.h"
#include "oled.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* USER CODE BEGIN 1 */
static void disp_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * px_map)
{
    for(uint16_t y = area->y1; y <= area->y2; y++)
    {
        for(uint16_t x = area->x1; x <= area->x2; x++)
        {
            uint8_t color = px_map[(y - area->y1) * (area->x2 - area->x1 + 1) + (x - area->x1)];
            OLED_DrawPixel(x, y, color);
        }
    }
    OLED_Update();
    lv_display_flush_ready(disp);
}

void lv_port_disp_init(void)
{
    static lv_disp_draw_buf_t draw_buf_dsc_1;
    static uint8_t buf_1[OLED_WIDTH * OLED_HEIGHT / 8];
    
    lv_disp_draw_buf_init(&draw_buf_dsc_1, buf_1, NULL, OLED_WIDTH * OLED_HEIGHT / 8);
    
    static lv_display_t * disp;
    disp = lv_display_create(OLED_WIDTH, OLED_HEIGHT);
    lv_display_set_draw_buf(disp, &draw_buf_dsc_1);
    lv_display_set_flush_cb(disp, disp_flush);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_MONOCHROME);
}

/* USER CODE END 1 */