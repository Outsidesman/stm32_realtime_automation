#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


// ControlTask event flags (thread flags signaled to ControlTask)
#define CTRLFLAG_TICK   	(1u << 0)	// Periodic control loop tick (TIM2 ISR)
#define CTRLFLAG_MODE   	(1u << 1)	// External mode-change request (button EXTI)

// Potentiometer Flags
#define POT_STATE_CHANGED	(1u << 2)	// Potentiometer state crossed a threshold

// AHT2X Flags
#define TEMP_STATE_CHANGED	(1u << 3)	// Temperature state changed
#define RH_STATE_CHANGED	(1u << 4)	// Humidity state changed

#ifdef __cplusplus
}
#endif
