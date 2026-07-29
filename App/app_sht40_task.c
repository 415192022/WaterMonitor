#include "app_sht40_task.h"
#include "app_task_cfg.h"
#include "app_shared_data.h"
#include "hal_sht40.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

static void sht40_task(void *pvParameters)
{
    hal_sht40_data_t sht40_data;

    hal_sht40_init();
    vTaskDelay(pdMS_TO_TICKS(1000));

    for (;;)
    {
        sht40_data = hal_sht40_read();

        xSemaphoreTake(g_data_mutex, portMAX_DELAY);
        g_shared_data.temperature = sht40_data.temperature;
        g_shared_data.humidity = sht40_data.humidity;
        g_shared_data.sht40_ok = sht40_data.connected;
        xSemaphoreGive(g_data_mutex);

        vTaskDelay(pdMS_TO_TICKS(SHT40_TASK_PERIOD_MS));
    }
}

void app_sht40_task_create(void)
{
    xTaskCreate(sht40_task, SHT40_TASK_NAME, SHT40_TASK_STACK_SIZE, NULL, SHT40_TASK_PRIORITY, NULL);
}