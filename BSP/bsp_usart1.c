#include "bsp_usart1.h"

#define USART1_TX_BUF_SIZE  256

static uint8_t  s_tx_buf[USART1_TX_BUF_SIZE];
static volatile uint16_t s_tx_head = 0;
static volatile uint16_t s_tx_tail = 0;
static volatile uint8_t  s_tx_busy = 0;
static volatile uint16_t s_tx_dma_len = 0;

void bsp_usart1_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    GPIOA->CRH |= (GPIO_CRH_CNF9_1 | GPIO_CRH_MODE9);
    GPIOA->CRH &= ~(GPIO_CRH_CNF9_0);

    GPIOA->CRH |= (GPIO_CRH_CNF10_0);
    GPIOA->CRH &= ~(GPIO_CRH_CNF10_1 | GPIO_CRH_MODE10);

    USART1->BRR = 0x271;
    USART1->CR1 &= ~USART_CR1_M;
    USART1->CR1 |= USART_CR1_TE;
}

void bsp_usart1_start(void)
{
    USART1->CR1 |= USART_CR1_UE;
}

void bsp_usart1_stop(void)
{
    USART1->CR1 &= ~USART_CR1_UE;
}

void bsp_usart1_dma_tx_init(void)
{
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    DMA1_Channel4->CCR = 0;
    DMA1_Channel4->CPAR = (uint32_t)&USART1->DR;
    DMA1_Channel4->CCR |= DMA_CCR4_DIR;
    DMA1_Channel4->CCR |= DMA_CCR4_MINC;
    DMA1_Channel4->CCR |= DMA_CCR4_TCIE;

    NVIC_SetPriority(DMA1_Channel4_IRQn, 5);
    NVIC_EnableIRQ(DMA1_Channel4_IRQn);

    USART1->CR3 |= USART_CR3_DMAT;
}

static uint16_t tx_contiguous_len(void)
{
    if (s_tx_head == s_tx_tail)
        return 0;
    if (s_tx_head > s_tx_tail)
        return s_tx_head - s_tx_tail;
    return USART1_TX_BUF_SIZE - s_tx_tail;
}

static void dma_tx_start(uint16_t len)
{
    DMA1_Channel4->CCR &= ~DMA_CCR4_EN;

    DMA1->IFCR = DMA_IFCR_CGIF4 | DMA_IFCR_CTCIF4
               | DMA_IFCR_CHTIF4 | DMA_IFCR_CTEIF4;

    DMA1_Channel4->CMAR  = (uint32_t)&s_tx_buf[s_tx_tail];
    DMA1_Channel4->CNDTR = len;
    s_tx_dma_len = len;
    s_tx_busy = 1;
    DMA1_Channel4->CCR |= DMA_CCR4_EN;
}

static void try_start_dma(void)
{
    if (s_tx_busy)
        return;

    uint16_t len = tx_contiguous_len();
    if (len == 0)
        return;

    dma_tx_start(len);
}

void DMA1_Channel4_IRQHandler(void)
{
    if (DMA1->ISR & DMA_ISR_TCIF4)
    {
        DMA1->IFCR = DMA_IFCR_CTCIF4;
        DMA1_Channel4->CCR &= ~DMA_CCR4_EN;

        s_tx_tail = (s_tx_tail + s_tx_dma_len) % USART1_TX_BUF_SIZE;
        s_tx_dma_len = 0;
        s_tx_busy = 0;

        try_start_dma();
    }
}

void bsp_usart1_send_char(uint8_t ch)
{
    uint16_t next_head = (s_tx_head + 1) % USART1_TX_BUF_SIZE;

    while (next_head == s_tx_tail)
    {
        try_start_dma();
    }

    s_tx_buf[s_tx_head] = ch;
    s_tx_head = next_head;
}

void bsp_usart1_send_string(uint8_t *data, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++)
    {
        bsp_usart1_send_char(data[i]);
    }
}

void bsp_usart1_flush(void)
{
    try_start_dma();
}

int fputc(int ch, FILE *file)
{
    bsp_usart1_send_char((uint8_t)ch);
    return ch;
}