/*****************************************************************************
 * CSP Semaphore implementation for AVR/Arduino
 * 
 * Simple binary semaphore implementation using polling for systems without RTOS.
 * This is a functional implementation that works in single-threaded cooperative
 * environments like Arduino's loop().
 *****************************************************************************/

#include "../../csp_semaphore.h"
#include <csp/csp.h>
#include <Arduino.h>

/**
 * Initialize binary semaphore
 * Semaphore starts in unlocked state (available = 1)
 */
void csp_bin_sem_init(csp_bin_sem_t * sem) {
    if (sem == NULL) {
        return;
    }
    sem->available = 1;  // Start unlocked (available)
}

/**
 * Wait/lock semaphore with timeout
 * 
 * @param sem Pointer to semaphore
 * @param timeout Timeout in milliseconds. Use CSP_MAX_TIMEOUT for no timeout.
 * @return CSP_SEMAPHORE_OK on success, CSP_SEMAPHORE_ERROR on timeout
 */
int csp_bin_sem_wait(csp_bin_sem_t * sem, unsigned int timeout) {
    if (sem == NULL) {
        return CSP_SEMAPHORE_ERROR;
    }
    
    uint32_t start_time = millis();
    
    // Polling loop - wait until semaphore becomes available
    while (sem->available == 0) {
        // Check timeout if specified
        if (timeout != CSP_MAX_TIMEOUT) {
            uint32_t elapsed = millis() - start_time;
            if (elapsed >= timeout) {
                return CSP_SEMAPHORE_ERROR;  // Timeout
            }
        }
        // In a cooperative system, we could yield here if needed
        // For now, just busy-wait (acceptable for short waits)
    }
    
    // Take the semaphore (lock it)
    sem->available = 0;
    return CSP_SEMAPHORE_OK;
}

/**
 * Signal/unlock semaphore
 * 
 * @param sem Pointer to semaphore
 * @return CSP_SEMAPHORE_OK on success
 */
int csp_bin_sem_post(csp_bin_sem_t * sem) {
    if (sem == NULL) {
        return CSP_SEMAPHORE_ERROR;
    }
    
    // Release the semaphore (unlock it)
    sem->available = 1;
    return CSP_SEMAPHORE_OK;
}

