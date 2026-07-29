#ifndef __BSP_USART1_H
#define __BSP_USART1_H

#include "stm32f10x.h"
#include <stdio.h>

void bsp_usart1_init(void);
void bsp_usart1_start(void);
void bsp_usart1_stop(void);
void bsp_usart1_dma_tx_init(void);
void bsp_usart1_send_char(uint8_t ch);
void bsp_usart1_send_string(uint8_t *data, uint16_t len);
void bsp_usart1_flush(void);

#endif