/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    oled_ui.h
  * @brief   Simple UI library for OLED display
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef __OLED_UI_H__
#define __OLED_UI_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* Simple 5x7 font for ASCII characters */
void OLED_DrawChar(uint8_t x, uint8_t y, char ch, uint8_t color);
void OLED_DrawString(uint8_t x, uint8_t y, const char* str, uint8_t color);
void OLED_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t color);
void OLED_DrawRoundRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t radius, uint8_t color);
void OLED_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t color);
void OLED_FillRoundRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t radius, uint8_t color);
void OLED_DrawButton(uint8_t x, uint8_t y, uint8_t w, uint8_t h, const char* text, uint8_t pressed);

#ifdef __cplusplus
}
#endif

#endif /* __OLED_UI_H__ */
