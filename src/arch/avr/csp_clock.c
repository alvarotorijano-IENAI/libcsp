/*****************************************************************************
 * CSP Clock implementation for AVR/Arduino
 * 
 * Clock/timestamp functions. For AVR without RTC, we use millis() to provide
 * relative time since program start.
 *****************************************************************************/

#include <csp/csp_types.h>
#include <csp/csp_hooks.h>
#include "csp_macro.h"
#include <Arduino.h>

/**
 * Get current timestamp
 * 
 * For AVR without RTC, returns time since program start.
 * tv_sec = seconds since start
 * tv_nsec = remaining milliseconds * 1000000
 * 
 * @param time Pointer to timestamp structure to fill
 */
__weak void csp_clock_get_time(csp_timestamp_t * time) {
    if (time == NULL) {
        return;
    }
    
    uint32_t ms = millis();
    time->tv_sec = ms / 1000;
    time->tv_nsec = (ms % 1000) * 1000000;
}

/**
 * Set current timestamp
 * 
 * Not supported on AVR without RTC - returns error
 * 
 * @param time Pointer to timestamp to set (ignored)
 * @return CSP_ERR_NOTSUP (not supported)
 */
__weak int csp_clock_set_time(const csp_timestamp_t * time) {
    (void)time; /* Avoid compiler warnings about unused parameter */
    return CSP_ERR_NOTSUP;
}

