#include "drv_hx710b.h"
#include "bsp_gpio.h"
#include "bsp_delay.h"

/*
 * HX710B压力传感器接线说明：
 * 
 * STM32引脚    HX710B模块引脚    说明
 * PC13    →    SCK              时钟线（STM32输出）
 * PF0     →    DT               数据线（STM32输入）
 * 
 * 注意：PC13和PF0在开发板上相邻，便于接线
 */
#define HX710B_SCK_PORT     GPIOC
#define HX710B_SCK_PIN      BSP_GPIO_PIN13
#define HX710B_DT_PORT      GPIOF
#define HX710B_DT_PIN       BSP_GPIO_PIN0

#define HX710B_SCK_H()      bsp_gpio_pin_set(HX710B_SCK_PORT, HX710B_SCK_PIN, 1)
#define HX710B_SCK_L()      bsp_gpio_pin_set(HX710B_SCK_PORT, HX710B_SCK_PIN, 0)
#define HX710B_DT_READ()    ((HX710B_DT_PORT->IDR & HX710B_DT_PIN) ? 1 : 0)

static uint8_t s_channel = DRV_HX710B_CH_A_GAIN128;

void drv_hx710b_init(void)
{
    RCC->APB2ENR |= (1 << 4) | (1 << 7);

    bsp_gpio_init(HX710B_SCK_PORT, HX710B_SCK_PIN,
                  BSP_GPIO_MODE_OUT, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_NONE);
    bsp_gpio_init(HX710B_DT_PORT, HX710B_DT_PIN,
                  BSP_GPIO_MODE_IN, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);

    HX710B_SCK_L();
}

uint8_t drv_hx710b_is_ready(void)
{
    return (HX710B_DT_READ() == 0);
}

int32_t drv_hx710b_read(uint8_t channel)
{
    int32_t value = 0;
    uint8_t i;

    s_channel = channel;

    HX710B_SCK_L();

    while (HX710B_DT_READ())
    {
    }

    for (i = 0; i < 24; i++)
    {
        HX710B_SCK_H();
        bsp_delay_us(1);
        value = value << 1;
        HX710B_SCK_L();
        bsp_delay_us(1);
        if (HX710B_DT_READ())
        {
            value++;
        }
    }

    for (i = 0; i < (s_channel - 24); i++)
    {
        HX710B_SCK_H();
        bsp_delay_us(1);
        HX710B_SCK_L();
        bsp_delay_us(1);
    }

    if (value & 0x800000)
    {
        value |= 0xFF000000;
    }

    return value;
}

void drv_hx710b_power_down(void)
{
    HX710B_SCK_L();
    bsp_delay_us(1);
    HX710B_SCK_H();
    bsp_delay_us(70);
}

void drv_hx710b_power_up(void)
{
    HX710B_SCK_L();
}