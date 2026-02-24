#include <stddef.h>
#include "sensor_aht2x.h"
#include "i2c.h"
#include "main.h"
#include "cmsis_os2.h"
#include <string.h>
#include "app_log.h"
#include "app_flags.h"




#define AHT2X_ADDR_7BIT   (0x38u)
#define AHT2X_ADDR_8BIT   (AHT2X_ADDR_7BIT << 1)

#define AHT2X_CMD_INIT    (0xBEu)
#define AHT2X_CMD_TRIGGER (0xACu)

// Timing
#define AHT2X_MEAS_DELAY_MS  80u   // wait after trigger for measurement


/* ============================================================
 * Private helpers (module-internal)
 * ============================================================ */

/**
 * Map a value into a ThresholdState using explicit engineering-unit boundaries.
 *
 * Threshold ordering (low -> high):
 * FAIL_LOW, ALARM_LOW, WARN_LOW, NORMAL, WARN_HIGH, ALARM_HIGH, FAIL_HIGH
 */
static ThresholdState aht2x_candidate_state_local(
    float value,
    float fail_low,
    float alarm_low,
    float warn_low,
    float warn_high,
    float alarm_high,
    float fail_high)
{
    if (value <= fail_low)   return STATE_FAIL_LOW;
    if (value <= alarm_low)  return STATE_ALARM_LOW;
    if (value <= warn_low)   return STATE_WARN_LOW;
    if (value <  warn_high)  return STATE_NORMAL;
    if (value <  alarm_high) return STATE_WARN_HIGH;
    if (value <  fail_high)  return STATE_ALARM_HIGH;
    return STATE_FAIL_HIGH;
}

/**
 * Generic engineering-units hysteresis update.
 *
 * - Moves at most one state per call.
 * - Applies hysteresis at the boundary between prev and prev±1.
 *
 * Notes:
 * - prev == STATE_NONE means "uninitialized" -> accept candidate immediately.
 * - hyst is in the same units as value (°C or %RH).
 */
static ThresholdState aht2x_update_state_with_hysteresis_local(
    ThresholdState prev,
    float value,
    float hyst,
    float fail_low,
    float alarm_low,
    float warn_low,
    float warn_high,
    float alarm_high,
    float fail_high)
{
    if (hyst < 0.0f) hyst = 0.0f;

    ThresholdState candidate = aht2x_candidate_state_local(
        value, fail_low, alarm_low, warn_low, warn_high, alarm_high, fail_high
    );

    if (prev == STATE_NONE) {
        return candidate;
    }

    if (candidate == prev) {
        return prev;
    }

    // Move up (toward higher enum value) by at most one state
    if (candidate > prev)
    {
        if (prev >= STATE_FAIL_HIGH) return prev;

        float boundary_up = 0.0f;

        // Boundary between prev and prev+1
        switch (prev)
        {
            case STATE_FAIL_LOW:   boundary_up = fail_low;   break; // -> ALARM_LOW
            case STATE_ALARM_LOW:  boundary_up = alarm_low;  break; // -> WARN_LOW
            case STATE_WARN_LOW:   boundary_up = warn_low;   break; // -> NORMAL
            case STATE_NORMAL:     boundary_up = warn_high;  break; // -> WARN_HIGH
            case STATE_WARN_HIGH:  boundary_up = alarm_high; break; // -> ALARM_HIGH
            case STATE_ALARM_HIGH: boundary_up = fail_high;  break; // -> FAIL_HIGH
            default:               return prev;
        }

        // Require value to clear boundary + hysteresis to move up
        if (value >= (boundary_up + hyst)) {
            return (ThresholdState)((uint32_t)prev + 1u);
        }
        return prev;
    }
    // Move down by at most one state
    else
    {
        if (prev <= STATE_FAIL_LOW) return prev;

        float boundary_down = 0.0f;

        // Boundary between prev-1 and prev (i.e., step down when crossing below)
        switch (prev)
        {
            case STATE_FAIL_HIGH:  boundary_down = fail_high;  break; // -> ALARM_HIGH
            case STATE_ALARM_HIGH: boundary_down = alarm_high; break; // -> WARN_HIGH
            case STATE_WARN_HIGH:  boundary_down = warn_high;  break; // -> NORMAL
            case STATE_NORMAL:     boundary_down = warn_low;   break; // -> WARN_LOW
            case STATE_WARN_LOW:   boundary_down = alarm_low;  break; // -> ALARM_LOW
            case STATE_ALARM_LOW:  boundary_down = fail_low;   break; // -> FAIL_LOW
            default:               return prev;
        }

        // Require value to clear boundary - hysteresis to move down
        if (value <= (boundary_down - hyst)) {
            return (ThresholdState)((uint32_t)prev - 1u);
        }
        return prev;
    }
}


