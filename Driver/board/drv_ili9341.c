#include "stdlib.h"
#include "drv_ili9341.h"
#include "lcdfont.h"
#include "bsp_delay.h"
#include "Debug.h"

uint32_t drv_lcd_point_color = 0XF800;
uint32_t drv_lcd_back_color  = 0XFFFF;

drv_lcd_dev_t drv_lcd_dev;

void drv_lcd_wr_data(volatile uint16_t data)
{
    data = data;
    DRV_LCD->RAM = data;
}

void drv_lcd_wr_regno(volatile uint16_t regno)
{
    regno = regno;
    DRV_LCD->REG = regno;
}

void drv_lcd_write_reg(uint16_t regno, uint16_t data)
{
    DRV_LCD->REG = regno;
    DRV_LCD->RAM = data;
}

static void drv_lcd_opt_delay(uint32_t i)
{
    while (i--);
}

static uint16_t drv_lcd_rd_data(void)
{
    volatile uint16_t ram;
    drv_lcd_opt_delay(2);
    ram = DRV_LCD->RAM;
    return ram;
}

void drv_lcd_write_ram_prepare(void)
{
    DRV_LCD->REG = drv_lcd_dev.wramcmd;
}

uint32_t drv_lcd_read_point(uint16_t x, uint16_t y)
{
    uint16_t r = 0, g = 0, b = 0;

    if (x >= drv_lcd_dev.width || y >= drv_lcd_dev.height)return 0;

    drv_lcd_set_cursor(x, y);

    if (drv_lcd_dev.id == 0X5510)
    {
        drv_lcd_wr_regno(0X2E00);
    }
    else
    {
        drv_lcd_wr_regno(0X2E);
    }

    r = drv_lcd_rd_data();

    if (drv_lcd_dev.id == 0x1963)
    {
        return r;
    }

    r = drv_lcd_rd_data();

    if (drv_lcd_dev.id == 0x7796)
    {
        return r;
    }

    b = drv_lcd_rd_data();
    g = r & 0XFF;
    g <<= 8;
    return (((r >> 11) << 11) | ((g >> 10) << 5) | (b >> 11));
}

void drv_lcd_draw_point(uint16_t x, uint16_t y, uint32_t color)
{
    drv_lcd_set_cursor(x, y);
    drv_lcd_write_ram_prepare();
    DRV_LCD->RAM = color;
}

void drv_lcd_display_on(void)
{
    if (drv_lcd_dev.id == 0X5510)
    {
        drv_lcd_wr_regno(0X2900);
    }
    else
    {
        drv_lcd_wr_regno(0X29);
    }
}

void drv_lcd_display_off(void)
{
    if (drv_lcd_dev.id == 0X5510)
    {
        drv_lcd_wr_regno(0X2800);
    }
    else
    {
        drv_lcd_wr_regno(0X28);
    }
}

void drv_lcd_set_cursor(uint16_t x, uint16_t y)
{
    if (drv_lcd_dev.id == 0X1963)
    {
        if (drv_lcd_dev.dir == 0)
        {
            x = drv_lcd_dev.width - 1 - x;
            drv_lcd_wr_regno(drv_lcd_dev.setxcmd);
            drv_lcd_wr_data(0);
            drv_lcd_wr_data(0);
            drv_lcd_wr_data(x >> 8);
            drv_lcd_wr_data(x & 0XFF);
        }
        else
        {
            drv_lcd_wr_regno(drv_lcd_dev.setxcmd);
            drv_lcd_wr_data(x >> 8);
            drv_lcd_wr_data(x & 0XFF);
            drv_lcd_wr_data((drv_lcd_dev.width - 1) >> 8);
            drv_lcd_wr_data((drv_lcd_dev.width - 1) & 0XFF);
        }

        drv_lcd_wr_regno(drv_lcd_dev.setycmd);
        drv_lcd_wr_data(y >> 8);
        drv_lcd_wr_data(y & 0XFF);
        drv_lcd_wr_data((drv_lcd_dev.height - 1) >> 8);
        drv_lcd_wr_data((drv_lcd_dev.height - 1) & 0XFF);
    }
    else if (drv_lcd_dev.id == 0X5510)
    {
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd);
        drv_lcd_wr_data(x >> 8);
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd + 1);
        drv_lcd_wr_data(x & 0XFF);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd);
        drv_lcd_wr_data(y >> 8);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd + 1);
        drv_lcd_wr_data(y & 0XFF);
    }
    else
    {
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd);
        drv_lcd_wr_data(x >> 8);
        drv_lcd_wr_data(x & 0XFF);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd);
        drv_lcd_wr_data(y >> 8);
        drv_lcd_wr_data(y & 0XFF);
    }
}

