#ifndef __APP_SHARED_DATA_H
#define __APP_SHARED_DATA_H

#include <stdint.h>
#include "FreeRTOS.h"
#include "semphr.h"

typedef struct {
    float tds_ppm;
    float water_level_cm;
    float pressure_kpa;
    float temperature;
    float humidity;
    int16_t tds_raw;
    int32_t hx710b_raw;
    uint8_t ads_ok;
    uint8_t hx710b_ok;
    uint8_t sht40_ok;
} app_shared_data_t;

extern app_shared_data_t g_shared_data;
extern SemaphoreHandle_t g_data_mutex;

void app_shared_data_init(void);

#endif