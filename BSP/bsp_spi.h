#ifndef __BSP_SPI_H
#define __BSP_SPI_H

#include "stm32f10x.h"
#include <stdint.h>
#include <stdbool.h>

#define SPI_SLAVE_BUF_SIZE  32

void bsp_spi1_slave_init(void);
void bsp_spi1_slave_set_tx_buf(const uint8_t *buf, uint8_t len);
bool bsp_spi1_slave_is_requested(void);

#endif