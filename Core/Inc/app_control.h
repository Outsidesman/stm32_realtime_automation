#pragma once

#include <stdint.h>
#include "app_messages.h"   	  // SELMsg
#include "app_modes.h"      	  // AppMode
#include "app_thresholds.h" 	  // ThresholdState
#include "sensor_aht2x.h"   	  // Aht2xContext, Aht2xReading
#include "sensor_potentiometer.h" // PotContext
#include "sel.h"            	  // SRC_* enums, EVENT_* enums
#include "app_flags.h"

#ifdef __cplusplus
extern "C" {
#endif

// Handle a mode-button event: advance app mode and emit one SEL entry.
void Control_HandleModeFlag(uint32_t *pSELSeqNum,
                            SELMsg *SELm,
                            AppMode *pMode);

// Handle a control-loop tick: update sensors, evaluate state changes, enqueue SELs.
void Control_HandleTickFlag(AppMode mode,
                            uint32_t latestADCReading,
                            PotContext *pot,
                            Aht2xContext *aht,
                            Aht2xReading *latestAht,
                            uint32_t *pSELSeqNum,
                            SELMsg *SELm);

// Populate a SELMsg with full event details and push it to the SEL queue.
void Control_EnqueueSEL(SELMsg *SELm,
                        uint32_t *pSELSeqNum,
                        uint32_t raw,
                        uint8_t source,
                        uint8_t type,
                        uint8_t old_state,
                        uint8_t new_state,
                        AppMode mode);

// Convenience wrapper for emitting a state-change SEL (old→new threshold band).
void Control_EnqueueStateChangeSEL(SELMsg *SELm,
                                   uint32_t *pSELSeqNum,
                                   uint32_t raw,
                                   ThresholdState old_state,
                                   ThresholdState new_state,
                                   uint8_t source,
                                   AppMode mode);

#ifdef __cplusplus
}
#endif