ThresholdState aht2x_temp_update_state(ThresholdState prev, float temp_c)
{
    return aht2x_update_state_with_hysteresis_local(
        prev,
        temp_c,
        AHT2X_TEMP_HYST_C,
        AHT2X_TEMP_FAIL_LOW_C,
        AHT2X_TEMP_ALARM_LOW_C,
        AHT2X_TEMP_WARN_LOW_C,
        AHT2X_TEMP_WARN_HIGH_C,
        AHT2X_TEMP_ALARM_HIGH_C,
        AHT2X_TEMP_FAIL_HIGH_C
    );
}

ThresholdState aht2x_rh_update_state(ThresholdState prev, float rh_pct)
{
    return aht2x_update_state_with_hysteresis_local(
        prev,
        rh_pct,
        AHT2X_RH_HYST_PCT,
        AHT2X_RH_FAIL_LOW_PCT,
        AHT2X_RH_ALARM_LOW_PCT,
        AHT2X_RH_WARN_LOW_PCT,
        AHT2X_RH_WARN_HIGH_PCT,
        AHT2X_RH_ALARM_HIGH_PCT,
        AHT2X_RH_FAIL_HIGH_PCT
    );
}

void Aht2x_Init(Aht2xContext *ctx)
{
    if (ctx == NULL) return;

    ctx->prev_temp_state = STATE_NONE;
    ctx->prev_rh_state   = STATE_NONE;

    ctx->prev_reading.temp_c = 0.0f;
    ctx->prev_reading.rh_pct = 0.0f;
    ctx->prev_reading.valid  = false;
}

Aht2xReport Aht2x_ProcessTick(Aht2xContext *ctx, Aht2xReading latest, AppMode mode)
{
    Aht2xReport r;
    r.latest       = latest;
    r.temp_state   = (ctx != NULL) ? ctx->prev_temp_state : STATE_NONE;
    r.rh_state     = (ctx != NULL) ? ctx->prev_rh_state   : STATE_NONE;
    r.change_flags = 0u;

    if (ctx == NULL) {
        // Cannot update context: just report "no change"
        return r;
    }

    // Track valid flag transition independently
    if (latest.valid != ctx->prev_reading.valid) {
        r.change_flags |= AHT2X_READING_VALID_CHANGED;
    }

    // If invalid reading, do not update stable states (Direction A policy)
    // You can change this to force STATE_NONE if you prefer.
    if (!latest.valid)
    {
        ctx->prev_reading = latest;
        return r;
    }

    // Compute stable states with engineering-units hysteresis
    r.temp_state = aht2x_temp_update_state(ctx->prev_temp_state, latest.temp_c);
    r.rh_state   = aht2x_rh_update_state  (ctx->prev_rh_state,   latest.rh_pct);

    if (r.temp_state != ctx->prev_temp_state) {
        r.change_flags |= TEMP_STATE_CHANGED;
    }
    if (r.rh_state != ctx->prev_rh_state) {
        r.change_flags |= RH_STATE_CHANGED;
    }

    // Update context
    ctx->prev_temp_state = r.temp_state;
    ctx->prev_rh_state   = r.rh_state;
    ctx->prev_reading    = latest;

    return r;
}

