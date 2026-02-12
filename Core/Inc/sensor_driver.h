#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Decide whether the LED should be lit
unsigned int computeLED(uint32_t latestADCReading);


#ifdef __cplusplus
}
#endif
