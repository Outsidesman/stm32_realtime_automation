#pragma once

#include "app_messages.h"
#include "app_modes.h"
#include "app_thresholds.h"
#include "ssd1306.h"

#ifdef __cplusplus
extern "C" {
#endif

// Probe the OLED's I2C addresses and log any error.
void AppDisplay_ProbeOledI2C(void);

// Render the main sensor dashboard screen from a DisplayMsg.
void AppDisplay_RenderDashboard(const DisplayMsg *m);


#ifdef __cplusplus
}
#endif
