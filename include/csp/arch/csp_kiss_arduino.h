/*****************************************************************************
 * CSP KISS interface for Arduino/AVR
 * 
 * Header file for Arduino-specific KISS interface implementation
 *****************************************************************************/

#ifndef CSP_KISS_ARDUINO_H
#define CSP_KISS_ARDUINO_H

#include <csp/csp_interface.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize KISS interface for Arduino using Serial1
 * 
 * @param ifname Interface name (or NULL for default "KISS")
 * @param addr CSP address for this interface
 * @return Pointer to interface on success, NULL on error
 */
csp_iface_t * csp_kiss_arduino_init(const char * ifname, uint16_t addr);

/**
 * Process received bytes from Serial1
 * 
 * Call this function from loop() when Serial1.available() > 0
 * This function reads available bytes from Serial1 and processes them
 * through the KISS protocol handler.
 */
void csp_kiss_arduino_process_rx(void);

#ifdef __cplusplus
}
#endif

#endif /* CSP_KISS_ARDUINO_H */

