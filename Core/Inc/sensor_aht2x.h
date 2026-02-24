#pragma once

#include <stdint.h>
#include "stm32l4xx_hal.h"
#include <stdbool.h>
#include "app_thresholds.h"
#include "app_modes.h"

#ifdef __cplusplus
extern "C" {
#endif

// Change flags
#define AHT2X_TEMP_STATE_CHANGED     (1u << 0)
#define AHT2X_RH_STATE_CHANGED       (1u << 1)
#define AHT2X_READING_VALID_CHANGED  (1u << 2)


/* ---- Temperature (°C) ---- */
#define AHT2X_TEMP_HYST_C         (0.0f)

#define AHT2X_TEMP_FAIL_LOW_C     (-20.0f)
#define AHT2X_TEMP_ALARM_LOW_C    (0.0f)
#define AHT2X_TEMP_WARN_LOW_C     (18.0f)
#define AHT2X_TEMP_WARN_HIGH_C    (24.0f)
#define AHT2X_TEMP_ALARM_HIGH_C   (35.0f)
#define AHT2X_TEMP_FAIL_HIGH_C    (50.0f)

/* ---- Relative Humidity (%RH) ---- */
#define AHT2X_RH_HYST_PCT         (2.0f)

#define AHT2X_RH_FAIL_LOW_PCT     (5.0f)
#define AHT2X_RH_ALARM_LOW_PCT    (20.0f)
#define AHT2X_RH_WARN_LOW_PCT     (35.0f)
#define AHT2X_RH_WARN_HIGH_PCT    (55.0f)
#define AHT2X_RH_ALARM_HIGH_PCT   (75.0f)
#define AHT2X_RH_FAIL_HIGH_PCT    (90.0f)


// Types
typedef struct {
    float temp_c;
    float rh_pct;
    bool  valid;
} Aht2xReading;

typedef struct {
    ThresholdState prev_temp_state;
    ThresholdState prev_rh_state;
    Aht2xReading   prev_reading;
} Aht2xContext;

typedef struct {
    Aht2xReading   latest;
    ThresholdState temp_state;
    ThresholdState rh_state;
    uint32_t       change_flags;
} Aht2xReport;

/* ============================================================
 * Public API
 * ============================================================ */

void Aht2x_Init(Aht2xContext *ctx);

Aht2xReport Aht2x_ProcessTick(
    Aht2xContext *ctx,
    Aht2xReading  latest,
	AppMode       mode
);

/* Thin wrappers */
ThresholdState aht2x_temp_update_state(ThresholdState prev, float temp_c);
ThresholdState aht2x_rh_update_state(ThresholdState prev, float rh_pct);

HAL_StatusTypeDef AHT2x_Init_LowLevel(void);
HAL_StatusTypeDef AHT2x_ReadMeasurement(Aht2xReading *out);


#ifdef __cplusplus
}
#endif
