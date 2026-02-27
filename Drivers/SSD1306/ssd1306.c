#include "ssd1306.h"

void SSD1306_WriteCommand(I2C_HandleTypeDef *hi2c, uint8_t byte) {
    HAL_I2C_Mem_Write(hi2c, SSD1306_I2C_ADDR, 0x00, 1, &byte, 1, HAL_MAX_DELAY);
}

void SSD1306_WriteData(I2C_HandleTypeDef *hi2c, uint8_t *buffer, size_t size) {
    HAL_I2C_Mem_Write(hi2c, SSD1306_I2C_ADDR, 0x40, 1, buffer, size, HAL_MAX_DELAY);
}

void SSD1306_Clear(I2C_HandleTypeDef *hi2c) {
    uint8_t buffer[1024] = {0};
    SSD1306_UpdateScreen(hi2c, buffer);
}

void SSD1306_Init(I2C_HandleTypeDef *hi2c) {
    HAL_Delay(100);

    SSD1306_WriteCommand(hi2c, SSD1306_DISPLAYOFF);

    SSD1306_WriteCommand(hi2c, SSD1306_SETDISPLAYCLOCKDIV);
    SSD1306_WriteCommand(hi2c, 0x80);

    SSD1306_WriteCommand(hi2c, SSD1306_SETMULTIPLEX);
    SSD1306_WriteCommand(hi2c, 0x3F);

    SSD1306_WriteCommand(hi2c, SSD1306_SETDISPLAYOFFSET);
    SSD1306_WriteCommand(hi2c, 0x00);

    SSD1306_WriteCommand(hi2c, SSD1306_SETSTARTLINE | 0x00);

    SSD1306_WriteCommand(hi2c, SSD1306_CHARGEPUMP);
    SSD1306_WriteCommand(hi2c, 0x14);

    SSD1306_WriteCommand(hi2c, SSD1306_MEMORYMODE);
    SSD1306_WriteCommand(hi2c, 0x00); // Horizontal addressing mode

    SSD1306_WriteCommand(hi2c, SSD1306_SEGREMAP | 0x01);
    SSD1306_WriteCommand(hi2c, SSD1306_COMSCANDEC);

    SSD1306_WriteCommand(hi2c, SSD1306_SETCOMPINS);
    SSD1306_WriteCommand(hi2c, 0x12);

    SSD1306_WriteCommand(hi2c, SSD1306_SETCONTRAST);
    SSD1306_WriteCommand(hi2c, 0xCF);

    SSD1306_WriteCommand(hi2c, SSD1306_SETPRECHARGE);
    SSD1306_WriteCommand(hi2c, 0xF1);

    SSD1306_WriteCommand(hi2c, SSD1306_SETVCOMDETECT);
    SSD1306_WriteCommand(hi2c, 0x40);

    SSD1306_WriteCommand(hi2c, SSD1306_DISPLAYALLON_RESUME);
    SSD1306_WriteCommand(hi2c, SSD1306_NORMALDISPLAY);
    SSD1306_WriteCommand(hi2c, SSD1306_DISPLAYON);

    SSD1306_Clear(hi2c);
}

void SSD1306_UpdateScreen(I2C_HandleTypeDef *hi2c, uint8_t *buffer) {
    // Set Column Address
    SSD1306_WriteCommand(hi2c, SSD1306_COLUMNADDR);
    SSD1306_WriteCommand(hi2c, 0);
    SSD1306_WriteCommand(hi2c, SSD1306_WIDTH - 1);

    // Set Page Address
    SSD1306_WriteCommand(hi2c, SSD1306_PAGEADDR);
    SSD1306_WriteCommand(hi2c, 0);
    SSD1306_WriteCommand(hi2c, 7);

    // Send the buffer (128x64 pixels / 8 bits per pixel = 1024 bytes)
    SSD1306_WriteData(hi2c, buffer, 1024);
}
