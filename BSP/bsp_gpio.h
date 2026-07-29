#ifndef __BSP_GPIO_H
#define __BSP_GPIO_H

#include "stm32f10x.h"

#define BSP_GPIO_MODE_IN        0
#define BSP_GPIO_MODE_OUT       1
#define BSP_GPIO_MODE_AF        2
#define BSP_GPIO_MODE_AIN       3

#define BSP_GPIO_SPEED_LOW      2
#define BSP_GPIO_SPEED_MID      1
#define BSP_GPIO_SPEED_HIGH     3

#define BSP_GPIO_PUPD_NONE      0
#define BSP_GPIO_PUPD_PU        1
#define BSP_GPIO_PUPD_PD        2

#define BSP_GPIO_OTYPE_PP       0
#define BSP_GPIO_OTYPE_OD       1

#define BSP_GPIO_PIN0           1<<0
#define BSP_GPIO_PIN1           1<<1
#define BSP_GPIO_PIN2           1<<2
#define BSP_GPIO_PIN3           1<<3
#define BSP_GPIO_PIN4           1<<4
#define BSP_GPIO_PIN5           1<<5
#define BSP_GPIO_PIN6           1<<6
#define BSP_GPIO_PIN7           1<<7
#define BSP_GPIO_PIN8           1<<8
#define BSP_GPIO_PIN9           1<<9
#define BSP_GPIO_PIN10          1<<10
#define BSP_GPIO_PIN11          1<<11
#define BSP_GPIO_PIN12          1<<12
#define BSP_GPIO_PIN13          1<<13
#define BSP_GPIO_PIN14          1<<14
#define BSP_GPIO_PIN15          1<<15

void bsp_gpio_init(GPIO_TypeDef *p_gpiox, uint16_t pinx, uint32_t mode,
                   uint32_t otype, uint32_t ospeed, uint32_t pupd);
void bsp_gpio_pin_set(GPIO_TypeDef *p_gpiox, uint16_t pinx, uint8_t status);
uint8_t bsp_gpio_pin_read(GPIO_TypeDef *p_gpiox, uint16_t pinx);

#endif