HAL_StatusTypeDef AHT2x_Init_LowLevel(void)
{
    HAL_StatusTypeDef st;

    // Initialization / calibration command: 0xBE, 0x08, 0x00
    uint8_t cmd[3] = { AHT2X_CMD_INIT, 0x08u, 0x00u };

    if (osMutexAcquire(I2C1MutexHandle, osWaitForever) != osOK) {
        log_printf("AHT2x: failed to acquire I2C mutex in init\r\n");
        return HAL_ERROR;
    }

    st = HAL_I2C_Master_Transmit(&hi2c1,
                                 AHT2X_ADDR_8BIT,
                                 cmd,
                                 sizeof(cmd),
                                 100);

    osMutexRelease(I2C1MutexHandle);

    if (st != HAL_OK) {
        log_printf("AHT2x init TX failed st=%d err=0x%08lX\r\n",
                   (int)st,
                   (unsigned long)HAL_I2C_GetError(&hi2c1));
    } else {
        //log_printf("AHT2x init TX OK\r\n");
    }

    // Give sensor a bit of time to settle
    osDelay(50);

    return st;
}

HAL_StatusTypeDef AHT2x_ReadMeasurement(Aht2xReading *out)
{
    if (!out) return HAL_ERROR;

    HAL_StatusTypeDef st;

    uint8_t trig[3] = { AHT2X_CMD_TRIGGER, 0x33u, 0x00u };
    uint8_t buf[6]  = {0};

    // Send trigger command
    if (osMutexAcquire(I2C1MutexHandle, osWaitForever) != osOK) {
        log_printf("AHT2x: failed to acquire I2C mutex for trigger\r\n");
        return HAL_ERROR;
    }

    st = HAL_I2C_Master_Transmit(&hi2c1,
                                 AHT2X_ADDR_8BIT,
                                 trig,
                                 sizeof(trig),
                                 100);
    osMutexRelease(I2C1MutexHandle);

    if (st != HAL_OK) {
        log_printf("AHT2x trigger TX failed st=%d err=0x%08lX\r\n",
                   (int)st,
                   (unsigned long)HAL_I2C_GetError(&hi2c1));
        out->valid = false;
        return st;
    }

    // Wait for measurement to complete
    osDelay(AHT2X_MEAS_DELAY_MS);

    // Read 6 bytes of status + humidity + temperature
    if (osMutexAcquire(I2C1MutexHandle, osWaitForever) != osOK) {
        log_printf("AHT2x: failed to acquire I2C mutex for read\r\n");
        out->valid = false;
        return HAL_ERROR;
    }

    st = HAL_I2C_Master_Receive(&hi2c1,
                                AHT2X_ADDR_8BIT,
                                buf,
                                sizeof(buf),
                                100);

    osMutexRelease(I2C1MutexHandle);

    if (st != HAL_OK) {
        log_printf("AHT2x RX failed st=%d err=0x%08lX\r\n",
                   (int)st,
                   (unsigned long)HAL_I2C_GetError(&hi2c1));
        out->valid = false;
        return st;
    }

    // buf[0] = status
    // Top 20 bits after buf[0] are humidity; next 20 bits are temperature

    uint32_t raw_hum =
        ((uint32_t)buf[1] << 12) |
        ((uint32_t)buf[2] << 4)  |
        ((uint32_t)buf[3] >> 4);

    uint32_t raw_temp =
        (((uint32_t)buf[3] & 0x0Fu) << 16) |
        ((uint32_t)buf[4] << 8)            |
        ((uint32_t)buf[5]);

    // Convert according to AHT20/21 formula:
    // Humidity = (raw_hum / 2^20) * 100
    // Temp     = (raw_temp / 2^20) * 200 - 50
    const float denom = 1048576.0f; // 2^20

    out->rh_pct = (raw_hum  * 100.0f) / denom;
    out->temp_c = (raw_temp * 200.0f) / denom - 50.0f;
    out->valid  = true;

    return HAL_OK;
}


