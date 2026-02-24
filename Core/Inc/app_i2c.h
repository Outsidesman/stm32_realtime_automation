#pragma once

#include "stm32l4xx_hal.h"  // for I2C_HandleTypeDef
#include "app_control.h"
#include "app_i2c.h"
#include "app_debug.h"

#ifdef __cplusplus
extern "C" {
#endif

// Initialize the I2C1 mutex used to protect I2C transactions.
void I2C1Mutex_Init(void);


// Scan the I2C bus for 7-bit devices and log any addresses found.
void i2c_scan(I2C_HandleTypeDef *hi2c);

// If I2C1 is stuck BUSY, deinit/re-init it and log the result.
void i2c1_recover_if_busy(void);

#ifdef __cplusplus
}
#endif
