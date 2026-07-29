#include "hal_w25q32.h"
#include "drv_w25q32.h"
#include "Debug.h"

#define W25Q32_EXPECTED_ID    0xEF16

static uint8_t s_connected = 0;

void hal_w25q32_init(void)
{
    drv_w25q32_init();

    hal_w25q32_info_t info = hal_w25q32_get_info();

    if (info.connected)
    {
        debug_println("[W25Q32] detected, JEDEC ID=0x%04X", info.jedec_id);
    }
    else
    {
        debug_println("[W25Q32] not detected! ID=0x%04X", info.jedec_id);
    }
}

hal_w25q32_info_t hal_w25q32_get_info(void)
{
    hal_w25q32_info_t info;

    info.jedec_id = drv_w25q32_read_id();
    info.connected = (info.jedec_id == W25Q32_EXPECTED_ID) ? 1 : 0;
    s_connected = info.connected;

    return info;
}

void hal_w25q32_read(uint32_t addr, void *buf, uint16_t len)
{
    if (!s_connected)
        return;

    if (addr + len > W25Q32_TOTAL_BYTES)
        return;

    drv_w25q32_read(addr, (uint8_t *)buf, len);

    debug_println("[W25Q32] read addr=0x%06lX len=%u", addr, len);
}

void hal_w25q32_write(uint32_t addr, const void *buf, uint16_t len)
{
    if (!s_connected)
        return;

    if (addr + len > W25Q32_TOTAL_BYTES)
        return;

    drv_w25q32_write(addr, (const uint8_t *)buf, len);

    debug_println("[W25Q32] write addr=0x%06lX len=%u", addr, len);
}

void hal_w25q32_erase_sector(uint32_t addr)
{
    if (!s_connected)
        return;

    drv_w25q32_erase_sector(addr);

    debug_println("[W25Q32] erase sector addr=0x%06lX", addr);
}