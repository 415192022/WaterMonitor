#include "bsp_fsmc.h"
#include "bsp_gpio.h"

void bsp_fsmc_lcd_init(void)
{
    RCC->APB2ENR |= 1 << 8;
    RCC->APB2ENR |= 1 << 5;
    RCC->APB2ENR |= 1 << 6;
    RCC->APB2ENR |= 1 << 3;
    RCC->AHBENR |= 1 << 8;

    bsp_gpio_init(GPIOG, BSP_GPIO_PIN12,
                  BSP_GPIO_MODE_AF, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
    bsp_gpio_init(GPIOD, BSP_GPIO_PIN5,
                  BSP_GPIO_MODE_AF, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
    bsp_gpio_init(GPIOD, BSP_GPIO_PIN4,
                  BSP_GPIO_MODE_AF, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
    bsp_gpio_init(GPIOG, BSP_GPIO_PIN0,
                  BSP_GPIO_MODE_AF, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);

    bsp_gpio_init(GPIOD, (3 << 0) | (7 << 8) | (3 << 14),
                  BSP_GPIO_MODE_AF, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
    bsp_gpio_init(GPIOE, (0X1FF << 7),
                  BSP_GPIO_MODE_AF, BSP_GPIO_OTYPE_PP, BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);

    BSP_FSMC_REGION4_BCR = 0X00000000;
    BSP_FSMC_REGION4_BTR = 0X00000000;
    BSP_FSMC_REGION4_BWTR = 0X00000000;

    BSP_FSMC_REGION4_BCR |= 1 << 12;
    BSP_FSMC_REGION4_BCR |= 1 << 14;
    BSP_FSMC_REGION4_BCR |= 1 << 4;

    BSP_FSMC_REGION4_BTR |= 0 << 28;
    BSP_FSMC_REGION4_BTR |= 0 << 0;
    BSP_FSMC_REGION4_BTR |= 15 << 8;

    BSP_FSMC_REGION4_BWTR |= 0 << 28;
    BSP_FSMC_REGION4_BWTR |= 3 << 0;
    BSP_FSMC_REGION4_BWTR |= 3 << 8;

    BSP_FSMC_REGION4_BCR |= 1 << 0;
    BSP_FSMC_REGION4_BCR |= (uint32_t)1 << 31;
}