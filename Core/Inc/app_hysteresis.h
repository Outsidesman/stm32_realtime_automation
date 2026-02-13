#pragma once

#include <stdint.h>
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

// Determine whether this reading invokes a state change
ThresholdState hyst_update_state(ThresholdState prev_stable_state, uint32_t min_raw,
		                         uint32_t max_raw, uint32_t raw_value, uint8_t hyst_pct);

// Determine the ThresholdState of a reading
ThresholdState threshold_raw_to_state(uint32_t raw, uint32_t min_raw, uint32_t max_raw);


#ifdef __cplusplus
}
#endif
