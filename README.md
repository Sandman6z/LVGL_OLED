# STM32F103 LVGL v9 + SSD1306 (I2C) Porting Guide

This project contains the necessary drivers and configuration files to port the latest LVGL (v9.x) to an STM32F103C8T6 microcontroller with a 0.96" I2C OLED display (SSD1306/SSD1315).

## Prerequisites
- STM32CubeIDE or Keil MDK
- STM32CubeMX (configured for I2C1 and System Clock)
- [LVGL Source Code](https://github.com/lvgl/lvgl) (Download and place in the root directory as `lvgl/`)

## Project Structure
- `lvgl/` - The LVGL library (You need to download this)
- `Drivers/SSD1306/` - SSD1306 I2C driver (commands, data, and full screen update)
- `Core/Inc/lv_conf.h` - LVGL configuration for monochrome displays
- `Core/Src/lv_port_disp.c` - LVGL display porting layer (flush callback)
- `Core/Inc/lv_port_disp.h` - Porting header

## How to use
1.  **I2C Configuration**: Use CubeMX to enable I2C1 (Fast Mode 400kHz recommended).
2.  **Add Files**: Add the `Drivers` and `lvgl` folders to your project's include paths.
3.  **Initialization**:
    - Call `lv_init()` in `main.c`.
    - Call `lv_port_disp_init(&hi2c1)`.
4.  **Main Loop**: Call `lv_timer_handler()` every 5-10ms in your main loop.

## Notes
- **Memory**: STM32F103C8T6 has limited RAM (20KB). The `lv_conf.h` is configured to use ~8KB for the heap.
- **Monochrome**: `LV_COLOR_DEPTH` is set to 1.
- **Tick**: Custom tick is enabled using `HAL_GetTick()`, so no need to modify `stm32f1xx_it.c`.
