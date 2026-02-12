#include <stdint.h>
#include <stdio.h>
#include "stm32l4xx_hal.h"
#include "app_debug.h"
#include "app_log.h"

void tickDebug(uint32_t tickCount, uint32_t latest) {
	if ((tickCount % 50) == 0)
	{
		char msg[96];
		uint32_t ms = HAL_GetTick();
		snprintf(msg, sizeof(msg),
				"t=%lu ms \t latest=%lu \t ledCmd=%lu\r\n",
				(unsigned long)ms,
				(unsigned long)latest,
				(unsigned long)((latest >= 2048) ? 1u : 0u));
		log_print(msg);
	}
}

