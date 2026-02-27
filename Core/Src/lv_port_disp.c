#include "lv_port_disp.h"
#include "ssd1306.h"

#define MY_DISP_HOR_RES    SSD1306_WIDTH
#define MY_DISP_VER_RES    SSD1306_HEIGHT

static I2C_HandleTypeDef *h_i2c;
static uint8_t disp_buf[MY_DISP_HOR_RES * MY_DISP_VER_RES / 8];

/**
 * Flush the content of the internal buffer the specific area on the display.
 * @param disp pointer to a display driver to flush
 * @param area full area to be flushed
 * @param px_map a buffer of the pixels to be flushed
 */
static void disp_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * px_map)
{
    /* The most simple case (but might be slow):
     * Copy the px_map to the display buffer and then update the whole screen.
     * For monochrome SSD1306, the format often needs conversion.
     */
    
    for(int32_t y = area->y1; y <= area->y2; y++) {
        for(int32_t x = area->x1; x <= area->x2; x++) {
            /* LVGL monochrome buffer: 1 byte = 8 horizontal pixels
             * SSD1306 buffer: 1 byte = 8 vertical pixels
             */
            bool pixel_on = (px_map[(y * (area->x2 - area->x1 + 1) + x) / 8] & (1 << (7 - (x % 8)))) ? true : false;
            
            if(pixel_on) {
                disp_buf[x + (y / 8) * MY_DISP_HOR_RES] |= (1 << (y % 8));
            } else {
                disp_buf[x + (y / 8) * MY_DISP_HOR_RES] &= ~(1 << (y % 8));
            }
        }
    }

    /* If this is the last part of the screen, update it */
    if(lv_display_flush_is_last(disp)) {
        SSD1306_UpdateScreen(h_i2c, disp_buf);
    }

    /* IMPORTANT!!!
     * Inform LVGL that you are ready with the flushing and the buffer is freed */
    lv_display_flush_ready(disp);
}

void lv_port_disp_init(I2C_HandleTypeDef *hi2c)
{
    h_i2c = hi2c;

    /* Initialize the display hardware */
    SSD1306_Init(h_i2c);

    /* Create a display */
    lv_display_t * disp = lv_display_create(MY_DISP_HOR_RES, MY_DISP_VER_RES);

    /* Set the flush callback */
    lv_display_set_flush_cb(disp, disp_flush);

    /* Set a buffer for LVGL to use. 
     * For monochrome, we can use a buffer that is 1/8th of the screen size for a full refresh.
     */
    static uint8_t buf1[MY_DISP_HOR_RES * MY_DISP_VER_RES / 8];
    lv_display_set_buffers(disp, buf1, NULL, sizeof(buf1), LV_DISPLAY_RENDER_MODE_FULL);
}
