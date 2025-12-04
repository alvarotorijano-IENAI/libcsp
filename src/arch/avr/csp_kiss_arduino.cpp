/*****************************************************************************
 * CSP KISS interface for Arduino/AVR
 * 
 * Manual implementation of KISS interface using Serial1 directly.
 * This bypasses the POSIX usart driver which requires threads.
 *****************************************************************************/

#include <csp/interfaces/csp_if_kiss.h>
#include <csp/csp.h>
#include <Arduino.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* KISS context structure */
typedef struct {
    char name[16];
    csp_iface_t iface;
    csp_kiss_interface_data_t ifdata;
} arduino_kiss_context_t;

/* Static context (only one KISS interface supported) */
static arduino_kiss_context_t kiss_ctx;

/* Lock/unlock functions for USART (stubs for AVR - single-threaded) */
void csp_usart_lock(void * driver_data) {
    (void)driver_data;
    /* No-op for single-threaded AVR */
}

void csp_usart_unlock(void * driver_data) {
    (void)driver_data;
    /* No-op for single-threaded AVR */
}

/* KISS driver TX function - sends data via Serial1 */
static int kiss_driver_tx(void * driver_data, const uint8_t * data, size_t len) {
    (void)driver_data; /* Not used, we use Serial1 directly */
    
    for (size_t i = 0; i < len; i++) {
        Serial1.write(data[i]);
    }
    
    /* Flush to ensure all data is transmitted before returning */
    /* This is critical for KISS frames to be sent completely */
    Serial1.flush();
    
    return CSP_ERR_NONE;
}

/**
 * Initialize KISS interface for Arduino
 * 
 * @param ifname Interface name (or NULL for default)
 * @param addr CSP address for this interface
 * @return Pointer to interface on success, NULL on error
 */
csp_iface_t * csp_kiss_arduino_init(const char * ifname, uint16_t addr) {
    /* Initialize context */
    memset(&kiss_ctx, 0, sizeof(kiss_ctx));
    
    /* Set interface name */
    if (ifname == NULL) {
        ifname = CSP_IF_KISS_DEFAULT_NAME;
    }
    strncpy(kiss_ctx.name, ifname, sizeof(kiss_ctx.name) - 1);
    
    /* Setup interface structure */
    kiss_ctx.iface.name = kiss_ctx.name;
    kiss_ctx.iface.addr = addr;
    kiss_ctx.iface.driver_data = &kiss_ctx;
    kiss_ctx.iface.interface_data = &kiss_ctx.ifdata;
    
    /* Setup KISS interface data */
    kiss_ctx.ifdata.tx_func = kiss_driver_tx;
    kiss_ctx.ifdata.rx_mode = KISS_MODE_NOT_STARTED;
    kiss_ctx.ifdata.rx_length = 0;
    kiss_ctx.ifdata.rx_first = false;
    kiss_ctx.ifdata.rx_packet = NULL;
    
    /* Add interface to CSP */
    int res = csp_kiss_add_interface(&kiss_ctx.iface);
    if (res != CSP_ERR_NONE) {
        return NULL;
    }
    
    return &kiss_ctx.iface;
}

/**
 * Process received bytes from Serial1
 * Call this from loop() when Serial1.available() > 0
 * 
 * Reads all available data and processes KISS frames.
 * After processing a complete frame, flushes the TX buffer to ensure
 * any response is sent immediately and the buffer is clean for next read.
 */
void csp_kiss_arduino_process_rx(void) {
    static uint8_t rx_buffer[64]; /* Buffer for reading from Serial1 */
    
    /* Process all available data in chunks */
    while (Serial1.available() > 0) {
        /* Read available bytes (up to buffer size) */
        int available = Serial1.available();
        if (available <= 0) {
            break;
        }
        
        /* Limit to buffer size */
        if (available > (int)sizeof(rx_buffer)) {
            available = sizeof(rx_buffer);
        }
        
        /* Read bytes */
        int bytes_read = Serial1.readBytes(rx_buffer, available);
        if (bytes_read <= 0) {
            break;
        }
        
        /* Store previous RX mode to detect frame completion */
        csp_kiss_mode_t prev_mode = kiss_ctx.ifdata.rx_mode;
        
        /* Process bytes through KISS RX handler */
        /* pxTaskWoken is NULL since we're not in an ISR */
        csp_kiss_rx(&kiss_ctx.iface, rx_buffer, bytes_read, NULL);
        
        /* If a frame was completed (mode changed from STARTED to NOT_STARTED),
         * flush TX buffer to ensure any response is sent and buffer is clean */
        if (prev_mode == KISS_MODE_STARTED && 
            kiss_ctx.ifdata.rx_mode == KISS_MODE_NOT_STARTED) {
            /* Frame completed - flush TX buffer */
            Serial1.flush();
        }
    }
}

#ifdef __cplusplus
}
#endif
