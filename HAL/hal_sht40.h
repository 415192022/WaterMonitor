#ifndef __HAL_SHT40_H
#define __HAL_SHT40_H

#include <stdint.h>

typedef struct {
    float temperature;
    float humidity;
    uint8_t connected;
} hal_sht40_data_t;

void hal_sht40_init(void);
hal_sht40_data_t hal_sht40_read(void);

#endif