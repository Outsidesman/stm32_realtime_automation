#pragma once

#include <stdint.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif


#define LOG_MSG_MAX 		 96u
#define LOG_QUEUE_TIMEOUT_MS 0u

typedef struct {
	uint16_t len;
	char text[LOG_MSG_MAX];
} LogMsg;

// Create the mutex for log_f, used when calling vsnprintf()
void app_log_init(void);

// Enqueue a raw string (no formatting
void log_print(const char *s);

// Enqueue a formatted string (printf style)
void log_printf(const char *fmt, ...);

#ifdef __cplusplus
}
#endif
