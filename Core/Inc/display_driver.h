#pragma once

#include <stdint.h>
#include "app_messages.h"

#ifdef __cplusplus
extern "C" {
#endif

DisplayMsg createDisplayMsg(uint32_t latest, uint32_t ledCmd,
		   ThresholdState state, uint32_t mode);


#ifdef __cplusplus
}
#endif