void drv_lcd_scan_dir(uint8_t dir)
{
    uint16_t regval = 0;
    uint16_t dirreg = 0;
    uint16_t temp;

    if ((drv_lcd_dev.dir == 1 && drv_lcd_dev.id != 0X1963) || (drv_lcd_dev.dir == 0 && drv_lcd_dev.id == 0X1963))
    {
        switch (dir)
        {
            case 0: dir = 6; break;
            case 1: dir = 7; break;
            case 2: dir = 4; break;
            case 3: dir = 5; break;
            case 4: dir = 1; break;
            case 5: dir = 0; break;
            case 6: dir = 3; break;
            case 7: dir = 2; break;
        }
    }

    switch (dir)
    {
        case 0: regval |= (0 << 7) | (0 << 6) | (0 << 5); break;
        case 1: regval |= (0 << 7) | (0 << 6) | (1 << 5); break;
        case 2: regval |= (0 << 7) | (1 << 6) | (0 << 5); break;
        case 3: regval |= (0 << 7) | (1 << 6) | (1 << 5); break;
        case 4: regval |= (1 << 7) | (0 << 6) | (0 << 5); break;
        case 5: regval |= (1 << 7) | (0 << 6) | (1 << 5); break;
        case 6: regval |= (1 << 7) | (1 << 6) | (0 << 5); break;
        case 7: regval |= (1 << 7) | (1 << 6) | (1 << 5); break;
    }

    if (drv_lcd_dev.id == 0X5510) dirreg = 0X3600;
    else if (drv_lcd_dev.id == 0X9341 || drv_lcd_dev.id == 0X7789 || drv_lcd_dev.id == 0X7796 || drv_lcd_dev.id == 0X9806) dirreg = 0X36;
    else if (drv_lcd_dev.id == 0X1963) regval = 0;
    else dirreg = 0X36;

    if (drv_lcd_dev.id == 0X9341 || drv_lcd_dev.id == 0X7789 || drv_lcd_dev.id == 0X7796 || drv_lcd_dev.id == 0X9806)
    {
        if (drv_lcd_dev.id == 0X9341)
        {
            if (drv_lcd_dev.dir == 0) regval |= 0X00;
            else regval |= 0X40;
        }
        drv_lcd_wr_regno(dirreg);
        drv_lcd_wr_data(regval);
    }
    else if (regval)
    {
        if (drv_lcd_dev.id == 0X5510) drv_lcd_write_reg(dirreg, regval);
        else
        {
            drv_lcd_wr_regno(dirreg);
            drv_lcd_wr_data(regval);
        }
    }

    if (drv_lcd_dev.id != 0X1963)
    {
        temp = drv_lcd_dev.width;
        drv_lcd_dev.width = drv_lcd_dev.height;
        drv_lcd_dev.height = temp;
    }
}

void drv_lcd_display_dir(uint8_t dir)
{
    drv_lcd_dev.dir = dir;

    if (dir == 0)
    {
        drv_lcd_dev.width = 240;
        drv_lcd_dev.height = 320;

        if (drv_lcd_dev.id == 0X5510)
        {
            drv_lcd_dev.wramcmd = 0X2C00;
            drv_lcd_dev.setxcmd = 0X2A00;
            drv_lcd_dev.setycmd = 0X2B00;
            drv_lcd_dev.width = 480;
            drv_lcd_dev.height = 800;
        }
        else if (drv_lcd_dev.id == 0X1963)
        {
            drv_lcd_dev.wramcmd = 0X2C;
            drv_lcd_dev.setxcmd = 0X2B;
            drv_lcd_dev.setycmd = 0X2A;
            drv_lcd_dev.width = 480;
            drv_lcd_dev.height = 800;
        }
        else
        {
            drv_lcd_dev.wramcmd = 0X2C;
            drv_lcd_dev.setxcmd = 0X2A;
            drv_lcd_dev.setycmd = 0X2B;
        }

        if (drv_lcd_dev.id == 0X5310 || drv_lcd_dev.id == 0x7796)
        {
            drv_lcd_dev.width = 320;
            drv_lcd_dev.height = 480;
        }

        if (drv_lcd_dev.id == 0X9806)
        {
            drv_lcd_dev.width = 480;
            drv_lcd_dev.height = 800;
        }
    }
    else
    {
        drv_lcd_dev.width = 320;
        drv_lcd_dev.height = 240;

        if (drv_lcd_dev.id == 0X5510)
        {
            drv_lcd_dev.wramcmd = 0X2C00;
            drv_lcd_dev.setxcmd = 0X2A00;
            drv_lcd_dev.setycmd = 0X2B00;
            drv_lcd_dev.width = 800;
            drv_lcd_dev.height = 480;
        }
        else if (drv_lcd_dev.id == 0X1963 || drv_lcd_dev.id == 0x9806)
        {
            drv_lcd_dev.wramcmd = 0X2C;
            drv_lcd_dev.setxcmd = 0X2A;
            drv_lcd_dev.setycmd = 0X2B;
            drv_lcd_dev.width = 800;
            drv_lcd_dev.height = 480;
        }
        else
        {
            drv_lcd_dev.wramcmd = 0X2C;
            drv_lcd_dev.setxcmd = 0X2A;
            drv_lcd_dev.setycmd = 0X2B;
        }

        if (drv_lcd_dev.id == 0X5310 || drv_lcd_dev.id == 0x7796)
        {
            drv_lcd_dev.width = 480;
            drv_lcd_dev.height = 320;
        }
    }

    drv_lcd_scan_dir(DRV_LCD_DFT_SCAN_DIR);
}

