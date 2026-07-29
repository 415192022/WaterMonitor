#ifndef __DRV_SHT40_H
#define __DRV_SHT40_H

#include <stdint.h>

#define DRV_SHT40_ADDR_A        0x44
#define DRV_SHT40_ADDR_B        0x45

#define DRV_SHT40_CMD_HIGH_PREC  0xFD
#define DRV_SHT40_CMD_MED_PREC   0xF6
#define DRV_SHT40_CMD_LOW_PREC   0xE0

#define DRV_SHT40_CMD_SOFT_RESET 0x94

void drv_sht40_init(uint8_t addr);
uint8_t drv_sht40_is_connected(void);
uint8_t drv_sht40_read(float *temp, float *humi);

#endif