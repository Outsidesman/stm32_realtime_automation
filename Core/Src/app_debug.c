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

void AppDebug_LogAht2xReading(const Aht2xReading *r)
{
    if (r == NULL) {
        log_printf("AHT2x: (null reading pointer)\r\n");
        return;
    }

    if (!r->valid) {
        log_printf("AHT2x (from queue): invalid reading\r\n");
        return;
    }

    int32_t t100 = (int32_t)(r->temp_c * 100.0f);
    int32_t h100 = (int32_t)(r->rh_pct * 100.0f);

    int32_t t_int  = t100 / 100;
    int32_t t_frac = t100 >= 0 ? (t100 % 100) : -(t100 % 100);

    int32_t h_int  = h100 / 100;
    int32_t h_frac = h100 >= 0 ? (h100 % 100) : -(h100 % 100);

    log_printf("AHT2x (from queue): T = %ld.%02ld C, RH = %ld.%02ld %%\r\n",
               (long)t_int, (long)t_frac,
               (long)h_int, (long)h_frac);
}