void drv_lcd_set_window(uint16_t sx, uint16_t sy, uint16_t width, uint16_t height)
{
    uint16_t twidth, theight;
    twidth = sx + width - 1;
    theight = sy + height - 1;

    if (drv_lcd_dev.id == 0X1963 && drv_lcd_dev.dir != 1)
    {
        sx = drv_lcd_dev.width - width - sx;
        height = sy + height - 1;
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd);
        drv_lcd_wr_data(sx >> 8);
        drv_lcd_wr_data(sx & 0XFF);
        drv_lcd_wr_data((sx + width - 1) >> 8);
        drv_lcd_wr_data((sx + width - 1) & 0XFF);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd);
        drv_lcd_wr_data(sy >> 8);
        drv_lcd_wr_data(sy & 0XFF);
        drv_lcd_wr_data(height >> 8);
        drv_lcd_wr_data(height & 0XFF);
    }
    else if (drv_lcd_dev.id == 0X5510)
    {
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd);
        drv_lcd_wr_data(sx >> 8);
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd + 1);
        drv_lcd_wr_data(sx & 0XFF);
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd + 2);
        drv_lcd_wr_data(twidth >> 8);
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd + 3);
        drv_lcd_wr_data(twidth & 0XFF);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd);
        drv_lcd_wr_data(sy >> 8);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd + 1);
        drv_lcd_wr_data(sy & 0XFF);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd + 2);
        drv_lcd_wr_data(theight >> 8);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd + 3);
        drv_lcd_wr_data(theight & 0XFF);
    }
    else
    {
        drv_lcd_wr_regno(drv_lcd_dev.setxcmd);
        drv_lcd_wr_data(sx >> 8);
        drv_lcd_wr_data(sx & 0XFF);
        drv_lcd_wr_data(twidth >> 8);
        drv_lcd_wr_data(twidth & 0XFF);
        drv_lcd_wr_regno(drv_lcd_dev.setycmd);
        drv_lcd_wr_data(sy >> 8);
        drv_lcd_wr_data(sy & 0XFF);
        drv_lcd_wr_data(theight >> 8);
        drv_lcd_wr_data(theight & 0XFF);
    }
}

static void drv_lcd_ex_st7789_reginit(void)
{
    drv_lcd_wr_regno(0x11);
    bsp_delay_ms(120);

    drv_lcd_wr_regno(0x36);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x3A);
    drv_lcd_wr_data(0X05);

    drv_lcd_wr_regno(0xB2);
    drv_lcd_wr_data(0x0C);
    drv_lcd_wr_data(0x0C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x33);
    drv_lcd_wr_data(0x33);

    drv_lcd_wr_regno(0xB7);
    drv_lcd_wr_data(0x35);

    drv_lcd_wr_regno(0xBB);
    drv_lcd_wr_data(0x32);

    drv_lcd_wr_regno(0xC0);
    drv_lcd_wr_data(0x0C);

    drv_lcd_wr_regno(0xC2);
    drv_lcd_wr_data(0x01);

    drv_lcd_wr_regno(0xC3);
    drv_lcd_wr_data(0x10);

    drv_lcd_wr_regno(0xC4);
    drv_lcd_wr_data(0x20);

    drv_lcd_wr_regno(0xC6);
    drv_lcd_wr_data(0x0f);

    drv_lcd_wr_regno(0xD0);
    drv_lcd_wr_data(0xA4);
    drv_lcd_wr_data(0xA1);

    drv_lcd_wr_regno(0xE0);
    drv_lcd_wr_data(0xd0);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x07);
    drv_lcd_wr_data(0x0a);
    drv_lcd_wr_data(0x28);
    drv_lcd_wr_data(0x32);
    drv_lcd_wr_data(0X44);
    drv_lcd_wr_data(0x42);
    drv_lcd_wr_data(0x06);
    drv_lcd_wr_data(0x0e);
    drv_lcd_wr_data(0x12);
    drv_lcd_wr_data(0x14);
    drv_lcd_wr_data(0x17);

    drv_lcd_wr_regno(0XE1);
    drv_lcd_wr_data(0xd0);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x07);
    drv_lcd_wr_data(0x0a);
    drv_lcd_wr_data(0x28);
    drv_lcd_wr_data(0x31);
    drv_lcd_wr_data(0x54);
    drv_lcd_wr_data(0x47);
    drv_lcd_wr_data(0x0e);
    drv_lcd_wr_data(0x1c);
    drv_lcd_wr_data(0x17);
    drv_lcd_wr_data(0x1b);
    drv_lcd_wr_data(0x1e);

    drv_lcd_wr_regno(0x2A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xef);

    drv_lcd_wr_regno(0x2B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x3f);

    drv_lcd_wr_regno(0x29);
}

static void drv_lcd_ex_ili9341_reginit(void)
{
    drv_lcd_wr_regno(0xCF);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC1);
    drv_lcd_wr_data(0X30);
    drv_lcd_wr_regno(0xED);
    drv_lcd_wr_data(0x64);
    drv_lcd_wr_data(0x03);
    drv_lcd_wr_data(0X12);
    drv_lcd_wr_data(0X81);
    drv_lcd_wr_regno(0xE8);
    drv_lcd_wr_data(0x85);
    drv_lcd_wr_data(0x10);
    drv_lcd_wr_data(0x7A);
    drv_lcd_wr_regno(0xCB);
    drv_lcd_wr_data(0x39);
    drv_lcd_wr_data(0x2C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x34);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_regno(0xF7);
    drv_lcd_wr_data(0x20);
    drv_lcd_wr_regno(0xEA);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_regno(0xC0);
    drv_lcd_wr_data(0x1B);
    drv_lcd_wr_regno(0xC1);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_regno(0xC5);
    drv_lcd_wr_data(0x30);
    drv_lcd_wr_data(0x30);
    drv_lcd_wr_regno(0xC7);
    drv_lcd_wr_data(0XB7);
    drv_lcd_wr_regno(0x36);
    drv_lcd_wr_data(0x48);
    drv_lcd_wr_regno(0x3A);
    drv_lcd_wr_data(0x55);
    drv_lcd_wr_regno(0xB1);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x1A);
    drv_lcd_wr_regno(0xB6);
    drv_lcd_wr_data(0x0A);
    drv_lcd_wr_data(0xA2);
    drv_lcd_wr_regno(0xF2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_regno(0x26);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_regno(0xE0);
    drv_lcd_wr_data(0x0F);
    drv_lcd_wr_data(0x2A);
    drv_lcd_wr_data(0x28);
    drv_lcd_wr_data(0x08);
    drv_lcd_wr_data(0x0E);
    drv_lcd_wr_data(0x08);
    drv_lcd_wr_data(0x54);
    drv_lcd_wr_data(0XA9);
    drv_lcd_wr_data(0x43);
    drv_lcd_wr_data(0x0A);
    drv_lcd_wr_data(0x0F);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_regno(0XE1);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x15);
    drv_lcd_wr_data(0x17);
    drv_lcd_wr_data(0x07);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x06);
    drv_lcd_wr_data(0x2B);
    drv_lcd_wr_data(0x56);
    drv_lcd_wr_data(0x3C);
    drv_lcd_wr_data(0x05);
    drv_lcd_wr_data(0x10);
    drv_lcd_wr_data(0x0F);
    drv_lcd_wr_data(0x3F);
    drv_lcd_wr_data(0x3F);
    drv_lcd_wr_data(0x0F);
    drv_lcd_wr_regno(0x2B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x3f);
    drv_lcd_wr_regno(0x2A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xef);
    drv_lcd_wr_regno(0x11);
    bsp_delay_ms(120);
    drv_lcd_wr_regno(0x29);
}

