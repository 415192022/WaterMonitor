#ifndef __DRV_ADS1115_H
#define __DRV_ADS1115_H

#include <stdint.h>

#define DRV_ADS1115_ADDR_GND        0x48
#define DRV_ADS1115_ADDR_VDD        0x49
#define DRV_ADS1115_ADDR_SDA        0x4A
#define DRV_ADS1115_ADDR_SCL        0x4B

#define DRV_ADS1115_MUX_AIN0        0x4000
#define DRV_ADS1115_MUX_AIN1        0x5000
#define DRV_ADS1115_MUX_AIN2        0x6000
#define DRV_ADS1115_MUX_AIN3        0x7000

#define DRV_ADS1115_GAIN_6144       0x0000
#define DRV_ADS1115_GAIN_4096       0x0200
#define DRV_ADS1115_GAIN_2048       0x0400
#define DRV_ADS1115_GAIN_1024       0x0600
#define DRV_ADS1115_GAIN_0512       0x0800
#define DRV_ADS1115_GAIN_0256       0x0A00

#define DRV_ADS1115_DR_8SPS         0x0000
#define DRV_ADS1115_DR_16SPS        0x0020
#define DRV_ADS1115_DR_32SPS        0x0040
#define DRV_ADS1115_DR_64SPS        0x0060
#define DRV_ADS1115_DR_128SPS       0x0080
#define DRV_ADS1115_DR_250SPS       0x00A0
#define DRV_ADS1115_DR_475SPS       0x00C0
#define DRV_ADS1115_DR_860SPS       0x00E0

void drv_ads1115_init(uint8_t addr, uint16_t gain);
int16_t drv_ads1115_read_channel(uint16_t mux);
float drv_ads1115_read_voltage(uint16_t mux);
uint8_t drv_ads1115_is_connected(void);

#endif