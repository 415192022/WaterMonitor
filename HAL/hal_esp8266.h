#ifndef __HAL_ESP8266_H
#define __HAL_ESP8266_H

#include <stdint.h>

void hal_esp8266_init(void);
void hal_esp8266_send_data(float tds, float level, float press, float temp, float humi, uint8_t status);

#endif