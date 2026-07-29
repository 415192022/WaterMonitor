#include "app_shared_data.h"

app_shared_data_t g_shared_data = {0};
SemaphoreHandle_t g_data_mutex = NULL;

void app_shared_data_init(void)
{
    g_data_mutex = xSemaphoreCreateMutex();
}