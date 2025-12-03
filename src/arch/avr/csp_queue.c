/*****************************************************************************
 * CSP Queue implementation for AVR/Arduino
 * 
 * Simple circular queue implementation using static buffers.
 * For systems without RTOS, uses polling for blocking operations.
 *****************************************************************************/

#include <csp/arch/csp_queue.h>
#include <csp/csp.h>
#include <Arduino.h>
#include <string.h>

/* Structure is now defined in csp_queue.h */

/**
 * Create static queue
 * 
 * @param length Number of items in queue
 * @param item_size Size of each item
 * @param buffer Memory buffer (must be at least length * item_size bytes)
 * @param queue Pointer to static queue structure
 * @return Queue handle on success, NULL on error
 */
csp_queue_handle_t csp_queue_create_static(int length, size_t item_size, char * buffer, csp_static_queue_t * queue) {
    if (queue == NULL || buffer == NULL || length <= 0 || item_size <= 0) {
        return NULL;
    }
    
    struct avr_queue_s * q = (struct avr_queue_s *)queue;
    q->buffer = buffer;
    q->size = length;
    q->item_size = item_size;
    q->items = 0;
    q->in = 0;
    q->out = 0;
    
    return (csp_queue_handle_t)q;
}

/**
 * Enqueue (add) value to queue
 * 
 * @param handle Queue handle
 * @param value Value to add (copied)
 * @param timeout Timeout in milliseconds (CSP_MAX_TIMEOUT for no timeout)
 * @return CSP_QUEUE_OK on success, CSP_QUEUE_ERROR on error/timeout
 */
int csp_queue_enqueue(csp_queue_handle_t handle, const void * value, uint32_t timeout) {
    if (handle == NULL || value == NULL) {
        return CSP_QUEUE_ERROR;
    }
    
    struct avr_queue_s * q = (struct avr_queue_s *)handle;
    uint32_t start_time = millis();
    
    // Wait for space in queue (polling)
    while (q->items >= q->size) {
        if (timeout != CSP_MAX_TIMEOUT) {
            uint32_t elapsed = millis() - start_time;
            if (elapsed >= timeout) {
                return CSP_QUEUE_ERROR;  // Timeout
            }
        }
        // Busy-wait (acceptable for short waits in single-threaded systems)
    }
    
    // Copy item into queue
    memcpy((char *)q->buffer + (q->in * q->item_size), value, q->item_size);
    q->items++;
    q->in = (q->in + 1) % q->size;
    
    return CSP_QUEUE_OK;
}

/**
 * Enqueue from ISR (same as normal enqueue for AVR)
 * 
 * @param handle Queue handle
 * @param value Value to add
 * @param task_woken Pointer to task_woken flag (ignored in AVR)
 * @return CSP_QUEUE_OK on success, CSP_QUEUE_ERROR on error
 */
int csp_queue_enqueue_isr(csp_queue_handle_t handle, const void * value, int * task_woken) {
    (void)task_woken;  // Not used in AVR
    // For AVR, ISR version is same as normal version
    // But we check if queue is full immediately (no blocking in ISR)
    struct avr_queue_s * q = (struct avr_queue_s *)handle;
    if (q == NULL || value == NULL || q->items >= q->size) {
        return CSP_QUEUE_ERROR;
    }
    
    memcpy((char *)q->buffer + (q->in * q->item_size), value, q->item_size);
    q->items++;
    q->in = (q->in + 1) % q->size;
    
    return CSP_QUEUE_OK;
}

/**
 * Dequeue (remove) value from queue
 * 
 * @param handle Queue handle
 * @param buf Buffer to receive extracted value
 * @param timeout Timeout in milliseconds (CSP_MAX_TIMEOUT for no timeout)
 * @return CSP_QUEUE_OK on success, CSP_QUEUE_ERROR on error/timeout
 */
int csp_queue_dequeue(csp_queue_handle_t handle, void * buf, uint32_t timeout) {
    if (handle == NULL || buf == NULL) {
        return CSP_QUEUE_ERROR;
    }
    
    struct avr_queue_s * q = (struct avr_queue_s *)handle;
    uint32_t start_time = millis();
    
    // Wait for item in queue (polling)
    while (q->items == 0) {
        if (timeout != CSP_MAX_TIMEOUT) {
            uint32_t elapsed = millis() - start_time;
            if (elapsed >= timeout) {
                return CSP_QUEUE_ERROR;  // Timeout
            }
        }
        // Busy-wait
    }
    
    // Copy item from queue
    memcpy(buf, (char *)q->buffer + (q->out * q->item_size), q->item_size);
    q->items--;
    q->out = (q->out + 1) % q->size;
    
    return CSP_QUEUE_OK;
}

/**
 * Dequeue from ISR (same as normal dequeue for AVR, but non-blocking)
 * 
 * @param handle Queue handle
 * @param buf Buffer to receive extracted value
 * @param task_woken Pointer to task_woken flag (ignored in AVR)
 * @return CSP_QUEUE_OK on success, CSP_QUEUE_ERROR on error
 */
int csp_queue_dequeue_isr(csp_queue_handle_t handle, void * buf, int * task_woken) {
    (void)task_woken;  // Not used in AVR
    struct avr_queue_s * q = (struct avr_queue_s *)handle;
    if (q == NULL || buf == NULL || q->items == 0) {
        return CSP_QUEUE_ERROR;
    }
    
    memcpy(buf, (char *)q->buffer + (q->out * q->item_size), q->item_size);
    q->items--;
    q->out = (q->out + 1) % q->size;
    
    return CSP_QUEUE_OK;
}

/**
 * Get number of items in queue
 * 
 * @param handle Queue handle
 * @return Number of items in queue
 */
int csp_queue_size(csp_queue_handle_t handle) {
    if (handle == NULL) {
        return 0;
    }
    struct avr_queue_s * q = (struct avr_queue_s *)handle;
    return q->items;
}

/**
 * Get number of items in queue (ISR version)
 * 
 * @param handle Queue handle
 * @return Number of items in queue
 */
int csp_queue_size_isr(csp_queue_handle_t handle) {
    // Same as normal version for AVR
    return csp_queue_size(handle);
}

/**
 * Get number of free slots in queue
 * 
 * @param handle Queue handle
 * @return Number of free slots
 */
int csp_queue_free(csp_queue_handle_t handle) {
    if (handle == NULL) {
        return 0;
    }
    struct avr_queue_s * q = (struct avr_queue_s *)handle;
    return q->size - q->items;
}

/**
 * Empty queue (remove all items)
 * 
 * @param handle Queue handle
 */
void csp_queue_empty(csp_queue_handle_t handle) {
    if (handle == NULL) {
        return;
    }
    struct avr_queue_s * q = (struct avr_queue_s *)handle;
    q->items = 0;
    q->in = 0;
    q->out = 0;
}

