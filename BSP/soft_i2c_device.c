#include "soft_i2c_device.h"
#include "bsp_gpio.h"
#include <stddef.h>

static void s_soft_i2c_delay(SoftI2CDevice_t *dev)
{
    volatile uint8_t i = dev->delay_count;
    while (i--);
}

static void s_sda_out(SoftI2CDevice_t *dev)
{
    bsp_gpio_init(dev->sda_port, dev->sda_pin,
                  BSP_GPIO_MODE_OUT, BSP_GPIO_OTYPE_OD,
                  BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
}

static void s_sda_in(SoftI2CDevice_t *dev)
{
    bsp_gpio_init(dev->sda_port, dev->sda_pin,
                  BSP_GPIO_MODE_IN, BSP_GPIO_OTYPE_OD,
                  BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
}

static void s_scl_high(SoftI2CDevice_t *dev)
{
    bsp_gpio_pin_set(dev->scl_port, dev->scl_pin, 1);
}

static void s_scl_low(SoftI2CDevice_t *dev)
{
    bsp_gpio_pin_set(dev->scl_port, dev->scl_pin, 0);
}

static void s_sda_high(SoftI2CDevice_t *dev)
{
    bsp_gpio_pin_set(dev->sda_port, dev->sda_pin, 1);
}

static void s_sda_low(SoftI2CDevice_t *dev)
{
    bsp_gpio_pin_set(dev->sda_port, dev->sda_pin, 0);
}

static uint8_t s_sda_read(SoftI2CDevice_t *dev)
{
    return bsp_gpio_pin_read(dev->sda_port, dev->sda_pin);
}

static void s_enable_gpio_clock(GPIO_TypeDef *port)
{
    if (port == GPIOA) {
        RCC->APB2ENR |= (1 << 2);
    } else if (port == GPIOB) {
        RCC->APB2ENR |= (1 << 3);
    } else if (port == GPIOC) {
        RCC->APB2ENR |= (1 << 4);
    } else if (port == GPIOD) {
        RCC->APB2ENR |= (1 << 5);
    }
}

int8_t soft_i2c_device_init(SoftI2CDevice_t *dev)
{
    if (dev == NULL) {
        return SOFT_I2C_ERR_NULL_PARAM;
    }
    
    if (dev->is_initialized) {
        return SOFT_I2C_ERR_OK;
    }
    
    s_enable_gpio_clock(dev->scl_port);
    if (dev->sda_port != dev->scl_port) {
        s_enable_gpio_clock(dev->sda_port);
    }
    
    bsp_gpio_init(dev->scl_port, dev->scl_pin,
                  BSP_GPIO_MODE_OUT, BSP_GPIO_OTYPE_OD,
                  BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
    
    bsp_gpio_init(dev->sda_port, dev->sda_pin,
                  BSP_GPIO_MODE_OUT, BSP_GPIO_OTYPE_OD,
                  BSP_GPIO_SPEED_HIGH, BSP_GPIO_PUPD_PU);
    
    s_scl_high(dev);
    s_sda_high(dev);
    
    dev->tx_count = 0;
    dev->rx_count = 0;
    dev->error_count = 0;
    dev->is_busy = false;
    
#if SOFT_I2C_USE_RTOS
    if (dev->mutex == NULL) {
        dev->mutex = xSemaphoreCreateMutex();
        if (dev->mutex == NULL) {
            return SOFT_I2C_ERR_NULL_PARAM;
        }
    }
#endif
    
    dev->is_initialized = true;
    
    return SOFT_I2C_ERR_OK;
}

int8_t soft_i2c_device_deinit(SoftI2CDevice_t *dev)
{
    if (dev == NULL) {
        return SOFT_I2C_ERR_NULL_PARAM;
    }
    
    dev->is_initialized = false;
    
#if SOFT_I2C_USE_RTOS
    if (dev->mutex != NULL) {
        vSemaphoreDelete((SemaphoreHandle_t)dev->mutex);
        dev->mutex = NULL;
    }
#endif
    
    return SOFT_I2C_ERR_OK;
}

void soft_i2c_start(SoftI2CDevice_t *dev)
{
    if (dev == NULL || !dev->is_initialized) return;
    
    s_sda_out(dev);
    s_sda_high(dev);
    s_scl_high(dev);
    s_soft_i2c_delay(dev);
    s_sda_low(dev);
    s_soft_i2c_delay(dev);
    s_scl_low(dev);
}

void soft_i2c_stop(SoftI2CDevice_t *dev)
{
    if (dev == NULL || !dev->is_initialized) return;
    
    s_sda_out(dev);
    s_scl_low(dev);
    s_sda_low(dev);
    s_soft_i2c_delay(dev);
    s_scl_high(dev);
    s_soft_i2c_delay(dev);
    s_sda_high(dev);
    s_soft_i2c_delay(dev);
}

void soft_i2c_send_byte(SoftI2CDevice_t *dev, uint8_t data)
{
    uint8_t i;
    
    if (dev == NULL || !dev->is_initialized) return;
    
    s_sda_out(dev);
    s_scl_low(dev);
    
    for (i = 0; i < 8; i++) {
        if (data & 0x80) {
            s_sda_high(dev);
        } else {
            s_sda_low(dev);
        }
        
        data <<= 1;
        s_soft_i2c_delay(dev);
        s_scl_high(dev);
        s_soft_i2c_delay(dev);
        s_scl_low(dev);
        s_soft_i2c_delay(dev);
    }
    
    dev->tx_count++;
}

uint8_t soft_i2c_recv_byte(SoftI2CDevice_t *dev)
{
    uint8_t i;
    uint8_t data = 0;
    
    if (dev == NULL || !dev->is_initialized) return 0xFF;
    
    s_sda_in(dev);
    
    for (i = 0; i < 8; i++) {
        data <<= 1;
        s_scl_low(dev);
        s_soft_i2c_delay(dev);
        s_scl_high(dev);
        s_soft_i2c_delay(dev);
        
        if (s_sda_read(dev)) {
            data |= 0x01;
        } else {
            data &= 0xFE;
        }
    }
    
    dev->rx_count++;
    return data;
}

void soft_i2c_ack(SoftI2CDevice_t *dev)
{
    if (dev == NULL || !dev->is_initialized) return;
    
    s_scl_low(dev);
    s_sda_out(dev);
    s_sda_low(dev);
    s_soft_i2c_delay(dev);
    s_scl_high(dev);
    s_soft_i2c_delay(dev);
    s_scl_low(dev);
}

void soft_i2c_nack(SoftI2CDevice_t *dev)
{
    if (dev == NULL || !dev->is_initialized) return;
    
    s_scl_low(dev);
    s_sda_out(dev);
    s_sda_high(dev);
    s_soft_i2c_delay(dev);
    s_scl_high(dev);
    s_soft_i2c_delay(dev);
    s_scl_low(dev);
}

uint8_t soft_i2c_wait_ack(SoftI2CDevice_t *dev)
{
    uint16_t wait = 0;
    
    if (dev == NULL || !dev->is_initialized) return 1;
    
    s_scl_low(dev);
    s_sda_in(dev);
    s_sda_high(dev);
    s_soft_i2c_delay(dev);
    s_scl_high(dev);
    s_soft_i2c_delay(dev);
    
    while (s_sda_read(dev)) {
        wait++;
        if (wait > 250) {
            s_scl_low(dev);
            
            dev->error_count++;
            if (dev->on_error != NULL) {
                dev->on_error(SOFT_I2C_ERR_NACK, dev->device_name);
            }
            
            return 1;
        }
    }
    
    s_scl_low(dev);
    return 0;
}

int8_t soft_i2c_write(SoftI2CDevice_t *dev, const uint8_t *data, uint16_t length, bool send_stop)
{
    uint16_t i;
    
    if (dev == NULL || data == NULL) {
        return SOFT_I2C_ERR_NULL_PARAM;
    }
    
    if (!dev->is_initialized) {
        return SOFT_I2C_ERR_NOT_INIT;
    }
    
#if SOFT_I2C_USE_RTOS
    if (dev->mutex != NULL) {
        if (xSemaphoreTake((SemaphoreHandle_t)dev->mutex,
                           pdMS_TO_TICKS(dev->mutex_timeout_ms)) != pdTRUE) {
            return SOFT_I2C_ERR_MUTEX_TIMEOUT;
        }
    }
#endif
    
    if (dev->is_busy) {
#if SOFT_I2C_USE_RTOS
        if (dev->mutex != NULL) {
            xSemaphoreGive((SemaphoreHandle_t)dev->mutex);
        }
#endif
        return SOFT_I2C_ERR_BUSY;
    }
    
    dev->is_busy = true;
    
    soft_i2c_start(dev);
    
    soft_i2c_send_byte(dev, (dev->slave_addr << 1) | 0x00);
    
    if (soft_i2c_wait_ack(dev) != 0) {
        soft_i2c_stop(dev);
        dev->is_busy = false;
#if SOFT_I2C_USE_RTOS
        if (dev->mutex != NULL) {
            xSemaphoreGive((SemaphoreHandle_t)dev->mutex);
        }
#endif
        return SOFT_I2C_ERR_NACK;
    }
    
    for (i = 0; i < length; i++) {
        soft_i2c_send_byte(dev, data[i]);
        
        if (soft_i2c_wait_ack(dev) != 0) {
            soft_i2c_stop(dev);
            dev->is_busy = false;
#if SOFT_I2C_USE_RTOS
            if (dev->mutex != NULL) {
                xSemaphoreGive((SemaphoreHandle_t)dev->mutex);
            }
#endif
            return SOFT_I2C_ERR_NACK;
        }
    }
    
    if (send_stop) {
        soft_i2c_stop(dev);
    }
    
    dev->is_busy = false;
    
    if (dev->on_tx_complete != NULL) {
        dev->on_tx_complete(dev->user_data);
    }
    
#if SOFT_I2C_USE_RTOS
    if (dev->mutex != NULL) {
        xSemaphoreGive((SemaphoreHandle_t)dev->mutex);
    }
#endif
    
    return SOFT_I2C_ERR_OK;
}

int8_t soft_i2c_read(SoftI2CDevice_t *dev, uint8_t *buffer, uint16_t length)
{
    uint16_t i;
    
    if (dev == NULL || buffer == NULL) {
        return SOFT_I2C_ERR_NULL_PARAM;
    }
    
    if (!dev->is_initialized) {
        return SOFT_I2C_ERR_NOT_INIT;
    }
    
#if SOFT_I2C_USE_RTOS
    if (dev->mutex != NULL) {
        if (xSemaphoreTake((SemaphoreHandle_t)dev->mutex,
                           pdMS_TO_TICKS(dev->mutex_timeout_ms)) != pdTRUE) {
            return SOFT_I2C_ERR_MUTEX_TIMEOUT;
        }
    }
#endif
    
    if (dev->is_busy) {
#if SOFT_I2C_USE_RTOS
        if (dev->mutex != NULL) {
            xSemaphoreGive((SemaphoreHandle_t)dev->mutex);
        }
#endif
        return SOFT_I2C_ERR_BUSY;
    }
    
    dev->is_busy = true;
    
    soft_i2c_start(dev);
    
    soft_i2c_send_byte(dev, (dev->slave_addr << 1) | 0x01);
    
    if (soft_i2c_wait_ack(dev) != 0) {
        soft_i2c_stop(dev);
        dev->is_busy = false;
#if SOFT_I2C_USE_RTOS
        if (dev->mutex != NULL) {
            xSemaphoreGive((SemaphoreHandle_t)dev->mutex);
        }
#endif
        return SOFT_I2C_ERR_NACK;
    }
    
    for (i = 0; i < length; i++) {
        buffer[i] = soft_i2c_recv_byte(dev);
        
        if (i < length - 1) {
            soft_i2c_ack(dev);
        } else {
            soft_i2c_nack(dev);
        }
    }
    
    soft_i2c_stop(dev);
    
    dev->is_busy = false;
    
    if (dev->on_rx_complete != NULL) {
        dev->on_rx_complete(dev->user_data);
    }
    
#if SOFT_I2C_USE_RTOS
    if (dev->mutex != NULL) {
        xSemaphoreGive((SemaphoreHandle_t)dev->mutex);
    }
#endif
    
    return SOFT_I2C_ERR_OK;
}

bool soft_i2c_is_ready(SoftI2CDevice_t *dev)
{
    if (dev == NULL) {
        return false;
    }
    
    return (dev->is_initialized && !dev->is_busy);
}

uint32_t soft_i2c_get_tx_count(SoftI2CDevice_t *dev)
{
    if (dev == NULL) return 0;
    return dev->tx_count;
}

uint32_t soft_i2c_get_rx_count(SoftI2CDevice_t *dev)
{
    if (dev == NULL) return 0;
    return dev->rx_count;
}

uint32_t soft_i2c_get_error_count(SoftI2CDevice_t *dev)
{
    if (dev == NULL) return 0;
    return dev->error_count;
}

void soft_i2c_reset_stats(SoftI2CDevice_t *dev)
{
    if (dev == NULL) return;
    
    dev->tx_count = 0;
    dev->rx_count = 0;
    dev->error_count = 0;
}