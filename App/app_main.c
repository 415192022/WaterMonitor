#include "app_main.h"
#include "app_shared_data.h"
#include "app_tds_task.h"
#include "app_water_task.h"
#include "app_sht40_task.h"
#include "app_monitor.h"
#include "FreeRTOS.h"
#include "task.h"

void app_main_start(void)
{
    app_shared_data_init();

    app_tds_task_create();
    app_water_task_create();
    app_sht40_task_create();
    app_monitor_task_create();

    vTaskStartScheduler();
}