static void drv_lcd_ex_nt35310_reginit(void)
{
    drv_lcd_wr_regno(0xED);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0xFE);

    drv_lcd_wr_regno(0xEE);
    drv_lcd_wr_data(0xDE);
    drv_lcd_wr_data(0x21);

    drv_lcd_wr_regno(0xF1);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_regno(0xDF);
    drv_lcd_wr_data(0x10);

    drv_lcd_wr_regno(0xC4);
    drv_lcd_wr_data(0x8F);

    drv_lcd_wr_regno(0xC6);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xE2);
    drv_lcd_wr_data(0xE2);
    drv_lcd_wr_data(0xE2);
    drv_lcd_wr_regno(0xBF);
    drv_lcd_wr_data(0xAA);

    drv_lcd_wr_regno(0xB0);
    drv_lcd_wr_data(0x0D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x0D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x19);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x21);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x2D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x3D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x5D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x5D);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB1);
    drv_lcd_wr_data(0x80);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x8B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x96);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x03);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB3);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB4);
    drv_lcd_wr_data(0x8B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x96);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA1);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB5);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x03);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x04);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB6);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB7);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x3F);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x5E);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x64);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x8C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xAC);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xDC);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x70);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x90);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xEB);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xDC);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xB8);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xBA);
    drv_lcd_wr_data(0x24);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC1);
    drv_lcd_wr_data(0x20);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x54);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xFF);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC2);
    drv_lcd_wr_data(0x0A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x04);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC3);
    drv_lcd_wr_data(0x3C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x3A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x39);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x37);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x3C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x36);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x32);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x2F);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x2C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x29);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x26);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x24);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x24);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x23);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x3C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x36);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x32);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x2F);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x2C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x29);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x26);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x24);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x24);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x23);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC4);
    drv_lcd_wr_data(0x62);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x05);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x84);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF0);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x18);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA4);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x18);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x50);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x0C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x17);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x95);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF3);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xE6);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC5);
    drv_lcd_wr_data(0x32);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x44);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x65);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x76);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x88);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC6);
    drv_lcd_wr_data(0x20);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x17);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC7);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC8);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC9);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE0);
    drv_lcd_wr_data(0x16);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x1C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x21);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x36);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x46);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x52);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x64);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x7A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x8B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA8);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xB9);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC4);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xCA);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD9);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xE0);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF3);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE1);
    drv_lcd_wr_data(0x16);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x1C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x22);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x36);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x45);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x52);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x64);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x7A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x8B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA8);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xB9);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC4);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xCA);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD8);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xE0);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF3);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE2);
    drv_lcd_wr_data(0x05);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x0B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x1B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x34);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x44);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x4F);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x61);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x79);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x88);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x97);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA6);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xB7);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC7);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD1);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD6);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xDD);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF3);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE3);
    drv_lcd_wr_data(0x05);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x1C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x33);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x44);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x50);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x62);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x78);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x88);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x97);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA6);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xB7);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC7);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD1);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD5);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xDD);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF3);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE4);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x2A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x3C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x4B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x5D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x74);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x84);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x93);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xB3);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xBE);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC4);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xCD);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD3);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xDD);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF3);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE5);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x29);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x3C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x4B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x5D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x74);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x84);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x93);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xA2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xB3);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xBE);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xC4);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xCD);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xD3);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xDC);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xF3);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE6);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x34);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x56);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x76);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x77);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x66);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x88);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xBB);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x66);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x55);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x55);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x45);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x43);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x44);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE7);
    drv_lcd_wr_data(0x32);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x55);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x76);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x66);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x67);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x67);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x87);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xBB);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x77);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x44);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x56);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x23);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x33);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x45);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE8);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x87);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x88);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x77);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x66);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x88);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xAA);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0xBB);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x99);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x66);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x55);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x55);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x44);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x44);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x55);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE9);
    drv_lcd_wr_data(0xAA);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x00);
    drv_lcd_wr_data(0xAA);

    drv_lcd_wr_regno(0xCF);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xF0);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x50);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xF3);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xF9);
    drv_lcd_wr_data(0x06);
    drv_lcd_wr_data(0x10);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x3A);
    drv_lcd_wr_data(0x55);

    drv_lcd_wr_regno(0x11);
    bsp_delay_ms(120);
    drv_lcd_wr_regno(0x29);
}

