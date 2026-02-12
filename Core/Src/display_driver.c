#include <stdint.h>
#include "app_messages.h"
#include "app_thresholds.h"
#include "display_driver.h"

DisplayMsg createDisplayMsg(uint32_t latest, uint32_t ledCmd,
		                   ThresholdState state, uint32_t mode)
{
	DisplayMsg msg = {
			.latest = latest,
			.ledCmd = ledCmd,
			.state = state,
			.mode = (uint32_t)mode
	};

	return msg;
}
