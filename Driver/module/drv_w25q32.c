#include "drv_w25q32.h"
#include "bsp_spi.h"
#include "bsp_delay.h"

static void w25q32_write_enable(void)
{
    bsp_spi1_cs_low();
    bsp_spi1_read_write(W25Q32_CMD_WRITE_ENABLE);
    bsp_spi1_cs_high();
}

static uint8_t w25q32_read_status_reg1(void)
{
    uint8_t status;

    bsp_spi1_cs_low();
    bsp_spi1_read_write(W25Q32_CMD_READ_STATUS1);
    status = bsp_spi1_read_write(0xFF);
    bsp_spi1_cs_high();

    return status;
}

void drv_w25q32_init(void)
{
    bsp_spi1_init();
    bsp_delay_ms(10);
}

uint16_t drv_w25q32_read_id(void)
{
    uint16_t id = 0;
    uint8_t mfr, cap;

    bsp_spi1_cs_low();
    bsp_spi1_read_write(W25Q32_CMD_JEDEC_ID);
    mfr = bsp_spi1_read_write(0xFF);
    (void)bsp_spi1_read_write(0xFF);
    cap = bsp_spi1_read_write(0xFF);
    bsp_spi1_cs_high();

    id = ((uint16_t)mfr << 8) | cap;

    return id;
}

uint8_t drv_w25q32_is_busy(void)
{
    return (w25q32_read_status_reg1() & 0x01) ? 1 : 0;
}

void drv_w25q32_read(uint32_t addr, uint8_t *buf, uint16_t len)
{
    while (drv_w25q32_is_busy())
        ;

    bsp_spi1_cs_low();

    bsp_spi1_read_write(W25Q32_CMD_READ_DATA);

    bsp_spi1_read_write((addr >> 16) & 0xFF);
    bsp_spi1_read_write((addr >> 8) & 0xFF);
    bsp_spi1_read_write(addr & 0xFF);

    for (uint16_t i = 0; i < len; i++)
    {
        buf[i] = bsp_spi1_read_write(0xFF);
    }

    bsp_spi1_cs_high();
}

void drv_w25q32_write(uint32_t addr, const uint8_t *buf, uint16_t len)
{
    uint16_t offset = addr % W25Q32_PAGE_SIZE;
    uint16_t space = W25Q32_PAGE_SIZE - offset;

    if (len <= space)
    {
        space = len;
    }

    while (drv_w25q32_is_busy())
        ;

    w25q32_write_enable();

    bsp_spi1_cs_low();
    bsp_spi1_read_write(W25Q32_CMD_PAGE_PROGRAM);
    bsp_spi1_read_write((addr >> 16) & 0xFF);
    bsp_spi1_read_write((addr >> 8) & 0xFF);
    bsp_spi1_read_write(addr & 0xFF);

    for (uint16_t i = 0; i < space; i++)
    {
        bsp_spi1_read_write(buf[i]);
    }
    bsp_spi1_cs_high();

    if (space < len)
    {
        drv_w25q32_write(addr + space, buf + space, len - space);
    }
}

void drv_w25q32_erase_sector(uint32_t addr)
{
    while (drv_w25q32_is_busy())
        ;

    w25q32_write_enable();

    bsp_spi1_cs_low();
    bsp_spi1_read_write(W25Q32_CMD_SECTOR_ERASE);
    bsp_spi1_read_write((addr >> 16) & 0xFF);
    bsp_spi1_read_write((addr >> 8) & 0xFF);
    bsp_spi1_read_write(addr & 0xFF);
    bsp_spi1_cs_high();
}