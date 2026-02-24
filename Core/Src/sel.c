#include "sel.h"
#include "app_log.h"
#include "app_modes.h"
#include "app_thresholds.h"

#ifdef __cplusplus
extern "C" {
#endif

// Clear the UART screen and write the SEL header row
void init_SEL_window(void) {
	  // Clear the display
	  log_printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
	  // Header row
	  log_printf("SEQ#...MS.......RAW...SOURCE.........EVENT_FLAGS..OLD_STATE...NEW_STATE...DASHBOARD....\r\n");
}

// Write a SEL entry to the UART
void write_SEL_entry(SELMsg *message) {
	log_printf("%-5lu  %-7lu  %-5lu %-13s  0x%02X         %-10s  %-10s  %-10s\r\n",
	(unsigned long)message->seq,
	(unsigned long)message->ts_ms,
	(unsigned long)message->raw,
	SOURCE_STRING[(uint8_t)message->source],
	message->type,
	STATE_STRING[(uint8_t)message->old_state],
	STATE_STRING[(uint8_t)message->new_state],
	MODE_STRING[(uint8_t)message->mode]);
}

#ifdef __cplusplus
}
#endif
