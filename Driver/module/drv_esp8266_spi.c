#include "drv_esp8266_spi.h"
#include "bsp_spi.h"
#include <string.h>
#include <stdio.h>

#define FRAME_HEADER_0       0x55
#define FRAME_HEADER_1       0xAA
#define FRAME_MAX_LEN        24
#define FRAME_DATA_LEN       20

static uint8_t s_tx_buf[FRAME_MAX_LEN];
static uint8_t s_tx_len = 0;

void drv_esp8266_spi_init(void)
{
    printf("[DRV-ESP] Init: initializing SPI1 slave...\r\n");
    bsp_spi1_slave_init();
    
    printf("[DRV-ESP] DEBUG: Filling TX buffer with test data...\r\n");
    uint8_t test_buf[24];
    test_buf[0] = FRAME_HEADER_0;
    test_buf[1] = FRAME_HEADER_1;
    for (int i = 2; i < 22; i++) test_buf[i] = (uint8_t)i;
    test_buf[22] = 0x01;
    test_buf[23] = 0x00;
    bsp_spi1_slave_set_tx_buf(test_buf, 24);
    
    printf("[DRV-ESP] Init: done\r\n");
}

bool drv_esp8266_spi_send_frame(float tds, float level, float press, float temp, float humi, uint8_t status)
{
    uint8_t pos = 0;
    
    s_tx_buf[pos++] = FRAME_HEADER_0;
    s_tx_buf[pos++] = FRAME_HEADER_1;
    
    memcpy(&s_tx_buf[pos], &tds, 4);
    pos += 4;
    memcpy(&s_tx_buf[pos], &level, 4);
    pos += 4;
    memcpy(&s_tx_buf[pos], &press, 4);
    pos += 4;
    memcpy(&s_tx_buf[pos], &temp, 4);
    pos += 4;
    memcpy(&s_tx_buf[pos], &humi, 4);
    pos += 4;
    
    s_tx_buf[pos++] = status;
    
    uint8_t crc = 0;
    for (uint8_t i = 0; i < pos; i++)
    {
        crc += s_tx_buf[i];
    }
    s_tx_buf[pos++] = crc;
    
    s_tx_len = pos;
    
    bsp_spi1_slave_set_tx_buf(s_tx_buf, s_tx_len);
    
    extern volatile uint32_t g_exti_count;
    extern volatile uint32_t g_spi1_count;
    printf("[DRV-ESP] Send: tds=%.1f IRQ[EXTI=%lu,SPI1=%lu]\r\n", tds, g_exti_count, g_spi1_count);
    
    return true;
}