#ifndef __SOFT_I2C_DEVICE_H
#define __SOFT_I2C_DEVICE_H

#include "stm32f10x.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef FREERTOS_H
    #define SOFT_I2C_USE_RTOS  1
#else
    #define SOFT_I2C_USE_RTOS  0
#endif

typedef enum {
    SOFT_I2C_ERR_OK              = 0,
    SOFT_I2C_ERR_NULL_PARAM      = -1,
    SOFT_I2C_ERR_NOT_INIT        = -2,
    SOFT_I2C_ERR_BUSY            = -3,
    SOFT_I2C_ERR_TIMEOUT         = -4,
    SOFT_I2C_ERR_NACK            = -5,
    SOFT_I2C_ERR_ADDR_MISMATCH   = -6,
#if SOFT_I2C_USE_RTOS
    SOFT_I2C_ERR_MUTEX_TIMEOUT   = -10,
#endif
} SoftI2CErrorCode_t;

typedef void (*SoftI2CCpltCallback_t)(void *user_data);
typedef void (*SoftI2CErrorCallback_t)(SoftI2CErrorCode_t error_code, const char *device_name);

typedef struct {
    GPIO_TypeDef *scl_port;
    uint16_t scl_pin;
    GPIO_TypeDef *sda_port;
    uint16_t sda_pin;
    uint8_t slave_addr;
    volatile uint8_t delay_count;
    volatile bool is_initialized;
    volatile bool is_busy;
    volatile uint32_t tx_count;
    volatile uint32_t rx_count;
    volatile uint32_t error_count;
#if SOFT_I2C_USE_RTOS
    void *mutex;
    uint32_t mutex_timeout_ms;
#endif
    SoftI2CCpltCallback_t on_tx_complete;
    SoftI2CCpltCallback_t on_rx_complete;
    SoftI2CErrorCallback_t on_error;
    void *user_data;
    const char *device_name;
    bool debug_enable;
} SoftI2CDevice_t;

int8_t soft_i2c_device_init(SoftI2CDevice_t *dev);
int8_t soft_i2c_device_deinit(SoftI2CDevice_t *dev);
void soft_i2c_start(SoftI2CDevice_t *dev);
void soft_i2c_stop(SoftI2CDevice_t *dev);
void soft_i2c_send_byte(SoftI2CDevice_t *dev, uint8_t data);
uint8_t soft_i2c_recv_byte(SoftI2CDevice_t *dev);
void soft_i2c_ack(SoftI2CDevice_t *dev);
void soft_i2c_nack(SoftI2CDevice_t *dev);
uint8_t soft_i2c_wait_ack(SoftI2CDevice_t *dev);
int8_t soft_i2c_write(SoftI2CDevice_t *dev, const uint8_t *data, uint16_t length, bool send_stop);
int8_t soft_i2c_read(SoftI2CDevice_t *dev, uint8_t *buffer, uint16_t length);
bool soft_i2c_is_ready(SoftI2CDevice_t *dev);
uint32_t soft_i2c_get_tx_count(SoftI2CDevice_t *dev);
uint32_t soft_i2c_get_rx_count(SoftI2CDevice_t *dev);
uint32_t soft_i2c_get_error_count(SoftI2CDevice_t *dev);
void soft_i2c_reset_stats(SoftI2CDevice_t *dev);

#endif