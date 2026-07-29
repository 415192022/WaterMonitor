#ifndef __BSP_DMA_H
#define __BSP_DMA_H

#include "stm32f10x.h"

void bsp_dma_m2m_init(void);
void bsp_dma_m2m_start(uint32_t src, uint32_t dst, uint16_t count);
uint8_t bsp_dma_m2m_is_done(void);
uint8_t bsp_dma_m2m_wait(void);

#endif