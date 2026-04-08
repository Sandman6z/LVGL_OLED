/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    oled_ui.c
  * @brief   Simple UI library implementation
  ******************************************************************************
  */
/* USER CODE END Header */
#include "oled_ui.h"
#include "oled.h"
#include <string.h>

/* Simple 5x7 ASCII font (space to ~) */
static const uint8_t font5x7[][5] = {
    {0x00, 0x00, 0x00, 0x00, 0x00}, // Space
    {0x00, 0x00, 0x5F, 0x00, 0x00}, // !
    {0x00, 0x07, 0x00, 0x07, 0x00}, // "
    {0x14, 0x7F, 0x14, 0x7F, 0x14}, // #
    {0x24, 0x2A, 0x7F, 0x2A, 0x12}, // $
    {0x23, 0x13, 0x08, 0x64, 0x62}, // %
    {0x36, 0x49, 0x55, 0x22, 0x50}, // &
    {0x00, 0x05, 0x03, 0x00, 0x00}, // '
    {0x00, 0x1C, 0x22, 0x41, 0x00}, // (
    {0x00, 0x41, 0x22, 0x1C, 0x00}, // )
    {0x14, 0x08, 0x3E, 0x08, 0x14}, // *
    {0x08, 0x08, 0x3E, 0x08, 0x08}, // +
    {0x00, 0x50, 0x30, 0x00, 0x00}, // ,
    {0x08, 0x08, 0x08, 0x08, 0x08}, // -
    {0x00, 0x60, 0x60, 0x00, 0x00}, // .
    {0x20, 0x10, 0x08, 0x04, 0x02}, // /
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
    {0x00, 0x36, 0x36, 0x00, 0x00}, // :
    {0x00, 0x56, 0x36, 0x00, 0x00}, // ;
    {0x08, 0x14, 0x22, 0x41, 0x00}, // <
    {0x14, 0x14, 0x14, 0x14, 0x14}, // =
    {0x00, 0x41, 0x22, 0x14, 0x08}, // >
    {0x02, 0x01, 0x51, 0x09, 0x06}, // ?
    {0x32, 0x49, 0x79, 0x41, 0x3E}, // @
    {0x7E, 0x11, 0x11, 0x11, 0x7E}, // A
    {0x7F, 0x49, 0x49, 0x49, 0x36}, // B
    {0x3E, 0x41, 0x41, 0x41, 0x22}, // C
    {0x7F, 0x41, 0x41, 0x22, 0x1C}, // D
    {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
    {0x7F, 0x09, 0x09, 0x09, 0x01}, // F
    {0x3E, 0x41, 0x49, 0x49, 0x7A}, // G
    {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
    {0x00, 0x41, 0x7F, 0x41, 0x00}, // I
    {0x20, 0x40, 0x41, 0x3F, 0x01}, // J
    {0x7F, 0x08, 0x14, 0x22, 0x41}, // K
    {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
    {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // M
    {0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
    {0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
    {0x7F, 0x09, 0x09, 0x09, 0x06}, // P
    {0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
    {0x7F, 0x09, 0x19, 0x29, 0x46}, // R
    {0x46, 0x49, 0x49, 0x49, 0x31}, // S
    {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
    {0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
    {0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
    {0x3F, 0x40, 0x38, 0x40, 0x3F}, // W
    {0x63, 0x14, 0x08, 0x14, 0x63}, // X
    {0x07, 0x08, 0x70, 0x08, 0x07}, // Y
    {0x61, 0x51, 0x49, 0x45, 0x43}, // Z
};

void OLED_DrawChar(uint8_t x, uint8_t y, char ch, uint8_t color)
{
    if(ch < ' ' || ch > 'Z') ch = ' ';

    const uint8_t* font_data = font5x7[ch - ' '];

    for(uint8_t i = 0; i < 5; i++)
    {
        for(uint8_t j = 0; j < 7; j++)
        {
            if(font_data[i] & (1 << j))
            {
                OLED_DrawPixel(x + i, y + j, color);
            }
        }
    }
}

void OLED_DrawString(uint8_t x, uint8_t y, const char* str, uint8_t color)
{
    uint8_t pos_x = x;
    while(*str)
    {
        OLED_DrawChar(pos_x, y, *str, color);
        pos_x += 6;
        str++;
    }
}

void OLED_DrawRoundRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t radius, uint8_t color)
{
    // Draw corners using circle algorithm
    int16_t f = 1 - radius;
    int16_t ddF_x = 1;
    int16_t ddF_y = -2 * radius;
    int16_t px = 0;
    int16_t py = radius;

    // Draw four corners
    while(px < py)
    {
        if(f >= 0)
        {
            py--;
            ddF_y += 2;
            f += ddF_y;
        }
        px++;
        ddF_x += 2;
        f += ddF_x;

        // Top-left corner
        OLED_DrawPixel(x + radius - px, y + radius - py, color);
        OLED_DrawPixel(x + radius - py, y + radius - px, color);

        // Top-right corner
        OLED_DrawPixel(x + w - radius + px - 1, y + radius - py, color);
        OLED_DrawPixel(x + w - radius + py - 1, y + radius - px, color);

        // Bottom-left corner
        OLED_DrawPixel(x + radius - px, y + h - radius + py - 1, color);
        OLED_DrawPixel(x + radius - py, y + h - radius + px - 1, color);

        // Bottom-right corner
        OLED_DrawPixel(x + w - radius + px - 1, y + h - radius + py - 1, color);
        OLED_DrawPixel(x + w - radius + py - 1, y + h - radius + px - 1, color);
    }

    // Draw straight edges
    // Top and bottom
    for(uint8_t i = radius; i < w - radius; i++)
    {
        OLED_DrawPixel(x + i, y, color);
        OLED_DrawPixel(x + i, y + h - 1, color);
    }

    // Left and right
    for(uint8_t i = radius; i < h - radius; i++)
    {
        OLED_DrawPixel(x, y + i, color);
        OLED_DrawPixel(x + w - 1, y + i, color);
    }
}

void OLED_FillRoundRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t radius, uint8_t color)
{
    // Fill the main rectangle
    OLED_FillRect(x + radius, y, w - 2 * radius, h, color);
    OLED_FillRect(x, y + radius, radius, h - 2 * radius, color);
    OLED_FillRect(x + w - radius, y + radius, radius, h - 2 * radius, color);

    // Fill four corners using circle algorithm
    int16_t f = 1 - radius;
    int16_t ddF_x = 1;
    int16_t ddF_y = -2 * radius;
    int16_t px = 0;
    int16_t py = radius;

    while(px < py)
    {
        if(f >= 0)
        {
            py--;
            ddF_y += 2;
            f += ddF_y;
        }
        px++;
        ddF_x += 2;
        f += ddF_x;

        // Fill corner quadrants
        for(int16_t i = 0; i <= px; i++)
        {
            // Top-left
            OLED_DrawPixel(x + radius - i, y + radius - py, color);
            // Top-right
            OLED_DrawPixel(x + w - radius + i - 1, y + radius - py, color);
            // Bottom-left
            OLED_DrawPixel(x + radius - i, y + h - radius + py - 1, color);
            // Bottom-right
            OLED_DrawPixel(x + w - radius + i - 1, y + h - radius + py - 1, color);
        }

        for(int16_t i = 0; i <= py; i++)
        {
            // Top-left
            OLED_DrawPixel(x + radius - i, y + radius - px, color);
            // Top-right
            OLED_DrawPixel(x + w - radius + i - 1, y + radius - px, color);
            // Bottom-left
            OLED_DrawPixel(x + radius - i, y + h - radius + px - 1, color);
            // Bottom-right
            OLED_DrawPixel(x + w - radius + i - 1, y + h - radius + px - 1, color);
        }
    }
}

void OLED_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t color)
{
    // Top and bottom lines
    for(uint8_t i = 0; i < w; i++)
    {
        OLED_DrawPixel(x + i, y, color);
        OLED_DrawPixel(x + i, y + h - 1, color);
    }

    // Left and right lines
    for(uint8_t i = 0; i < h; i++)
    {
        OLED_DrawPixel(x, y + i, color);
        OLED_DrawPixel(x + w - 1, y + i, color);
    }
}

void OLED_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t color)
{
    for(uint8_t i = 0; i < h; i++)
    {
        for(uint8_t j = 0; j < w; j++)
        {
            OLED_DrawPixel(x + j, y + i, color);
        }
    }
}

void OLED_DrawButton(uint8_t x, uint8_t y, uint8_t w, uint8_t h, const char* text, uint8_t pressed)
{
    uint8_t radius = 4;  // 圆角半径设置为4像素

    // Draw button background with rounded corners
    if(pressed)
    {
        OLED_FillRoundRect(x, y, w, h, radius, 1);
    }
    else
    {
        OLED_FillRoundRect(x, y, w, h, radius, 0);
        OLED_DrawRoundRect(x, y, w, h, radius, 1);
    }

    // Calculate text position (center)
    uint8_t text_len = strlen(text);
    uint8_t text_width = text_len * 6 - 1;
    uint8_t text_x = x + (w - text_width) / 2;
    uint8_t text_y = y + (h - 7) / 2;

    // Draw text
    OLED_DrawString(text_x, text_y, text, pressed ? 0 : 1);
}
