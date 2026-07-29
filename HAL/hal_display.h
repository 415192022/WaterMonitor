#ifndef __HAL_DISPLAY_H
#define __HAL_DISPLAY_H

#include <stdint.h>

#define HAL_COLOR_WHITE     0xFFFF
#define HAL_COLOR_BLACK     0x0000
#define HAL_COLOR_RED       0xF800
#define HAL_COLOR_GREEN     0x07E0
#define HAL_COLOR_BLUE      0x001F
#define HAL_COLOR_MAGENTA   0XF81F
#define HAL_COLOR_YELLOW    0XFFE0
#define HAL_COLOR_CYAN      0X07FF
#define HAL_COLOR_BROWN     0XBC40
#define HAL_COLOR_GRAY      0X8430
#define HAL_COLOR_LGRAY     0XC618

void hal_display_init(void);
void hal_display_clear(uint16_t color);
void hal_display_draw_point(uint16_t x, uint16_t y, uint16_t color);
void hal_display_draw_line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void hal_display_draw_rect(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void hal_display_fill_rect(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void hal_display_show_string(uint16_t x, uint16_t y, uint8_t size, char *str, uint16_t color);
void hal_display_show_num(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint16_t color);
uint16_t hal_display_get_width(void);
uint16_t hal_display_get_height(void);

#endif