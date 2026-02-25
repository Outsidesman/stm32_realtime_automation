#include <stdio.h>
#include "app_display.h"
#include "app_modes.h"
#include "app_thresholds.h"
#include "app_log.h"
#include "i2c.h"
#include "main.h"
#include "cmsis_os2.h"
#include "ssd1306.h"

// I2C1 mutex is created in freertos.c
extern osMutexId_t I2C1MutexHandle;

void AppDisplay_ProbeOledI2C(void)
{
    HAL_StatusTypeDef st3c, st3d;

    osMutexAcquire(I2C1MutexHandle, osWaitForever);

    st3c = HAL_I2C_IsDeviceReady(&hi2c1, SSD1306_I2C_ADDR_A, 2, 100);
    st3d = HAL_I2C_IsDeviceReady(&hi2c1, SSD1306_I2C_ADDR_B, 2, 100);

    osMutexRelease(I2C1MutexHandle);

    if (st3c && st3d) {
        log_printf("I2C ERROR.\r\n");
        log_printf("I2C probe: I2C_A=%d  I2C_B=%d\r\n", (int)st3c, (int)st3d);
    }
}

void AppDisplay_RenderDashboard(const DisplayMsg *m)
{
    if (m == NULL) {
        return;
    }

    // Clear screen
    SSD1306_Fill(0);
    SSD1306_SetCursor(0, 0);
    SSD1306_WriteString("Sensor Dashboard", &Font_5x7, 1);

    // MODE line
    SSD1306_SetCursor(0, 16);
    const char *modeStr = MODE_STRING[(uint8_t)m->mode];
    SSD1306_WriteString(modeStr, &Font_5x7, 1);

    // STATE line
    SSD1306_SetCursor(0, 32);
    SSD1306_WriteString("STATE: ", &Font_5x7, 1);
    SSD1306_SetCursor(42, 32);
    const char *stateStr = STATE_STRING[(uint8_t)m->state];
    SSD1306_WriteString(stateStr, &Font_5x7, 1);

    // Latest value line (mode-dependent formatting)
    char line[32];
    SSD1306_SetCursor(0, 48);

    AppMode mode = (AppMode)m->mode;

    switch (mode)
    {
        case MODE_POTENTIOMETER:
            // Show raw ADC counts
            snprintf(line, sizeof(line), "%lu", (unsigned long)m->latest);
            break;

        case MODE_TEMPERATURE:
        {
            // latest = temp_c * 100
            int32_t v100  = (int32_t)m->latest;
            int32_t v_int = v100 / 100;
            int32_t v_frac = v100 >= 0 ? (v100 % 100) : -(v100 % 100);

            // e.g. "23.45 C"
            snprintf(line, sizeof(line), "%ld.%02ld C",
                     (long)v_int, (long)v_frac);
            break;
        }

        case MODE_R_HUMIDITY:
        {
            // latest = rh_pct * 100
            int32_t v100  = (int32_t)m->latest;
            int32_t v_int = v100 / 100;
            int32_t v_frac = v100 >= 0 ? (v100 % 100) : -(v100 % 100);

            snprintf(line, sizeof(line), "%ld.%02ld %%",
                     (long)v_int, (long)v_frac);
            break;
        }

        default:
            snprintf(line, sizeof(line), "%lu", (unsigned long)m->latest);
            break;
    }

    SSD1306_WriteString(line, &Font_5x7, 1);

    // Push to OLED with I2C mutex protection
    osMutexAcquire(I2C1MutexHandle, osWaitForever);
    SSD1306_UpdateScreen();
    osMutexRelease(I2C1MutexHandle);
}

