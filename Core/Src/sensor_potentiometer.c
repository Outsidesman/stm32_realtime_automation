#include "sensor_potentiometer.h"
#include "display_driver.h"
#include "app_hysteresis.h"

#include "main.h"			// HAL_GetTick()
#include "sensor_driver.h"	// computeLED()

PotContext default_pot_ctx_values(void) {
	PotContext c;
	c.prev_state      = (ThresholdState)0;
	c.prev_ADCReading = 0u;
	return c;
}

void Pot_Init(PotContext *ctx) {
	if (!ctx) return;
	*ctx = default_pot_ctx_values();
}

PotOutputs Pot_ProcessTick(PotContext *context, uint32_t latestADCReading, AppMode mode) {
	PotOutputs out = {0};

	// Compute LED command
	out.ledCmd = computeLED(latestADCReading);

	// Compute Threshold State
	ThresholdState currentState;

	// Do not attempt to dereference context if it is null!
	if (context == NULL) {
		currentState = threshold_raw_to_state(latestADCReading, ADC_MIN_RAW, ADC_MAX_RAW);
	}

	else
	{
		currentState = hyst_update_state(
		    context->prev_state,
		    ADC_MIN_RAW, ADC_MAX_RAW,
		    latestADCReading,
		    HYST_PCT);
	}

	// Build display message
	out.display = createDisplayMsg(latestADCReading, out.ledCmd, currentState, mode);

	// Set SEL event flags
	uint8_t newEventFlags = 0u;
	if (context) {
		if(currentState != context->prev_state) {
			newEventFlags |= EVENT_STATE_CHANGE;
		}
		// Adding a new SEL event every time the sensor reading
		// changes is too much for now.
		//if(latestADCReading != context->prev_ADCReading) {
		//	newEventFlags |= EVENT_SENSOR_CHANGE;
		//}
	}

	// If there is a new event, build SEL message
	if (context && newEventFlags) {
		out.hasSEL = true;

		out.SEL.ts_ms     = HAL_GetTick();
		out.SEL.raw       = latestADCReading;
		out.SEL.source    = (uint8_t)SRC_POT;
		out.SEL.type      = (uint8_t)newEventFlags;
		out.SEL.old_state = (uint8_t)context->prev_state;
		out.SEL.new_state = (uint8_t)currentState;
		out.SEL.mode      = (uint8_t)mode;

		// Update previous
		context->prev_state        = currentState;
		context->prev_ADCReading   = latestADCReading;
	}
	else if (context) {
		// Still update previous
		// If we only want "changes" to advance previous values, comment these out
		context->prev_state      = currentState;
		context->prev_ADCReading = latestADCReading;
	}

	return out;
}
