#ifndef __DRV_HX710B_H
#define __DRV_HX710B_H

#include <stdint.h>

#define DRV_HX710B_CH_A_GAIN128   25
#define DRV_HX710B_CH_A_GAIN64    26
#define DRV_HX710B_CH_B_GAIN32    27

#define DRV_HX710B_RATE_10HZ      0
#define DRV_HX710B_RATE_40HZ      1

void drv_hx710b_init(void);
int32_t drv_hx710b_read(uint8_t channel);
void drv_hx710b_power_down(void);
void drv_hx710b_power_up(void);
uint8_t drv_hx710b_is_ready(void);

#endif