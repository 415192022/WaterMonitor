#include "hal_esp8266.h"
#include "drv_esp8266_spi.h"
#include <stdio.h>

void hal_esp8266_init(void)
{
    printf("[ESP] Init: initializing ESP8266 SPI communication...\r\n");
    drv_esp8266_spi_init();
    printf("[ESP] Init: done\r\n");
}

void hal_esp8266_send_data(float tds, float level, float press, float temp, float humi, uint8_t status)
{
    drv_esp8266_spi_send_frame(tds, level, press, temp, humi, status);
}