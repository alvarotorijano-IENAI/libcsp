/*****************************************************************************
 * CSP Atomic operations for AVR/Arduino
 * 
 * Implementation of atomic operations using critical sections (disable interrupts)
 * for AVR platforms that don't have native atomic support.
 * 
 * Since AVR/Arduino is single-threaded (cooperative), we can use simple
 * interrupt disable/enable for atomicity.
 *****************************************************************************/

#include <stdbool.h>
#include <avr/interrupt.h>

/**
 * Atomic compare and exchange for 16-bit values
 * 
 * @param ptr Pointer to the value to compare and exchange
 * @param expected Pointer to expected value (will be updated if comparison fails)
 * @param desired Desired value to set if comparison succeeds
 * @param weak Weak flag (ignored in this implementation)
 * @param success_memorder Memory order for success (ignored)
 * @param failure_memorder Memory order for failure (ignored)
 * @return true if exchange succeeded, false otherwise
 */
bool __atomic_compare_exchange_2(volatile void * ptr, void * expected, unsigned int desired,
                                  bool weak, int success_memorder, int failure_memorder) {
    (void)weak;
    (void)success_memorder;
    (void)failure_memorder;
    
    bool ret;
    uint8_t sreg = SREG;  // Save interrupt status
    
    cli();  // Disable interrupts (critical section)
    
    uint16_t * p = (uint16_t *)ptr;
    uint16_t * exp = (uint16_t *)expected;
    
    if (*p == *exp) {
        *p = (uint16_t)desired;
        ret = true;
    } else {
        *exp = *p;  // Update expected with actual value
        ret = false;
    }
    
    SREG = sreg;  // Restore interrupt status
    
    return ret;
}

/**
 * Atomic load for 16-bit values
 */
uint16_t __atomic_load_2(volatile void * ptr, int memorder) {
    (void)memorder;
    
    uint8_t sreg = SREG;
    cli();
    uint16_t val = *(volatile uint16_t *)ptr;
    SREG = sreg;
    
    return val;
}

/**
 * Atomic store for 16-bit values
 */
void __atomic_store_2(volatile void * ptr, uint16_t val, int memorder) {
    (void)memorder;
    
    uint8_t sreg = SREG;
    cli();
    *(volatile uint16_t *)ptr = val;
    SREG = sreg;
}

