#include "Debug.h"

void Debug_Init(void)
{
    bsp_usart1_init();
    bsp_usart1_dma_tx_init();
    bsp_usart1_start();
}