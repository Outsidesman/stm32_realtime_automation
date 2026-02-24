#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Event Flags
typedef enum {
	EVENT_STATE_CHANGE = (1u << 0),
	EVENT_MODE_CHANGE = (1u << 1),
	EVENT_SENSOR_CHANGE = (1u << 2),
	EVENT_COUNT = 3
} SELEventType;

// Type strings
static const char * const TYPE_STRING [EVENT_COUNT] = {
	"STATE_CHANGE",
	"MODE_CHANGE",
	"SENSOR_CHANGE"
};

// Source enum
typedef enum {
	SRC_MODE,
	SRC_POT,
	SRC_AHT_TEMP,
	SRC_AHT_HUMID,
	SRC_BUTTON,
	SRC_COUNT
} SELSource;

// Source strings
static const char * const SOURCE_STRING [SRC_COUNT] = {
	"MODE_CHANGE",
	"POTENTIOMETER",
	"TEMPERATURE",
	"HUMIDITY",
	"BUTTON",
};

typedef struct {
  uint32_t ts_ms;		// captured time stamp
  uint32_t seq;			// monotonically increasing counter for detecting dropped events
  uint32_t raw;         // numeric reading
  uint8_t  source;      // SELSource
  uint8_t  type;        // SELEventType
  uint8_t  old_state;   // ThresholdState
  uint8_t  new_state;   // ThresholdState
  uint8_t  mode;        // AppMode
  uint8_t  reserved[3]; // pad to 4-byte align
} SELMsg;


// Clear the UART screen and write the SEL header row
void init_SEL_window(void);

// Write a SEL entry to UART
void write_SEL_entry(SELMsg *message);

#ifdef __cplusplus
}
#endif
