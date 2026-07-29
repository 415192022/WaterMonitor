#include "app_tds_task.h"
#include "app_task_cfg.h"
#include "app_shared_data.h"
#include "hal_tds.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#define IIR_ALPHA_Q8    51

static float iir_f(float new_val, float prev_val)
{
    return (IIR_ALPHA_Q8 * new_val + (256 - IIR_ALPHA_Q8) * prev_val) / 256.0f;
}

static void tds_task(void *pvParameters)
{
    hal_tds_data_t tds_data;
    static float filt_ppm = 0;
    static uint8_t first = 1;

    hal_tds_init();
    vTaskDelay(pdMS_TO_TICKS(1000));

    for (;;)
    {
        tds_data = hal_tds_read();

        if (first)
        {
            filt_ppm = tds_data.ppm;
            first = 0;
        }
        else
        {
            filt_ppm = iir_f(tds_data.ppm, filt_ppm);
        }

        xSemaphoreTake(g_data_mutex, portMAX_DELAY);
        g_shared_data.tds_ppm = filt_ppm;
        g_shared_data.tds_raw = tds_data.raw;
        g_shared_data.ads_ok = tds_data.connected;
        xSemaphoreGive(g_data_mutex);

        vTaskDelay(pdMS_TO_TICKS(TDS_TASK_PERIOD_MS));
    }
}

void app_tds_task_create(void)
{
    xTaskCreate(tds_task, TDS_TASK_NAME, TDS_TASK_STACK_SIZE, NULL, TDS_TASK_PRIORITY, NULL);
}