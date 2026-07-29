#include "hal_sht40.h"
#include "drv_sht40.h"
#include "Debug.h"

void hal_sht40_init(void)
{
    drv_sht40_init(DRV_SHT40_ADDR_A);
}

hal_sht40_data_t hal_sht40_read(void)
{
    hal_sht40_data_t data;
    float temp = 0;
    float humi = 0;

    data.connected = drv_sht40_is_connected();

    if (!drv_sht40_read(&temp, &humi))
    {
        data.temperature = 0;
        data.humidity = 0;
        data.connected = 0;
        return data;
    }

    data.temperature = temp;
    data.humidity = humi;

    debug_println("[SHT40] temp=%.1fC humi=%.1f%%", temp, humi);

    return data;
}