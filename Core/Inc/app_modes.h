#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	  MODE_POTENTIOMETER = 0,
	  MODE_R_HUMIDITY,
	  MODE_TEMPERATURE,
	  MODE_COUNT
} AppMode;

static const char * const MODE_STRING [MODE_COUNT] = {
		"POTENTIOMETER",
		"HUMIDITY",
		"TEMPERATURE"
};

#ifdef __cplusplus
}
#endif
