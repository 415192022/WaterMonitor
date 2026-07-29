#include "bsp_gpio.h"

void bsp_gpio_init(GPIO_TypeDef *p_gpiox, uint16_t pinx, uint32_t mode,
                   uint32_t otype, uint32_t ospeed, uint32_t pupd)
{
    uint32_t pinpos = 0, pos = 0, curpin = 0;
    uint32_t config = 0;

    for (pinpos = 0; pinpos < 16; pinpos++)
    {
        pos = 1 << pinpos;
        curpin = pinx & pos;

        if (curpin == pos)
        {
            config = 0;

            if (mode == 0X01)
            {
                config = ospeed & 0X03;
                config |= (otype & 0X01) << 2;
            }
            else if (mode == 0X02)
            {
                config = ospeed & 0X03;
                config |= (2 | (otype & 0X01)) << 2;
            }
            else if (mode == 0)
            {
                if (pupd == 0)
                {
                    config = 1 << 2;
                }
                else
                {
                    config = 1 << 3;
                    p_gpiox->ODR &= ~(1 << pinpos);
                    p_gpiox->ODR |= (pupd & 0X01) << pinpos;
                }
            }

            if (pinpos <= 7)
            {
                p_gpiox->CRL &= ~(0X0F << (pinpos * 4));
                p_gpiox->CRL |= config << (pinpos * 4);
            }
            else
            {
                p_gpiox->CRH &= ~(0X0F << ((pinpos - 8) * 4));
                p_gpiox->CRH |= config << ((pinpos - 8) * 4);
            }
        }
    }
}

void bsp_gpio_pin_set(GPIO_TypeDef *p_gpiox, uint16_t pinx, uint8_t status)
{
    if (status & 0X01)
    {
        p_gpiox->BSRR |= pinx;
    }
    else
    {
        p_gpiox->BSRR |= (uint32_t)pinx << 16;
    }
}

uint8_t bsp_gpio_pin_read(GPIO_TypeDef *p_gpiox, uint16_t pinx)
{
    return (uint8_t)((p_gpiox->IDR & pinx) ? 1 : 0);
}