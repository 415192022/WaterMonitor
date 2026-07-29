#include "hal_tds.h"
#include "drv_ads1115.h"
#include "Debug.h"

#define TDS_CHANNEL         DRV_ADS1115_MUX_AIN0
#define TDS_VOLTAGE_MAX     2.5f
#define TDS_PPM_MAX         1000.0f
#define TDS_FSR             4.096f

void hal_tds_init(void)
{
    drv_ads1115_init(DRV_ADS1115_ADDR_GND, DRV_ADS1115_GAIN_4096);
}

hal_tds_data_t hal_tds_read(void)
{
    hal_tds_data_t data;
    int16_t raw;
    float voltage;

    data.connected = drv_ads1115_is_connected();

    raw = drv_ads1115_read_channel(TDS_CHANNEL);
    data.raw = raw;

    voltage = (float)raw / 32767.0f * TDS_FSR;
    if (voltage < 0)
        voltage = 0;
    data.voltage = voltage;

    data.ppm = (voltage / TDS_VOLTAGE_MAX) * TDS_PPM_MAX;
    if (data.ppm > TDS_PPM_MAX)
        data.ppm = TDS_PPM_MAX;

    debug_println("[TDS] raw=%d v=%.3fV ppm=%.0f", raw, voltage, data.ppm);

    return data;
}