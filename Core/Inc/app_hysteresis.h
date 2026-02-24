#pragma once

#include <stdint.h>
#include <float.h>
#include "app_thresholds.h"

#ifdef __cplusplus
extern "C" {
#endif

// Hysteresis settings for all sensors
// New raw must be at least 2% of full span lesser/greater than
// the min/max raw value that qualifies the new state
#define HYST_PCT          2u
#define PCT_DIVISOR       100u
#define PCT_ROUNDING_BIAS (PCT_DIVISOR / 2u)

// ADC hysteresis values
#define ADC_MIN_RAW 0u
#define ADC_MAX_RAW 4095u
#define ADC_SPAN    (ADC_MAX_RAW - ADC_MIN_RAW + 1u)

// Float hysteresis values
#define AHT2X_MIN_RAW 0u
#define AHT2X_MAX_RAW FLT_MAX
#define AHT2X_SPAN    (AHT2X_MAX_RAW - AHT2X_MIN_RAW + 1u)

// Determine whether this reading invokes a state change
ThresholdState adc_update_state_with_hysteresis(ThresholdState prev_stable_state, uint32_t min_raw,
		                         uint32_t max_raw, uint32_t raw_value, uint8_t hyst_pct);

// Determine the ThresholdState of an ADC reading
ThresholdState threshold_raw_to_state(uint32_t raw, uint32_t min_raw, uint32_t max_raw);

// Determine the ThresholdState of an Aht2x float value
ThresholdState threshold_float_to_state(float raw, float min_raw, float max_raw);


#ifdef __cplusplus
}
#endif
