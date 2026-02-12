#pragma once

#include "app_thresholds.h"
#include "app_modes.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	uint32_t latest;
	uint32_t ledCmd;
	ThresholdState state;
	AppMode mode;
} DisplayMsg;

#ifdef __cplusplus
}
#endif
