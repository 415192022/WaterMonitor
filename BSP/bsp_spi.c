#include "bsp_spi.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

static volatile uint8_t s_slave_tx_buf[SPI_SLAVE_BUF_SIZE];
static volatile uint8_t s_slave_tx_len = 0;
static volatile uint8_t s_slave_tx_idx = 0;
static volatile bool s_slave_requested = false;

volatile uint32_t g_exti_count = 0;
volatile uint32_t g_spi1_count = 0;

void bsp_spi1_slave_init(void)
{
    printf("[SPI1] Init: enabling clocks...\r\n");

    RCC->APB2ENR |= (1 << 0) | (1 << 2);
    RCC->APB2ENR |= (1 << 12);

    printf("[SPI1] Configuring PA4(NSS), PA5(SCK), PA6(MISO)...\r\n");

    GPIOA->CRL &= ~(0x0F << 16);
    GPIOA->CRL |= 0x08 << 16;
    GPIOA->ODR |= (1 << 4);

    GPIOA->CRL &= ~(0x0F << 20);
    GPIOA->CRL |= 0x04 << 20;

    GPIOA->CRL &= ~(0x0F << 24);
    GPIOA->CRL |= 0x09 << 24;

    printf("[SPI1] Configuring SPI1 peripheral...\r\n");

    SPI1->CR1 = 0;
    SPI1->CR1 |= 0 << 0;
    SPI1->CR1 |= 0 << 1;
    SPI1->CR1 |= 0 << 2;
    SPI1->CR1 |= 7 << 3;
    SPI1->CR1 |= 0 << 7;
    SPI1->CR1 |= 0 << 8;
    SPI1->CR1 |= 0 << 9;
    SPI1->CR1 |= 0 << 10;
    SPI1->CR1 |= 0 << 11;
    SPI1->CR1 |= 0 << 15;

    SPI1->CR2 = 0;
    SPI1->CR2 |= (1 << 2) | (1 << 6);

    printf("[SPI1] Enabling SPI1 (Slave mode)...\r\n");
    SPI1->CR1 |= 1 << 6;

    printf("[SPI1] Setting up EXTI on PA4...\r\n");
    EXTI->IMR |= 1 << 4;
    EXTI->FTSR |= 1 << 4;
    EXTI->RTSR |= 1 << 4;
    AFIO->EXTICR[1] &= ~(0x0F << 0);
    AFIO->EXTICR[1] |= 0x00 << 0;
    NVIC_EnableIRQ(EXTI4_IRQn);
    NVIC_SetPriority(EXTI4_IRQn, 1);

    printf("[SPI1] Enabling SPI1 IRQ...\r\n");
    NVIC_EnableIRQ(SPI1_IRQn);
    NVIC_SetPriority(SPI1_IRQn, 1);

    printf("[SPI1] Init complete! CR1=0x%08X CR2=0x%08X\r\n", SPI1->CR1, SPI1->CR2);
}

void bsp_spi1_slave_set_tx_buf(const uint8_t *buf, uint8_t len)
{
    taskENTER_CRITICAL();
    {
        if (len > SPI_SLAVE_BUF_SIZE) len = SPI_SLAVE_BUF_SIZE;
        for (uint8_t i = 0; i < len; i++)
        {
            s_slave_tx_buf[i] = buf[i];
        }
        s_slave_tx_len = len;
        s_slave_tx_idx = 0;
    }
    taskEXIT_CRITICAL();

    static TickType_t s_tx_print_timer = 0;
    if (xTaskGetTickCount() - s_tx_print_timer >= pdMS_TO_TICKS(10000))
    {
        s_tx_print_timer = xTaskGetTickCount();
        printf("[SPI1] TX: %dB [%.2X %.2X ...] IRQ[%lu,%lu]\r\n",
               len, buf[0], buf[1], g_exti_count, g_spi1_count);
    }
}

bool bsp_spi1_slave_is_requested(void)
{
    if (s_slave_requested)
    {
        s_slave_requested = false;
        return true;
    }
    return false;
}

void EXTI4_IRQHandler(void)
{
    if (EXTI->PR & (1 << 4))
    {
        EXTI->PR |= (1 << 4);
        g_exti_count++;

        if (GPIOA->IDR & (1 << 4))
        {
            s_slave_tx_idx = 0;
            s_slave_requested = false;
        }
        else
        {
            s_slave_requested = true;
            s_slave_tx_idx = 0;

            if (s_slave_tx_len > 0)
            {
                SPI1->DR = s_slave_tx_buf[0];
                s_slave_tx_idx = 1;
            }
        }
    }
}

void SPI1_IRQHandler(void)
{
    if (SPI1->SR & (1 << 0))
    {
        (void)SPI1->DR;
        g_spi1_count++;

        if (s_slave_tx_idx < s_slave_tx_len)
        {
            SPI1->DR = s_slave_tx_buf[s_slave_tx_idx];
            s_slave_tx_idx++;
        }
    }
}