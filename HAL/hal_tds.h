#ifndef __HAL_TDS_H
#define __HAL_TDS_H

#include <stdint.h>

typedef struct {
    float ppm;
    int16_t raw;
    float voltage;
    uint8_t connected;
} hal_tds_data_t;

void hal_tds_init(void);
hal_tds_data_t hal_tds_read(void);

#endif