#include "app_log.h"

#include "cmsis_os.h"	// osMessageQueuePut, osKernelGetState
#include <string.h>		// strlen, memcpy
#include <stdio.h>		// vsnprintf
#include <stdarg.h>

#include "cmsis_gcc.h"

extern osMessageQueueId_t LogQueueHandle;

static osMutexId_t g_logFmtMutex = NULL;

void app_log_init(void) {
	if (g_logFmtMutex == NULL) {
		const osMutexAttr_t attr = {
				.name = "logFmtMutex"
		};
		g_logFmtMutex = osMutexNew(&attr);
	}
}

// Enqueue a prepared LogMsg (drops if queue full)
static void log_enque_(const LogMsg *m) {
  if (m == NULL) return;

  // If called before the kernel is running, do nothing.
  if (osKernelGetState() != osKernelRunning) {
	  return;
  }

  (void)osMessageQueuePut(LogQueueHandle, m, 0U, LOG_QUEUE_TIMEOUT_MS);
}



void log_print(const char *s){
  if (s == NULL) return;

  LogMsg m = {0};

  // Copy up to LOG_MSG_MAX bytes
  size_t n = strlen(s);
  if (n > LOG_MSG_MAX) n = LOG_MSG_MAX;

  memcpy(m.text, s, n);
  m.len = (uint16_t)n;

  log_enque_(&m);
}

void log_printf(const char *fmt, ...){

  if (__get_IPSR() != 0) {
	  return;
  }

  if (fmt == NULL) return;

  LogMsg m = {0};
  va_list ap;

  // ------------ Lock mutex (if kernel running) -------------
  if (g_logFmtMutex && osKernelGetState() == osKernelRunning) {
	  osMutexAcquire(g_logFmtMutex, osWaitForever);
  }
  // ----------------------------------------------------------

  va_start(ap, fmt);
  int written = vsnprintf(m.text, LOG_MSG_MAX, fmt, ap);
  va_end(ap);

  // --------------------- Unlock mutex ----------------------
  if (g_logFmtMutex && osKernelGetState() == osKernelRunning) {
	  osMutexRelease(g_logFmtMutex);
  }
  // ----------------------------------------------------------

  // -vsnprintf returns number that would have been written
  //  (excluding null)
  // -Clamp to the buffer size
  if (written < 0) {
	  m.len = 0;
  } else if ((unsigned)written >= LOG_MSG_MAX) {
	  // Truncated- send full buffer
	  m.len = (uint16_t)LOG_MSG_MAX;
  } else {
	  m.len = (uint16_t)written;
  }

  log_enque_(&m);
}
