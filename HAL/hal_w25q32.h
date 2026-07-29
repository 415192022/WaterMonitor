#ifndef __HAL_W25Q32_H
#define __HAL_W25Q32_H

#include <stdint.h>

typedef struct {
    uint16_t jedec_id;
    uint8_t connected;
} hal_w25q32_info_t;

void hal_w25q32_init(void);
hal_w25q32_info_t hal_w25q32_get_info(void);
void hal_w25q32_read(uint32_t addr, void *buf, uint16_t len);
void hal_w25q32_write(uint32_t addr, const void *buf, uint16_t len);
void hal_w25q32_erase_sector(uint32_t addr);

#endif