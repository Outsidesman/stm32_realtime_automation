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
	//"NONE",
	"FAIL_LOW",
	"ALARM_LOW",
	"WARN_LOW",
	"NORMAL",
	"WARN_HIGH",
	"ALARM_HIGH",
	"FAIL_HIGH"
};


ThresholdState threshold_adc_value(uint32_t val);

#ifdef __cplusplus
}
#endif
