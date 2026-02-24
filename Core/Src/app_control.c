#include "app_control.h"
#include "cmsis_os2.h"      // for osMessageQueuePut
#include "main.h"           // for SELQueueHandle extern
//#include "queue_handles.h"  // optional: wherever you declare SELQueueHandle, if you have such a header

// Bring in the QueueHandles from freertos.c
extern osMessageQueueId_t SELQueueHandle;
extern osMessageQueueId_t OutputQueueHandle;
extern osMessageQueueId_t DisplayQueueHandle;


// Populate a SELMsg with full event details and push it to the SEL queue.
void Control_EnqueueSEL(SELMsg *SELm,
                        uint32_t *pSELSeqNum,
                        uint32_t raw,
                        uint8_t source,
                        uint8_t type,
                        uint8_t old_state,
                        uint8_t new_state,
                        AppMode mode)
{
    SELm->ts_ms     = HAL_GetTick();
    SELm->seq       = (*pSELSeqNum)++;
    SELm->raw       = raw;
    SELm->source    = source;
    SELm->type      = type;
    SELm->old_state = old_state;
    SELm->new_state = new_state;
    SELm->mode      = (uint32_t)mode;

    osMessageQueuePut(SELQueueHandle, SELm, 0, 0);
}

// Convenience wrapper for emitting a state-change SEL (old→new threshold band).
void Control_EnqueueStateChangeSEL(SELMsg *SELm,
                                   uint32_t *pSELSeqNum,
                                   uint32_t raw,
                                   ThresholdState old_state,
                                   ThresholdState new_state,
                                   uint8_t source,
                                   AppMode mode)
{
    Control_EnqueueSEL(SELm,
                       pSELSeqNum,
                       raw,
                       source,
                       (uint8_t)EVENT_STATE_CHANGE,
                       (uint8_t)old_state,
                       (uint8_t)new_state,
                       mode);
}

// Handle a mode-button event: advance app mode and emit one SEL entry.
void Control_HandleModeFlag(uint32_t *pSELSeqNum,
                            SELMsg *SELm,
                            AppMode *pMode)
{
    *pMode = (AppMode)((*pMode + 1) % MODE_COUNT);

    Control_EnqueueSEL(SELm,
                       pSELSeqNum,
                       0u,
                       (uint8_t)SRC_MODE,
                       (uint8_t)EVENT_MODE_CHANGE,
                       (uint8_t)STATE_NONE,
                       (uint8_t)STATE_NONE,
                       *pMode);
}

// Handle a control-loop tick: update sensors, evaluate state changes, enqueue SELs.
void Control_HandleTickFlag(AppMode mode,
                            uint32_t latestADCReading,
                            PotContext *pot,
                            Aht2xContext *aht,
                            Aht2xReading *latestAht,
                            uint32_t *pSELSeqNum,
                            SELMsg *SELm)
{
    // Potentiometer path
    PotOutputs potOut = Pot_ProcessTick(pot, latestADCReading, mode);

    osMessageQueuePut(OutputQueueHandle, &potOut.ledCmd, 0, 0);
    osMessageQueuePut(DisplayQueueHandle, &potOut.display, 0, 0);

    if (potOut.hasSEL) {
        Control_EnqueueStateChangeSEL(SELm,
                                      pSELSeqNum,
                                      potOut.SEL.raw,
                                      (ThresholdState)potOut.SEL.old_state,
                                      (ThresholdState)potOut.SEL.new_state,
                                      potOut.SEL.source,
                                      mode);
    }

    // AHT2x path
    Aht2xReport ahtRep;
    bool haveAhtRep = false;

    if (latestAht->valid)
    {
        ThresholdState old_temp_state = aht->prev_temp_state;
        ThresholdState old_rh_state   = aht->prev_rh_state;

        ahtRep = Aht2x_ProcessTick(aht, *latestAht, mode);
        haveAhtRep = true;

        if (ahtRep.change_flags & TEMP_STATE_CHANGED) {
            uint32_t raw_temp = (uint32_t)(latestAht->temp_c * 100.0f);

            Control_EnqueueStateChangeSEL(SELm,
                                          pSELSeqNum,
                                          raw_temp,
                                          old_temp_state,
                                          ahtRep.temp_state,
                                          (uint8_t)SRC_AHT_TEMP,
                                          mode);
        }

        if (ahtRep.change_flags & RH_STATE_CHANGED) {
            uint32_t raw_rh = (uint32_t)(latestAht->rh_pct * 100.0f);

            Control_EnqueueStateChangeSEL(SELm,
                                          pSELSeqNum,
                                          raw_rh,
                                          old_rh_state,
                                          ahtRep.rh_state,
                                          (uint8_t)SRC_AHT_HUMID,
                                          mode);
        }
    }

    // Build DisplayMsg based on the currently selected mode
    DisplayMsg disp = potOut.display;  // start with pot defaults
	disp.mode = mode;                  // make sure mode is set correctly

	switch (mode)
	{
		case MODE_POTENTIOMETER:
			// Already correct: potOut.display.latest/state
			// (raw ADC + pot threshold state)
			break;

		case MODE_TEMPERATURE:
			if (haveAhtRep && latestAht->valid) {
				disp.state  = (uint8_t)ahtRep.temp_state;
				disp.latest = (uint32_t)(latestAht->temp_c * 100.0f); // centi-deg C
			} else {
				disp.state  = (uint8_t)STATE_NONE;
				disp.latest = 0u;
			}
			break;

		case MODE_R_HUMIDITY:
			if (haveAhtRep && latestAht->valid) {
				disp.state  = (uint8_t)ahtRep.rh_state;
				disp.latest = (uint32_t)(latestAht->rh_pct * 100.0f); // centi-%RH
			} else {
				disp.state  = (uint8_t)STATE_NONE;
				disp.latest = 0u;
			}
			break;

		default:
			// Fallback: show nothing meaningful
			disp.state  = (uint8_t)STATE_NONE;
			disp.latest = 0u;
			break;
	}

	// Send the *mode-selected* display message to DisplayTask
	osMessageQueuePut(DisplayQueueHandle, &disp, 0, 0);

}
