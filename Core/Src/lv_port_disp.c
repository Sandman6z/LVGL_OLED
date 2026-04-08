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
    uint32_t stride = (area->x2 - area->x1 + 1 + 7) / 8;  // 每行字节数（1-bit一个像素）

    for(uint16_t y = area->y1; y <= area->y2; y++)
    {
        for(uint16_t x = area->x1; x <= area->x2; x++)
        {
            uint32_t row_offset = (y - area->y1) * stride;
            uint32_t byte_pos = row_offset + (x - area->x1) / 8;
            uint32_t bit_pos = (x - area->x1) % 8;

            uint8_t color = (px_map[byte_pos] >> bit_pos) & 0x01;
            OLED_DrawPixel(x, y, color);
        }
    }
    OLED_Update();
    lv_display_flush_ready(disp);
}

void lv_port_disp_init(void)
{
    /* Create display with OLED resolution */
    lv_display_t * disp = lv_display_create(OLED_WIDTH, OLED_HEIGHT);

    /* Set buffer - for 1-bit format, buffer size = width * height / 8 */
    static uint8_t buf_1[OLED_WIDTH * OLED_HEIGHT / 8];
    lv_display_set_buffers(disp, buf_1, NULL, OLED_WIDTH * OLED_HEIGHT / 8, LV_DISPLAY_RENDER_MODE_FULL);

    /* Set flush callback and color format */
    lv_display_set_flush_cb(disp, disp_flush);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_I1);  /* 1-bit indexed color */
}

/* USER CODE END 1 */