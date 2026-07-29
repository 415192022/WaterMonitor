#ifndef __DRV_ILI9341_H
#define __DRV_ILI9341_H

#include "bsp_gpio.h"
#include "bsp_fsmc.h"

#define DRV_LCD_BL_PORT         GPIOB
#define DRV_LCD_BL_PIN          BSP_GPIO_PIN0
#define DRV_LCD_BL(x)           bsp_gpio_pin_set(DRV_LCD_BL_PORT, DRV_LCD_BL_PIN, x)

#define DRV_LCD                 BSP_FSMC_LCD

typedef struct
{
    uint16_t width;
    uint16_t height;
    uint16_t id;
    uint8_t dir;
    uint16_t wramcmd;
    uint16_t setxcmd;
    uint16_t setycmd;
} drv_lcd_dev_t;

extern drv_lcd_dev_t drv_lcd_dev;
extern uint32_t drv_lcd_point_color;
extern uint32_t drv_lcd_back_color;

#define DRV_LCD_L2R_U2D     0
#define DRV_LCD_L2R_D2U     1
#define DRV_LCD_R2L_U2D     2
#define DRV_LCD_R2L_D2U     3
#define DRV_LCD_U2D_L2R     4
#define DRV_LCD_U2D_R2L     5
#define DRV_LCD_D2U_L2R     6
#define DRV_LCD_D2U_R2L     7

#define DRV_LCD_DFT_SCAN_DIR    DRV_LCD_L2R_U2D

#define DRV_LCD_WHITE       0xFFFF
#define DRV_LCD_BLACK       0x0000
#define DRV_LCD_RED         0xF800
#define DRV_LCD_GREEN       0x07E0
#define DRV_LCD_BLUE        0x001F
#define DRV_LCD_MAGENTA     0XF81F
#define DRV_LCD_YELLOW      0XFFE0
#define DRV_LCD_CYAN        0X07FF
#define DRV_LCD_BROWN       0XBC40
#define DRV_LCD_GRAY        0X8430
#define DRV_LCD_LGRAY       0XC618
#define DRV_LCD_GRAYBLUE    0X5458

#define SSD_HOR_RESOLUTION      800
#define SSD_VER_RESOLUTION      480
#define SSD_HOR_PULSE_WIDTH     1
#define SSD_HOR_BACK_PORCH      46
#define SSD_HOR_FRONT_PORCH     210
#define SSD_VER_PULSE_WIDTH     1
#define SSD_VER_BACK_PORCH      23
#define SSD_VER_FRONT_PORCH     22
#define SSD_HT          (SSD_HOR_RESOLUTION + SSD_HOR_BACK_PORCH + SSD_HOR_FRONT_PORCH)
#define SSD_HPS         (SSD_HOR_BACK_PORCH)
#define SSD_VT          (SSD_VER_RESOLUTION + SSD_VER_BACK_PORCH + SSD_VER_FRONT_PORCH)
#define SSD_VPS         (SSD_VER_BACK_PORCH)

void drv_lcd_init(void);
void drv_lcd_display_on(void);
void drv_lcd_display_off(void);
void drv_lcd_scan_dir(uint8_t dir);
void drv_lcd_display_dir(uint8_t dir);

void drv_lcd_write_ram_prepare(void);
void drv_lcd_set_cursor(uint16_t x, uint16_t y);
void drv_lcd_set_window(uint16_t sx, uint16_t sy, uint16_t width, uint16_t height);
void drv_lcd_draw_point(uint16_t x, uint16_t y, uint32_t color);
void drv_lcd_clear(uint16_t color);
void drv_lcd_fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint32_t color);
void drv_lcd_draw_hline(uint16_t x, uint16_t y, uint16_t len, uint16_t color);
void drv_lcd_draw_line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void drv_lcd_draw_rectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void drv_lcd_draw_circle(uint16_t x0, uint16_t y0, uint8_t r, uint16_t color);

void drv_lcd_show_char(uint16_t x, uint16_t y, char chr, uint8_t size, uint8_t mode, uint16_t color);
void drv_lcd_show_num(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint16_t color);
void drv_lcd_show_xnum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color);
void drv_lcd_show_string(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t size, char *p, uint16_t color);

#endif