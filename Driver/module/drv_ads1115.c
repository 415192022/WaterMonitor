#include "drv_ads1115.h"
#include "soft_i2c_device.h"
#include "bsp_gpio.h"
#include "bsp_delay.h"

static SoftI2CDevice_t s_ads1115_dev = {
    .scl_port       = GPIOB,
    .scl_pin        = BSP_GPIO_PIN6,
    .sda_port       = GPIOB,
    .sda_pin        = BSP_GPIO_PIN7,
    .slave_addr     = DRV_ADS1115_ADDR_GND,
    .delay_count    = 10,
    .is_initialized = false,
    .is_busy        = false,
    .tx_count       = 0,
    .rx_count       = 0,
    .error_count    = 0,
    .device_name    = "ADS1115",
    .debug_enable   = false,
};

static uint16_t s_ads1115_gain = DRV_ADS1115_GAIN_4096;

static void ads1115_write_reg(uint8_t reg, uint16_t value)
{
    uint8_t buf[3];
    
    buf[0] = reg;
    buf[1] = (uint8_t)(value >> 8);
    buf[2] = (uint8_t)(value & 0xFF);

    soft_i2c_start(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, s_ads1115_dev.slave_addr << 1);
    soft_i2c_wait_ack(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, buf[0]);
    soft_i2c_wait_ack(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, buf[1]);
    soft_i2c_wait_ack(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, buf[2]);
    soft_i2c_wait_ack(&s_ads1115_dev);
    soft_i2c_stop(&s_ads1115_dev);
}

static uint16_t ads1115_read_reg(uint8_t reg)
{
    uint16_t value;

    soft_i2c_start(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, s_ads1115_dev.slave_addr << 1);
    soft_i2c_wait_ack(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, reg);
    soft_i2c_wait_ack(&s_ads1115_dev);

    soft_i2c_start(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, (s_ads1115_dev.slave_addr << 1) | 0x01);
    soft_i2c_wait_ack(&s_ads1115_dev);

    value = (uint16_t)soft_i2c_recv_byte(&s_ads1115_dev) << 8;
    soft_i2c_ack(&s_ads1115_dev);
    value |= soft_i2c_recv_byte(&s_ads1115_dev);
    soft_i2c_nack(&s_ads1115_dev);
    soft_i2c_stop(&s_ads1115_dev);

    return value;
}

void drv_ads1115_init(uint8_t addr, uint16_t gain)
{
    s_ads1115_dev.slave_addr = addr;
    s_ads1115_gain = gain;

    soft_i2c_device_init(&s_ads1115_dev);

    ads1115_write_reg(0x01, 0x0000);
    bsp_delay_ms(10);
}

int16_t drv_ads1115_read_channel(uint16_t mux)
{
    uint16_t config;
    int16_t raw;

    config = 0x8000 | mux | s_ads1115_gain | 0x0100 | DRV_ADS1115_DR_128SPS | 0x0003;
    ads1115_write_reg(0x01, config);

    bsp_delay_ms(10);

    raw = (int16_t)ads1115_read_reg(0x00);
    return raw;
}

float drv_ads1115_read_voltage(uint16_t mux)
{
    int16_t raw;
    float fsr;
    float voltage;

    raw = drv_ads1115_read_channel(mux);

    switch (s_ads1115_gain)
    {
        case DRV_ADS1115_GAIN_6144: fsr = 6.144f; break;
        case DRV_ADS1115_GAIN_4096: fsr = 4.096f; break;
        case DRV_ADS1115_GAIN_2048: fsr = 2.048f; break;
        case DRV_ADS1115_GAIN_1024: fsr = 1.024f; break;
        case DRV_ADS1115_GAIN_0512: fsr = 0.512f; break;
        case DRV_ADS1115_GAIN_0256: fsr = 0.256f; break;
        default: fsr = 2.048f; break;
    }

    voltage = (float)raw / 32767.0f * fsr;
    return voltage;
}

uint8_t drv_ads1115_is_connected(void)
{
    soft_i2c_start(&s_ads1115_dev);
    soft_i2c_send_byte(&s_ads1115_dev, s_ads1115_dev.slave_addr << 1);
    if (soft_i2c_wait_ack(&s_ads1115_dev) != 0)
    {
        soft_i2c_stop(&s_ads1115_dev);
        return 0;
    }
    soft_i2c_stop(&s_ads1115_dev);
    return 1;
}