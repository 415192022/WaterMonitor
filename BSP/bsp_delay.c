#include "bsp_delay.h"

void bsp_delay_init(void)
{
}

void bsp_delay_us(uint16_t us)
{
    uint32_t ticks = us * (SystemCoreClock / 8000000);
    while (ticks--)
        ;
}

void bsp_delay_ms(uint16_t ms)
{
    while (ms--)
    {
        bsp_delay_us(1000);
    }
}

void bsp_delay_s(uint16_t s)
{
    while (s--)
    {
        bsp_delay_ms(1000);
    }
}