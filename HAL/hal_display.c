#include "hal_display.h"
#include "drv_ili9341.h"

void hal_display_init(void)
{
    drv_lcd_init();
}

void hal_display_clear(uint16_t color)
{
    drv_lcd_clear(color);
}

void hal_display_draw_point(uint16_t x, uint16_t y, uint16_t color)
{
    drv_lcd_draw_point(x, y, color);
}

void hal_display_draw_line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    drv_lcd_draw_line(x1, y1, x2, y2, color);
}

void hal_display_draw_rect(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    drv_lcd_draw_rectangle(x1, y1, x2, y2, color);
}

void hal_display_fill_rect(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    drv_lcd_fill(x1, y1, x2, y2, color);
}

void hal_display_show_string(uint16_t x, uint16_t y, uint8_t size, char *str, uint16_t color)
{
    drv_lcd_show_string(x, y, 240, 320, size, str, color);
}

void hal_display_show_num(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint16_t color)
{
    drv_lcd_show_num(x, y, num, len, size, color);
}

uint16_t hal_display_get_width(void)
{
    return drv_lcd_dev.width;
}

uint16_t hal_display_get_height(void)
{
    return drv_lcd_dev.height;
}