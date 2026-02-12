#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "app_messages.h"
#include "app_thresholds.h"
#include "app_modes.h"
#include "sel.h"

#ifdef __cplusplus
extern "C" {
#endif


// Potentiometer context is the "memory" of previous states that used to live inside
// StartControlTask()
typedef struct {
	ThresholdState prev_state;
	uint32_t	   prev_ADCReading;
} PotContext;

// Outputs for this potentiometer reading
typedef struct {
	uint32_t   ledCmd;
	DisplayMsg display;
	bool 	   hasSEL;
	SELMsg     SEL;
} PotOutputs;

void Pot_Init(PotContext *ctx);

// Call after deciding what the "latest" ADC value is for this tick
PotOutputs Pot_ProcessTick (
	PotContext *ctx,
	uint32_t   latestADCReading,
	AppMode    mode
);


#ifdef __cplusplus
}
#endif
