#include <stdint.h>
#include "sensor_driver.h"

// Decide whether the LED should be lit
unsigned int computeLED(uint32_t latestADCReading) {
	return (latestADCReading >= 2048u) ? 1u : 0u;
}
