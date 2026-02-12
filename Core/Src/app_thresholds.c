#include <stdint.h>
#include "app_thresholds.h"

// 0-4096 to 0-6 evenly
ThresholdState threshold_adc_value(uint32_t val){
	if (val > 4095) val = 4095;

	uint32_t state = (val * 7) / 4096;

	return (ThresholdState)state;
}
