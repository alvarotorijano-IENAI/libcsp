/*****************************************************************************
 * CSP System hooks for AVR/Arduino
 * 
 * Optional system hooks for memory and processing statistics.
 *****************************************************************************/

#include <csp/csp_hooks.h>
#include "csp_macro.h"
#include <Arduino.h>

/**
 * Get free memory hook
 * 
 * For AVR, this is a simple stub that returns 0 (not implemented).
 * Could be enhanced to use __heap_start/__heap_end if needed.
 * 
 * @return Free memory in bytes (0 = not implemented)
 */
__weak uint32_t csp_memfree_hook(void) {
    // Not implemented for AVR - return 0
    // Could be enhanced to calculate free heap if needed
    return 0;
}

/**
 * Processing hook
 * 
 * Called during packet processing - can be used for statistics.
 * 
 * @param packet Packet being processed (may be NULL)
 * @return Processing status (0 = OK)
 */
__weak unsigned int csp_ps_hook(csp_packet_t * packet) {
    (void)packet; /* Avoid compiler warnings about unused parameter */
    return 0;
}

/**
 * Reboot hook
 * 
 * Called when CSP receives a reboot request.
 * For AVR, this is a stub - actual reboot would need to be implemented
 * based on watchdog or reset register.
 */
__weak void csp_reboot_hook(void) {
    /* Stub - reboot not implemented */
    /* Could implement watchdog reset or software reset here */
}

/**
 * Shutdown hook
 * 
 * Called when CSP receives a shutdown request.
 * For AVR, this is a stub.
 */
__weak void csp_shutdown_hook(void) {
    /* Stub - shutdown not implemented */
}

