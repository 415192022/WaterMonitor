#include "app_water_task.h"
#include "app_task_cfg.h"
#include "app_shared_data.h"
#include "hal_water_level.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#define IIR_ALPHA_Q8    51

static float iir_f(float new_val, float prev_val)
{
    return (IIR_ALPHA_Q8 * new_val + (256 - IIR_ALPHA_Q8) * prev_val) / 256.0f;
}

static void water_task(void *pvParameters)
{
    hal_water_level_data_t wl_data;
    static float filt_level = 0;
    static float filt_press = 0;
    static uint8_t first = 1;

    hal_water_level_init();
    vTaskDelay(pdMS_TO_TICKS(2000));
    hal_water_level_calibrate();

    for (;;)
    {
        wl_data = hal_water_level_read();

        if (first && wl_data.ready)
        {
            filt_level = wl_data.level_cm;
            filt_press = wl_data.pressure_kpa;
            first = 0;
        }
        else if (wl_data.ready)
        {
            filt_level = iir_f(wl_data.level_cm, filt_level);
            filt_press = iir_f(wl_data.pressure_kpa, filt_press);
        }

        xSemaphoreTake(g_data_mutex, portMAX_DELAY);
        g_shared_data.water_level_cm = filt_level;
        g_shared_data.pressure_kpa = filt_press;
        g_shared_data.hx710b_raw = wl_data.raw;
        g_shared_data.hx710b_ok = wl_data.ready;
        xSemaphoreGive(g_data_mutex);

        vTaskDelay(pdMS_TO_TICKS(WATER_TASK_PERIOD_MS));
    }
}

void app_water_task_create(void)
{
    xTaskCreate(water_task, WATER_TASK_NAME, WATER_TASK_STACK_SIZE, NULL, WATER_TASK_PRIORITY, NULL);
}