static void drv_lcd_ex_st7796_reginit(void)
{
    drv_lcd_wr_regno(0x11);
    bsp_delay_ms(120);

    drv_lcd_wr_regno(0x36);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x3A);
    drv_lcd_wr_data(0x55);

    drv_lcd_wr_regno(0xC0);
    drv_lcd_wr_data(0x0D);
    drv_lcd_wr_data(0x0D);

    drv_lcd_wr_regno(0xC1);
    drv_lcd_wr_data(0x43);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC2);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC5);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x2D);

    drv_lcd_wr_regno(0xB1);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x13);

    drv_lcd_wr_regno(0xB6);
    drv_lcd_wr_data(0x03);

    drv_lcd_wr_regno(0x29);
}

static void drv_lcd_ex_nt35510_reginit(void)
{
    drv_lcd_write_reg(0xF000, 0x0055);
    drv_lcd_write_reg(0xF001, 0x00AA);
    drv_lcd_write_reg(0xF002, 0x0052);
    drv_lcd_write_reg(0xF003, 0x0008);
    drv_lcd_write_reg(0xF004, 0x0001);

    drv_lcd_wr_regno(0xB000);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB001);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB002);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB100);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB101);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB102);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB200);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB201);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB202);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB300);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB301);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB302);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB400);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB401);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB402);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB500);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB501);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB502);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB600);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB601);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB602);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB700);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB701);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB702);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB800);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB801);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB802);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xB900);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB901);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xB902);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xBA00);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBA01);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBA02);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xBB00);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBB01);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBB02);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xBC00);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBC01);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBC02);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xBD00);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBD01);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBD02);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xBE00);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBE01);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBE02);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xBF00);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBF01);
    drv_lcd_wr_data(0x000C);
    drv_lcd_wr_regno(0xBF02);
    drv_lcd_wr_data(0x000C);

    drv_lcd_wr_regno(0xC000);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC001);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC002);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC100);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC101);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC102);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC200);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC201);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC202);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC300);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC301);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC302);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC400);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC401);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC402);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC500);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC501);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC502);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC600);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC601);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC602);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC700);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC701);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC702);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC800);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC801);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC802);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xC900);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xC901);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xC902);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xCA00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xCA01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xCA02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xCB00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xCB01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xCB02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xCC00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xCC01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xCC02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xCD00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xCD01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xCD02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xCE00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xCE01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xCE02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xCF00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xCF01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xCF02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD000);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD001);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD002);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD100);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD101);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD102);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD200);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD201);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD202);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD300);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD301);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD302);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD400);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD401);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD402);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD500);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD501);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD502);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD600);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD601);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD602);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD700);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD701);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD702);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD800);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD801);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD802);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xD900);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xD901);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xD902);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xDA00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xDA01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xDA02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xDB00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xDB01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xDB02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xDC00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xDC01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xDC02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xDD00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xDD01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xDD02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xDE00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xDE01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xDE02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xDF00);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xDF01);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xDF02);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xE000);
    drv_lcd_wr_data(0x3002);
    drv_lcd_wr_regno(0xE001);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xE002);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xE100);
    drv_lcd_wr_data(0x3002);
    drv_lcd_wr_regno(0xE101);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xE102);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xE200);
    drv_lcd_wr_data(0x3002);
    drv_lcd_wr_regno(0xE201);
    drv_lcd_wr_data(0x0010);
    drv_lcd_wr_regno(0xE202);
    drv_lcd_wr_data(0x0010);

    drv_lcd_wr_regno(0xF000);
    drv_lcd_wr_data(0x0055);
    drv_lcd_wr_regno(0xF001);
    drv_lcd_wr_data(0x00AA);
    drv_lcd_wr_regno(0xF002);
    drv_lcd_wr_data(0x0052);
    drv_lcd_wr_regno(0xF003);
    drv_lcd_wr_data(0x0008);
    drv_lcd_wr_regno(0xF004);
    drv_lcd_wr_data(0x0000);

    drv_lcd_wr_regno(0x1100);
    bsp_delay_ms(120);
    drv_lcd_wr_regno(0x2900);
}

static void drv_lcd_ex_ili9806_reginit(void)
{
    drv_lcd_wr_regno(0xFF);
    drv_lcd_wr_data(0x77);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x13);

    drv_lcd_wr_regno(0xEF);
    drv_lcd_wr_data(0x08);

    drv_lcd_wr_regno(0xFF);
    drv_lcd_wr_data(0x77);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x10);

    drv_lcd_wr_regno(0xC0);
    drv_lcd_wr_data(0x63);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xC1);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x09);

    drv_lcd_wr_regno(0xC2);
    drv_lcd_wr_data(0x07);
    drv_lcd_wr_data(0x07);

    drv_lcd_wr_regno(0xC3);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x02);

    drv_lcd_wr_regno(0xCC);
    drv_lcd_wr_data(0x10);

    drv_lcd_wr_regno(0xCD);
    drv_lcd_wr_data(0x08);

    drv_lcd_wr_regno(0xB0);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x02);

    drv_lcd_wr_regno(0xB1);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x22);

    drv_lcd_wr_regno(0xB2);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x02);

    drv_lcd_wr_regno(0xB3);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x22);

    drv_lcd_wr_regno(0xB4);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x02);

    drv_lcd_wr_regno(0xB5);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x22);

    drv_lcd_wr_regno(0xB6);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x02);

    drv_lcd_wr_regno(0xB7);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x11);
    drv_lcd_wr_data(0x22);

    drv_lcd_wr_regno(0xFF);
    drv_lcd_wr_data(0x77);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x3A);
    drv_lcd_wr_data(0x55);

    drv_lcd_wr_regno(0x36);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x11);
    bsp_delay_ms(120);
    drv_lcd_wr_regno(0x29);
}

