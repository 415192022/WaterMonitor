#ifndef __HAL_WATER_LEVEL_H
#define __HAL_WATER_LEVEL_H

#include <stdint.h>

typedef struct {
    float level_cm;
    float pressure_kpa;
    int32_t raw;
    int32_t delta;
    uint8_t ready;
} hal_water_level_data_t;

void hal_water_level_init(void);
void hal_water_level_calibrate(void);
hal_water_level_data_t hal_water_level_read(void);

#endif