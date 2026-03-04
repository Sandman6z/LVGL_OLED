/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    oled.c
  * @brief   This file provides code for the configuration
  *          of the OLED instances.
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
#include "oled.h"
#include "i2c.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* USER CODE BEGIN 1 */
static uint8_t OLED_Buffer[OLED_WIDTH * OLED_HEIGHT / 8];

static void OLED_WriteCommand(uint8_t cmd)
{
    uint8_t data[2] = {0x00, cmd};
    HAL_I2C_Master_Transmit(&hi2c1, OLED_I2C_ADDR << 1, data, 2, 100);
}

static void OLED_WriteData(uint8_t data)
{
    uint8_t buf[2] = {0x40, data};
    HAL_I2C_Master_Transmit(&hi2c1, OLED_I2C_ADDR << 1, buf, 2, 100);
}

void OLED_Init(void)
{
    HAL_Delay(100);
    
    OLED_WriteCommand(0xAE); // 关闭显示
    OLED_WriteCommand(0x00); // 设置低列地址
    OLED_WriteCommand(0x10); // 设置高列地址
    OLED_WriteCommand(0x40); // 设置起始行地址
    OLED_WriteCommand(0xB0); // 设置页面地址
    OLED_WriteCommand(0x81); // 设置对比度
    OLED_WriteCommand(0xFF); // 对比度设置为最大值
    OLED_WriteCommand(0xA1); // 设置段重定向
    OLED_WriteCommand(0xA6); // 设置正常显示
    OLED_WriteCommand(0xA8); // 设置多路复用率
    OLED_WriteCommand(0x3F); // 1/64占空比
    OLED_WriteCommand(0xC8); // 设置COM扫描方向
    OLED_WriteCommand(0xD3); // 设置显示偏移
    OLED_WriteCommand(0x00); // 无偏移
    OLED_WriteCommand(0xD5); // 设置时钟分频因子
    OLED_WriteCommand(0x80); // 设置为默认值
    OLED_WriteCommand(0xD9); // 设置预充电周期
    OLED_WriteCommand(0xF1); // 设置为默认值
    OLED_WriteCommand(0xDA); // 设置COM硬件引脚配置
    OLED_WriteCommand(0x12); // 设置为默认值
    OLED_WriteCommand(0xDB); // 设置VCOMH
    OLED_WriteCommand(0x40); // 设置为默认值
    OLED_WriteCommand(0x8D); // 电荷泵设置
    OLED_WriteCommand(0x14); // 开启电荷泵
    OLED_WriteCommand(0xAF); // 开启显示
    
    OLED_Clear();
}

void OLED_Clear(void)
{
    for(uint16_t i = 0; i < OLED_WIDTH * OLED_HEIGHT / 8; i++)
    {
        OLED_Buffer[i] = 0x00;
    }
    OLED_Update();
}

void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t color)
{
    if(x >= OLED_WIDTH || y >= OLED_HEIGHT) return;
    
    if(color)
    {
        OLED_Buffer[x + (y / 8) * OLED_WIDTH] |= (1 << (y % 8));
    }
    else
    {
        OLED_Buffer[x + (y / 8) * OLED_WIDTH] &= ~(1 << (y % 8));
    }
}

void OLED_Update(void)
{
    for(uint8_t page = 0; page < 8; page++)
    {
        OLED_WriteCommand(0xB0 + page);
        OLED_WriteCommand(0x00);
        OLED_WriteCommand(0x10);
        
        for(uint8_t column = 0; column < OLED_WIDTH; column++)
        {
            OLED_WriteData(OLED_Buffer[column + page * OLED_WIDTH]);
        }
    }
}

/* USER CODE END 1 */