static void drv_lcd_ex_ssd1963_reginit(void)
{
    drv_lcd_wr_regno(0xE2);
    drv_lcd_wr_data(0x1D);
    drv_lcd_wr_data(0x02);
    drv_lcd_wr_data(0x04);

    drv_lcd_wr_regno(0xE3);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0xFF);
    drv_lcd_wr_data(0xFF);

    drv_lcd_wr_regno(0xE0);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0xE1);
    drv_lcd_wr_data(0x06);

    drv_lcd_wr_regno(0x01);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data((SSD_HT - 1) >> 8);
    drv_lcd_wr_data(SSD_HT - 1);
    drv_lcd_wr_data((SSD_HPS >> 8) & 0XFF);
    drv_lcd_wr_data(SSD_HPS & 0XFF);
    drv_lcd_wr_data(SSD_HOR_PULSE_WIDTH);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x02);
    drv_lcd_wr_data((SSD_VER_PULSE_WIDTH - 1) & 0XFF);
    drv_lcd_wr_data((SSD_VER_BACK_PORCH - 1) & 0XFF);
    drv_lcd_wr_data(0x0F);

    drv_lcd_wr_regno(0x03);
    drv_lcd_wr_data((SSD_VT - 1) >> 8);
    drv_lcd_wr_data(SSD_VT - 1);
    drv_lcd_wr_data((SSD_VPS >> 8) & 0XFF);
    drv_lcd_wr_data(SSD_VPS & 0XFF);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x04);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x08);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x09);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x0A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x0B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(SSD_VER_RESOLUTION - 1);

    drv_lcd_wr_regno(0x0C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(SSD_HOR_RESOLUTION - 1);

    drv_lcd_wr_regno(0x0D);
    drv_lcd_wr_data((0x00));
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x0E);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x0F);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x10);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x11);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x12);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x13);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x14);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x15);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x16);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x17);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x18);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x19);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x1A);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x1B);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x1C);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x1D);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x1E);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x1F);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    drv_lcd_wr_regno(0x20);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);

    bsp_delay_ms(1);

    drv_lcd_wr_regno(0xE0);
    drv_lcd_wr_data(0x00);
    bsp_delay_ms(5);

    drv_lcd_wr_regno(0xE0);
    drv_lcd_wr_data(0x01);
    bsp_delay_ms(5);

    drv_lcd_wr_regno(0x01);
    bsp_delay_ms(5);
}

void drv_lcd_ssd_backlight_set(uint8_t pwm)
{
    drv_lcd_wr_regno(0xBE);
    drv_lcd_wr_data(0x05);
    drv_lcd_wr_data(pwm * 2.55);
    drv_lcd_wr_data(0x01);
    drv_lcd_wr_data(0xFF);
    drv_lcd_wr_data(0x00);
    drv_lcd_wr_data(0x00);
}

