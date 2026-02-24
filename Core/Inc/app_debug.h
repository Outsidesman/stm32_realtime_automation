#pragma once

#include <stdint.h>
#include "sensor_aht2x.h"

#ifdef __cplusplus
extern "C" {
#endif

// Log Potentiometer reading to UART.
void tickDebug(uint32_t tickCount, uint32_t latest);

// Log AHT2x reading (or 'invalid') to UART.
void AppDebug_LogAht2xReading(const Aht2xReading *r);


#ifdef __cplusplus
}
#endif
