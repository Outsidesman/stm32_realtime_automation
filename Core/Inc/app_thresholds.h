#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// States
typedef enum {
	STATE_NONE = 0,
	STATE_FAIL_LOW,
	STATE_ALARM_LOW,
	STATE_WARN_LOW,
	STATE_NORMAL,
	STATE_WARN_HIGH,
	STATE_ALARM_HIGH,
	STATE_FAIL_HIGH,
	STATE_COUNT
} ThresholdState;

// State strings
static const char * const STATE_STRING [STATE_COUNT] = {
	"NONE",
	"FAIL_LOW",
	"ALARM_LOW",
	"WARN_LOW",
	"NORMAL",
	"WARN_HIGH",
	"ALARM_HIGH",
	"FAIL_HIGH"
};

// Number of real threshold buckets
#define THRESH_BUCKET_COUNT (STATE_COUNT - 1u)

// Compute total span from raw range
#define THRESH_SPAN(min_raw, max_raw) \
	((uint32_t)((max_raw) - (min_raw) + 1u))

// Compute bucket width (step size)
#define THRESH_STEP(min_raw, max_raw) \
	(THRESH_SPAN((min_raw), (max_raw)) / THRESH_BUCKET_COUNT)

// Map raw value to bucket index
#define THRESH_SCALED(raw, min_raw, max_raw) \
	(((uint32_t)((raw) - (min_raw)) * THRESH_BUCKET_COUNT) / \
	 THRESH_SPAN((min_raw), (max_raw)))


#ifdef __cplusplus
}
#endif