void drv_lcd_init(void)
{
    printf("[lcd] step1: gpio init\r\n");
    RCC->APB2ENR |= 1 << 3;

    bsp_gpio_init(DRV_LCD_BL_PORT, DRV_LCD_BL_PIN,
                  BSP_GPIO_MODE_OUT, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);

    printf("[lcd] step2: fsmc init\r\n");
    bsp_fsmc_lcd_init();

    printf("[lcd] step3: delay\r\n");
    drv_lcd_opt_delay(0X1FFFF);

    printf("[lcd] step4: read id\r\n");

    drv_lcd_wr_regno(0XD3);
    drv_lcd_dev.id = drv_lcd_rd_data();
    drv_lcd_dev.id = drv_lcd_rd_data();
    drv_lcd_dev.id = drv_lcd_rd_data();
    drv_lcd_dev.id <<= 8;
    drv_lcd_dev.id |= drv_lcd_rd_data();

    if (drv_lcd_dev.id != 0X9341)
    {
        drv_lcd_wr_regno(0X04);
        drv_lcd_dev.id = drv_lcd_rd_data();
        drv_lcd_dev.id = drv_lcd_rd_data();
        drv_lcd_dev.id = drv_lcd_rd_data();
        drv_lcd_dev.id <<= 8;
        drv_lcd_dev.id |= drv_lcd_rd_data();

        if (drv_lcd_dev.id == 0X8552) drv_lcd_dev.id = 0x7789;

        if (drv_lcd_dev.id != 0x7789)
        {
            drv_lcd_wr_regno(0xD4);
            drv_lcd_dev.id = drv_lcd_rd_data();
            drv_lcd_dev.id = drv_lcd_rd_data();
            drv_lcd_dev.id = drv_lcd_rd_data();
            drv_lcd_dev.id <<= 8;
            drv_lcd_dev.id |= drv_lcd_rd_data();

            if (drv_lcd_dev.id != 0x5310)
            {
                drv_lcd_wr_regno(0XD3);
                drv_lcd_dev.id = drv_lcd_rd_data();
                drv_lcd_dev.id = drv_lcd_rd_data();
                drv_lcd_dev.id = drv_lcd_rd_data();
                drv_lcd_dev.id <<= 8;
                drv_lcd_dev.id |= drv_lcd_rd_data();

                if (drv_lcd_dev.id != 0x7796)
                {
                    drv_lcd_write_reg(0xF000, 0x0055);
                    drv_lcd_write_reg(0xF001, 0x00AA);
                    drv_lcd_write_reg(0xF002, 0x0052);
                    drv_lcd_write_reg(0xF003, 0x0008);
                    drv_lcd_write_reg(0xF004, 0x0001);

                    drv_lcd_wr_regno(0xC500);
                    drv_lcd_dev.id = drv_lcd_rd_data();
                    drv_lcd_dev.id <<= 8;

                    drv_lcd_wr_regno(0xC501);
                    drv_lcd_dev.id |= drv_lcd_rd_data();

                    bsp_delay_ms(5);

                    if (drv_lcd_dev.id != 0x5510)
                    {
                        drv_lcd_wr_regno(0XD3);
                        drv_lcd_dev.id = drv_lcd_rd_data();
                        drv_lcd_dev.id = drv_lcd_rd_data();
                        drv_lcd_dev.id = drv_lcd_rd_data();
                        drv_lcd_dev.id <<= 8;
                        drv_lcd_dev.id |= drv_lcd_rd_data();

                        if (drv_lcd_dev.id != 0x9806)
                        {
                            drv_lcd_wr_regno(0xA1);
                            drv_lcd_dev.id = drv_lcd_rd_data();
                            drv_lcd_dev.id = drv_lcd_rd_data();
                            drv_lcd_dev.id <<= 8;
                            drv_lcd_dev.id |= drv_lcd_rd_data();

                            if (drv_lcd_dev.id == 0x5761) drv_lcd_dev.id = 0x1963;
                        }
                    }
                }
            }
        }
    }

    printf("[lcd] step5: LCD ID:%x\r\n", drv_lcd_dev.id);

    if (drv_lcd_dev.id == 0X7789)
        drv_lcd_ex_st7789_reginit();
    else if (drv_lcd_dev.id == 0X9341)
        drv_lcd_ex_ili9341_reginit();
    else if (drv_lcd_dev.id == 0x5310)
        drv_lcd_ex_nt35310_reginit();
    else if (drv_lcd_dev.id == 0x7796)
        drv_lcd_ex_st7796_reginit();
    else if (drv_lcd_dev.id == 0x5510)
        drv_lcd_ex_nt35510_reginit();
    else if (drv_lcd_dev.id == 0x9806)
        drv_lcd_ex_ili9806_reginit();
    else if (drv_lcd_dev.id == 0x1963)
    {
        drv_lcd_ex_ssd1963_reginit();
        drv_lcd_ssd_backlight_set(100);
    }

    printf("[lcd] step6: display dir\r\n");
    drv_lcd_display_dir(0);
    printf("[lcd] step7: backlight on\r\n");
    DRV_LCD_BL(1);
    printf("[lcd] step8: clear screen\r\n");
    drv_lcd_clear(DRV_LCD_WHITE);
    printf("[lcd] init done!\r\n");
}

void drv_lcd_clear(uint16_t color)
{
    uint32_t i;
    uint32_t total = (uint32_t)drv_lcd_dev.width * drv_lcd_dev.height;

    drv_lcd_set_cursor(0x00, 0x0000);
    drv_lcd_write_ram_prepare();

    for (i = 0; i < total; i++)
        DRV_LCD->RAM = color;
}

void drv_lcd_fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint32_t color)
{
    uint16_t i, j;
    uint16_t xlen = ex - sx + 1;
    uint16_t height = ey - sy + 1;

    for (i = 0; i < height; i++)
    {
        drv_lcd_set_cursor(sx, sy + i);
        drv_lcd_write_ram_prepare();
        for (j = 0; j < xlen; j++)
            DRV_LCD->RAM = color;
    }
}

void drv_lcd_color_fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t *color)
{
    uint16_t height, width;
    uint16_t i, j;
    width = ex - sx + 1;
    height = ey - sy + 1;

    for (i = 0; i < height; i++)
    {
        drv_lcd_set_cursor(sx, sy + i);
        drv_lcd_write_ram_prepare();
        for (j = 0; j < width; j++)
            DRV_LCD->RAM = color[i * width + j];
    }
}

void drv_lcd_draw_line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    uint16_t t;
    int xerr = 0, yerr = 0, delta_x, delta_y, distance;
    int incx, incy, row, col;
    delta_x = x2 - x1;
    delta_y = y2 - y1;
    row = x1;
    col = y1;

    if (delta_x > 0)incx = 1;
    else if (delta_x == 0)incx = 0;
    else { incx = -1; delta_x = -delta_x; }

    if (delta_y > 0)incy = 1;
    else if (delta_y == 0)incy = 0;
    else { incy = -1; delta_y = -delta_y; }

    if (delta_x > delta_y)distance = delta_x;
    else distance = delta_y;

    for (t = 0; t <= distance + 1; t++)
    {
        drv_lcd_draw_point(row, col, color);
        xerr += delta_x;
        yerr += delta_y;

        if (xerr > distance) { xerr -= distance; row += incx; }
        if (yerr > distance) { yerr -= distance; col += incy; }
    }
}

void drv_lcd_draw_hline(uint16_t x, uint16_t y, uint16_t len, uint16_t color)
{
    if ((len == 0) || (x > drv_lcd_dev.width) || (y > drv_lcd_dev.height))return;
    drv_lcd_fill(x, y, x + len - 1, y, color);
}

