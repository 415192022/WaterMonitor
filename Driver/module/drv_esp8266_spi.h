#ifndef __DRV_ESP8266_SPI_H
#define __DRV_ESP8266_SPI_H

#include <stdint.h>
#include <stdbool.h>

void drv_esp8266_spi_init(void);
bool drv_esp8266_spi_send_frame(float tds, float level, float press, float temp, float humi, uint8_t status);

#endif