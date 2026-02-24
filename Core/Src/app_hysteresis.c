#include <stdint.h>
#include "app_hysteresis.h"

ThresholdState threshold_raw_to_state(uint32_t raw, uint32_t min_raw, uint32_t max_raw)
{
  	uint32_t scaled = THRESH_SCALED(raw, min_raw, max_raw);
  	return (ThresholdState)(scaled + 1u);
}

ThresholdState threshold_float_to_state(float raw, float min_raw, float max_raw) {
	uint32_t scaled = THRESH_SCALED(raw, min_raw, max_raw);
	return (ThresholdState)(scaled + 1u);
}


ThresholdState adc_update_state_with_hysteresis(ThresholdState prev_stable_state,
                                 uint32_t min_raw,
                                 uint32_t max_raw,
                                 uint32_t raw_value,
                                 uint8_t  hyst_pct)
{
    // Clamp raw into range
    if (raw_value < min_raw) raw_value = min_raw;
    if (raw_value > max_raw) raw_value = max_raw;

    // If not initialized yet, accept the current mapped state
    if (prev_stable_state == STATE_NONE)
    {
        return threshold_raw_to_state(raw_value, min_raw, max_raw);
    }

    // The span of values the sensor could be read as
    const uint32_t span = THRESH_SPAN(min_raw, max_raw);

    // Calculate steps between thresholds
    const uint32_t step = THRESH_STEP(min_raw, max_raw);

    // Hysteresis in counts (rounded)
    uint32_t hyst_counts = (span * (uint32_t)hyst_pct + PCT_ROUNDING_BIAS) / PCT_DIVISOR;

    // Don’t let hysteresis eat an entire bucket boundary
    if (step > 0u && hyst_counts >= step) {
        hyst_counts = step - 1u;
    }

    // Candidate state with no hysteresis
    ThresholdState candidate = threshold_raw_to_state(raw_value, min_raw, max_raw);

    // If no state change requested, keep stable
    if (candidate == prev_stable_state) {
        return prev_stable_state;
    }

    // Only allow moving one state per update
    if (candidate > prev_stable_state)
    {
        if (prev_stable_state >= STATE_FAIL_HIGH) return prev_stable_state;

        // Boundary between prev and prev+1 is at: min_raw + step*prev
        // (since states are 1..N)
        uint32_t boundary_up = min_raw + step * (uint32_t)prev_stable_state;

        // Need to clear the boundary + hysteresis
        if (raw_value >= (boundary_up + hyst_counts)) {
            return (ThresholdState)((uint32_t)prev_stable_state + 1u);
        }
        return prev_stable_state;
    }
    else
    { // candidate < prev_stable_state
        if (prev_stable_state <= STATE_FAIL_LOW) return prev_stable_state;

        // First raw value that maps to prev is at: min_raw + step*(prev-1)
        uint32_t curr_min = min_raw + step * ((uint32_t)prev_stable_state - 1u);

        // To move down, require raw to go below the boundary
        uint32_t threshold_down;
        if (curr_min == 0u) {
            threshold_down = 0u; // avoid underflow
        }
        else {
            uint32_t base = curr_min - 1u;
            threshold_down = (base > hyst_counts) ? (base - hyst_counts) : 0u;
        }

        if (raw_value <= threshold_down)
        {
            return (ThresholdState)((uint32_t)prev_stable_state - 1u);
        }
        return prev_stable_state;
    }
}
