#ifndef __DRV_W25Q32_H
#define __DRV_W25Q32_H

#include <stdint.h>

#define W25Q32_PAGE_SIZE         256
#define W25Q32_SECTOR_SIZE       4096
#define W25Q32_BLOCK_SIZE        65536
#define W25Q32_TOTAL_BYTES       (4 * 1024 * 1024)

#define W25Q32_MFR_ID           0xEF
#define W25Q32_DEV_ID           0x4015

#define W25Q32_CMD_WRITE_ENABLE      0x06
#define W25Q32_CMD_WRITE_DISABLE     0x04
#define W25Q32_CMD_READ_STATUS1      0x05
#define W25Q32_CMD_READ_STATUS2      0x35
#define W25Q32_CMD_WRITE_STATUS      0x01
#define W25Q32_CMD_PAGE_PROGRAM      0x02
#define W25Q32_CMD_READ_DATA         0x03
#define W25Q32_CMD_FAST_READ         0x0B
#define W25Q32_CMD_SECTOR_ERASE      0x20
#define W25Q32_CMD_BLOCK_ERASE_32K   0x52
#define W25Q32_CMD_BLOCK_ERASE_64K   0xD8
#define W25Q32_CMD_CHIP_ERASE        0xC7
#define W25Q32_CMD_POWER_DOWN        0xB9
#define W25Q32_CMD_RELEASE_POWERDOWN 0xAB
#define W25Q32_CMD_MFR_DEV_ID        0x90
#define W25Q32_CMD_JEDEC_ID          0x9F

void drv_w25q32_init(void);
uint16_t drv_w25q32_read_id(void);
void drv_w25q32_read(uint32_t addr, uint8_t *buf, uint16_t len);
void drv_w25q32_write(uint32_t addr, const uint8_t *buf, uint16_t len);
void drv_w25q32_erase_sector(uint32_t addr);
uint8_t drv_w25q32_is_busy(void);

#endif