#ifndef __BSP_DELAY_H
#define __BSP_DELAY_H

#include "stm32f10x.h"

void bsp_delay_init(void);
void bsp_delay_us(uint16_t us);
void bsp_delay_ms(uint16_t ms);
void bsp_delay_s(uint16_t s);

#endif