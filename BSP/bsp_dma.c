#include "bsp_dma.h"

#define BSP_DMA_M2M_CH      DMA1_Channel2

void bsp_dma_m2m_init(void)
{
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    BSP_DMA_M2M_CH->CCR = 0;
    BSP_DMA_M2M_CH->CCR |= DMA_CCR2_MEM2MEM;
    BSP_DMA_M2M_CH->CCR |= DMA_CCR2_PL_1;
    BSP_DMA_M2M_CH->CCR |= DMA_CCR2_PSIZE_0;
    BSP_DMA_M2M_CH->CCR |= DMA_CCR2_MSIZE_0;
    BSP_DMA_M2M_CH->CCR |= DMA_CCR2_MINC;
    BSP_DMA_M2M_CH->CCR |= DMA_CCR2_DIR;
    BSP_DMA_M2M_CH->CCR &= ~DMA_CCR2_PINC;
    BSP_DMA_M2M_CH->CNDTR = 0;
}

void bsp_dma_m2m_start(uint32_t src, uint32_t dst, uint16_t count)
{
    BSP_DMA_M2M_CH->CCR &= ~DMA_CCR2_EN;

    DMA1->IFCR = DMA_IFCR_CGIF2 | DMA_IFCR_CTCIF2
               | DMA_IFCR_CHTIF2 | DMA_IFCR_CTEIF2;

    BSP_DMA_M2M_CH->CMAR  = src;
    BSP_DMA_M2M_CH->CPAR  = dst;
    BSP_DMA_M2M_CH->CNDTR = count;
    BSP_DMA_M2M_CH->CCR  |= DMA_CCR2_EN;
}

uint8_t bsp_dma_m2m_is_done(void)
{
    return (DMA1->ISR & DMA_ISR_TCIF2) ? 1 : 0;
}

uint8_t bsp_dma_m2m_wait(void)
{
    uint32_t timeout = 500000;
    while (!(DMA1->ISR & DMA_ISR_TCIF2))
    {
        if (--timeout == 0)
        {
            BSP_DMA_M2M_CH->CCR &= ~DMA_CCR2_EN;
            DMA1->IFCR = DMA_IFCR_CGIF2 | DMA_IFCR_CTCIF2
                       | DMA_IFCR_CHTIF2 | DMA_IFCR_CTEIF2;
            return 0;
        }
    }
    DMA1->IFCR = DMA_IFCR_CTCIF2;
    return 1;
}