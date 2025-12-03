/*****************************************************************************
 * CSP Time implementation for AVR/Arduino
 * 
 * Time functions using Arduino's millis() function.
 * For systems without RTOS, ISR versions are the same as normal versions.
 *****************************************************************************/

#include <csp/arch/csp_time.h>
#include <Arduino.h>

/**
 * Get milliseconds since program start
 * 
 * @return Milliseconds since Arduino started
 */
uint32_t csp_get_ms(void) {
    return (uint32_t)millis();
}

/**
 * Get milliseconds since program start (ISR-safe version)
 * 
 * In AVR/Arduino without RTOS, this is the same as csp_get_ms()
 * since millis() is already ISR-safe (uses timer interrupts)
 * 
 * @return Milliseconds since Arduino started
 */
uint32_t csp_get_ms_isr(void) {
    return (uint32_t)millis();
}

/**
 * Get seconds since program start
 * 
 * @return Seconds since Arduino started
 */
uint32_t csp_get_s(void) {
    return (uint32_t)(millis() / 1000);
}

/**
 * Get seconds since program start (ISR-safe version)
 * 
 * In AVR/Arduino without RTOS, this is the same as csp_get_s()
 * 
 * @return Seconds since Arduino started
 */
uint32_t csp_get_s_isr(void) {
    return (uint32_t)(millis() / 1000);
}

