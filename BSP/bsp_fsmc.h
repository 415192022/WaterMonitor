#ifndef __BSP_FSMC_H
#define __BSP_FSMC_H

#include "stm32f10x.h"

#define BSP_FSMC_BANK1_REGION4_BASE   0x6C000000

#define BSP_FSMC_REGION4_BCR          FSMC_Bank1->BTCR[6]
#define BSP_FSMC_REGION4_BTR          FSMC_Bank1->BTCR[7]
#define BSP_FSMC_REGION4_BWTR         FSMC_Bank1E->BWTR[6]

typedef struct {
    volatile uint16_t REG;
    volatile uint16_t RAM;
} bsp_fsmc_lcd_t;

#define BSP_FSMC_LCD_BASE   (uint32_t)(BSP_FSMC_BANK1_REGION4_BASE | 0x7FE)
#define BSP_FSMC_LCD        ((bsp_fsmc_lcd_t *)BSP_FSMC_LCD_BASE)

void bsp_fsmc_lcd_init(void);

#endif