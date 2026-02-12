#pragma once

#include "app_thresholds.h"
#include "app_modes.h"

typedef struct {
	uint32_t latest;
	uint32_t ledCmd;
	ThresholdState state;
	AppMode mode;
} DisplayMsg;