void drv_lcd_draw_rectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    drv_lcd_draw_line(x1, y1, x2, y1, color);
    drv_lcd_draw_line(x1, y1, x1, y2, color);
    drv_lcd_draw_line(x1, y2, x2, y2, color);
    drv_lcd_draw_line(x2, y1, x2, y2, color);
}

void drv_lcd_draw_circle(uint16_t x0, uint16_t y0, uint8_t r, uint16_t color)
{
    int a, b;
    int di;
    a = 0;
    b = r;
    di = 3 - (r << 1);

    while (a <= b)
    {
        drv_lcd_draw_point(x0 + a, y0 - b, color);
        drv_lcd_draw_point(x0 + b, y0 - a, color);
        drv_lcd_draw_point(x0 + b, y0 + a, color);
        drv_lcd_draw_point(x0 + a, y0 + b, color);
        drv_lcd_draw_point(x0 - a, y0 + b, color);
        drv_lcd_draw_point(x0 - b, y0 + a, color);
        drv_lcd_draw_point(x0 - a, y0 - b, color);
        drv_lcd_draw_point(x0 - b, y0 - a, color);
        a++;

        if (di < 0) { di += 4 * a + 6; }
        else { di += 10 + 4 * (a - b); b--; }
    }
}

void drv_drv_lcd_fill_circle(uint16_t x, uint16_t y, uint16_t r, uint16_t color)
{
    uint32_t i;
    uint32_t imax = ((uint32_t)r * 707) / 1000 + 1;
    uint32_t sqmax = (uint32_t)r * (uint32_t)r + (uint32_t)r / 2;
    uint32_t xr = r;

    drv_lcd_draw_hline(x - r, y, 2 * r, color);

    for (i = 1; i <= imax; i++)
    {
        if ((i * i + xr * xr) > sqmax)
        {
            if (xr > imax)
            {
                drv_lcd_draw_hline(x - i + 1, y + xr, 2 * (i - 1), color);
                drv_lcd_draw_hline(x - i + 1, y - xr, 2 * (i - 1), color);
            }
            xr--;
        }
        drv_lcd_draw_hline(x - xr, y + i, 2 * xr, color);
        drv_lcd_draw_hline(x - xr, y - i, 2 * xr, color);
    }
}

void drv_lcd_show_char(uint16_t x, uint16_t y, char chr, uint8_t size, uint8_t mode, uint16_t color)
{
    uint8_t temp, t1, t;
    uint16_t y0 = y;
    uint8_t csize = 0;
    uint8_t *pfont = 0;

    csize = (size / 8 + ((size % 8) ? 1 : 0)) * (size / 2);
    chr = chr - ' ';

    switch (size)
    {
        case 12: pfont = (uint8_t *)asc2_1206[chr]; break;
        case 16: pfont = (uint8_t *)asc2_1608[chr]; break;
        case 24: pfont = (uint8_t *)asc2_2412[chr]; break;
        case 32: pfont = (uint8_t *)asc2_3216[chr]; break;
        default: return;
    }

    for (t = 0; t < csize; t++)
    {
        temp = pfont[t];

        for (t1 = 0; t1 < 8; t1++)
        {
            if (temp & 0x80)
                drv_lcd_draw_point(x, y, color);
            else if (mode == 0)
                drv_lcd_draw_point(x, y, drv_lcd_back_color);

            temp <<= 1;
            y++;

            if (y >= drv_lcd_dev.height)return;

            if ((y - y0) == size)
            {
                y = y0;
                x++;
                if (x >= drv_lcd_dev.width)return;
                break;
            }
        }
    }
}

static uint32_t drv_lcd_pow(uint8_t m, uint8_t n)
{
    uint32_t result = 1;
    while (n--)result *= m;
    return result;
}

void drv_lcd_show_num(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint16_t color)
{
    uint8_t t, temp;
    uint8_t enshow = 0;

    for (t = 0; t < len; t++)
    {
        temp = (num / drv_lcd_pow(10, len - t - 1)) % 10;

        if (enshow == 0 && t < (len - 1))
        {
            if (temp == 0)
            {
                drv_lcd_show_char(x + (size / 2)*t, y, ' ', size, 0, color);
                continue;
            }
            else { enshow = 1; }
        }

        drv_lcd_show_char(x + (size / 2)*t, y, temp + '0', size, 0, color);
    }
}

void drv_lcd_show_xnum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color)
{
    uint8_t t, temp;
    uint8_t enshow = 0;

    for (t = 0; t < len; t++)
    {
        temp = (num / drv_lcd_pow(10, len - t - 1)) % 10;

        if (enshow == 0 && t < (len - 1))
        {
            if (temp == 0)
            {
                if (mode & 0X80)
                    drv_lcd_show_char(x + (size / 2)*t, y, '0', size, mode & 0X01, color);
                else
                    drv_lcd_show_char(x + (size / 2)*t, y, ' ', size, mode & 0X01, color);
                continue;
            }
            else { enshow = 1; }
        }

        drv_lcd_show_char(x + (size / 2)*t, y, temp + '0', size, mode & 0X01, color);
    }
}

void drv_lcd_show_string(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t size, char *p, uint16_t color)
{
    uint8_t x0 = x;
    width += x;
    height += y;

    while ((*p <= '~') && (*p >= ' '))
    {
        if (x >= width) { x = x0; y += size; }
        if (y >= height)break;

        drv_lcd_show_char(x, y, *p, size, 0, color);
        x += size / 2;
        p++;
    }
}