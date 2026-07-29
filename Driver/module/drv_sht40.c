#include "drv_sht40.h"
#include "soft_i2c_device.h"
#include "bsp_gpio.h"
#include "bsp_delay.h"

static SoftI2CDevice_t s_sht40_dev = {
    .scl_port       = GPIOB,
    .scl_pin        = BSP_GPIO_PIN10,
    .sda_port       = GPIOB,
    .sda_pin        = BSP_GPIO_PIN11,
    .slave_addr     = DRV_SHT40_ADDR_A,
    .delay_count    = 10,
    .is_initialized = false,
    .is_busy        = false,
    .tx_count       = 0,
    .rx_count       = 0,
    .error_count    = 0,
    .device_name    = "SHT40",
    .debug_enable   = false,
};

static uint8_t sht40_crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;
    uint8_t i;
    uint8_t bit;

    for (i = 0; i < len; i++)
    {
        crc ^= data[i];
        for (bit = 8; bit > 0; bit--)
        {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc = crc << 1;
        }
    }
    return crc;
}

void drv_sht40_init(uint8_t addr)
{
    s_sht40_dev.slave_addr = addr;

    soft_i2c_device_init(&s_sht40_dev);

    soft_i2c_start(&s_sht40_dev);
    soft_i2c_send_byte(&s_sht40_dev, s_sht40_dev.slave_addr << 1);
    soft_i2c_wait_ack(&s_sht40_dev);
    soft_i2c_send_byte(&s_sht40_dev, DRV_SHT40_CMD_SOFT_RESET);
    soft_i2c_wait_ack(&s_sht40_dev);
    soft_i2c_stop(&s_sht40_dev);

    bsp_delay_ms(5);
}

uint8_t drv_sht40_is_connected(void)
{
    soft_i2c_start(&s_sht40_dev);
    soft_i2c_send_byte(&s_sht40_dev, s_sht40_dev.slave_addr << 1);
    if (soft_i2c_wait_ack(&s_sht40_dev) != 0)
    {
        soft_i2c_stop(&s_sht40_dev);
        return 0;
    }
    soft_i2c_stop(&s_sht40_dev);
    return 1;
}

uint8_t drv_sht40_read(float *temp, float *humi)
{
    uint8_t buf[6];
    uint16_t raw_temp;
    uint16_t raw_humi;

    soft_i2c_start(&s_sht40_dev);
    soft_i2c_send_byte(&s_sht40_dev, s_sht40_dev.slave_addr << 1);
    if (soft_i2c_wait_ack(&s_sht40_dev) != 0)
    {
        soft_i2c_stop(&s_sht40_dev);
        return 0;
    }
    soft_i2c_send_byte(&s_sht40_dev, DRV_SHT40_CMD_HIGH_PREC);
    if (soft_i2c_wait_ack(&s_sht40_dev) != 0)
    {
        soft_i2c_stop(&s_sht40_dev);
        return 0;
    }
    soft_i2c_stop(&s_sht40_dev);

    bsp_delay_ms(10);

    soft_i2c_start(&s_sht40_dev);
    soft_i2c_send_byte(&s_sht40_dev, (s_sht40_dev.slave_addr << 1) | 0x01);
    if (soft_i2c_wait_ack(&s_sht40_dev) != 0)
    {
        soft_i2c_stop(&s_sht40_dev);
        return 0;
    }

    buf[0] = soft_i2c_recv_byte(&s_sht40_dev); soft_i2c_ack(&s_sht40_dev);
    buf[1] = soft_i2c_recv_byte(&s_sht40_dev); soft_i2c_ack(&s_sht40_dev);
    buf[2] = soft_i2c_recv_byte(&s_sht40_dev); soft_i2c_ack(&s_sht40_dev);
    buf[3] = soft_i2c_recv_byte(&s_sht40_dev); soft_i2c_ack(&s_sht40_dev);
    buf[4] = soft_i2c_recv_byte(&s_sht40_dev); soft_i2c_ack(&s_sht40_dev);
    buf[5] = soft_i2c_recv_byte(&s_sht40_dev); soft_i2c_nack(&s_sht40_dev);
    soft_i2c_stop(&s_sht40_dev);

    if (sht40_crc8(&buf[0], 2) != buf[2])
        return 0;
    if (sht40_crc8(&buf[3], 2) != buf[5])
        return 0;

    raw_temp = ((uint16_t)buf[0] << 8) | buf[1];
    raw_humi = ((uint16_t)buf[3] << 8) | buf[4];

    *temp = -45.0f + 175.0f * ((float)raw_temp / 65535.0f);
    *humi = -6.0f + 125.0f * ((float)raw_humi / 65535.0f);

    if (*humi < 0.0f) *humi = 0.0f;
    if (*humi > 100.0f) *humi = 100.0f;

    return 1;
}