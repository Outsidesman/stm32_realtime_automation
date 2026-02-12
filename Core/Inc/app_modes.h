#pragma once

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
