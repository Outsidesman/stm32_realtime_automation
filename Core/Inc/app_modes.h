#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	  MODE_POTENTIOMETER = 0,
	  MODE_THERMISTOR,
	  MODE_PHOTORESISTOR,
	  MODE_COUNT
} AppMode;

static const char * const MODE_STRING [MODE_COUNT] = {
		"POTENTIOMETER",
		"THERMISTOR",
		"PHOTORESISTOR"
};

#ifdef __cplusplus
}
#endif
