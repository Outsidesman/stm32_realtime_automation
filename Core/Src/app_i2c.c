#include "app_i2c.h"
#include "app_log.h"
#include "cmsis_os2.h"  // osMutexAcquire / osMutexRelease
#include "main.h"
#include "i2c.h"

extern osMutexId_t I2C1MutexHandle;

void I2C1Mutex_Init(void)
{
    const osMutexAttr_t I2C1Mutex_attributes = {
        .name = "I2C1Mutex"
    };

    I2C1MutexHandle = osMutexNew(&I2C1Mutex_attributes);

    if (I2C1MutexHandle != NULL) {
        log_printf("Created I2C1 mutex.\r\n");
    } else {
        log_printf("Error creating I2C1 mutex\r\n");
    }
}

void i2c_scan(I2C_HandleTypeDef *hi2c)
{
    // Don't run from ISR context
    if (__get_IPSR() != 0) {
        return;
    }

    uint8_t found[128] = {0};

    log_printf("I2C scan start\r\n");

    osMutexAcquire(I2C1MutexHandle, osWaitForever);

    for (uint16_t addr7 = 0x08; addr7 < 0x78; addr7++)
    {
        uint16_t addr8 = (uint16_t)(addr7 << 1);
        if (HAL_I2C_IsDeviceReady(hi2c, addr8, 2, 50) == HAL_OK) {
            found[addr7] = 1;
        }
    }

    osMutexRelease(I2C1MutexHandle);

    for (uint16_t addr7 = 0x08; addr7 < 0x78; addr7++) {
        if (found[addr7]) {
            log_printf("  Found device at 0x%02X (7-bit)\r\n", addr7);
        }
    }

    log_printf("I2C scan end\r\n");
}

void i2c1_recover_if_busy(void)
{
    // BUSY bit is 0x8000 in ISR register
    if (hi2c1.Instance->ISR & 0x00008000u) {
        log_printf("I2C1 BUSY detected, reinitializing...\r\n");

        HAL_I2C_DeInit(&hi2c1);
        MX_I2C1_Init();

        log_printf("I2C1 after reinit ISR=0x%08lX\r\n",
                   (unsigned long)hi2c1.Instance->ISR);
    }
}
