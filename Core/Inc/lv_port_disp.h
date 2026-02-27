#ifndef __LV_PORT_DISP_H__
#define __LV_PORT_DISP_H__

#include "lvgl/lvgl.h"
#include "stm32f1xx_hal.h"

void lv_port_disp_init(I2C_HandleTypeDef *hi2c);

#endif /* __LV_PORT_DISP_H__ */
