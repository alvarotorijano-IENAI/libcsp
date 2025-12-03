/*****************************************************************************
 * CSP Configuration for ATmega128 (AVR/Arduino)
 * 
 * This file is manually created for PlatformIO build system.
 * Configuration based on working setup for ATmega128.
 *****************************************************************************/

#ifndef CSP_AUTOCONFIG_H
#define CSP_AUTOCONFIG_H

/* Platform selection - Arduino/AVR bare metal */
#define CSP_POSIX 0
#define CSP_ZEPHYR 0
#define CSP_FREERTOS 0
#define CSP_ARDUINO 1

/* Standard I/O - Limited on AVR */
#define CSP_HAVE_STDIO 0
#define CSP_ENABLE_CSP_PRINT 0
#define CSP_PRINT_STDIO 0

/* Build options */
#define CSP_REPRODUCIBLE_BUILDS 0

/* Buffer configuration - Same maximum buffer size as original serial protocol */
#define CSP_TX_QUEUE_LENGTH 80
#define CSP_BUFFER_SIZE (CSP_TX_QUEUE_LENGTH)
#define CSP_BUFFER_COUNT 2

/* Minimal interface mode */
#define CSP_MINIMAL_INTERFACE 1

/* Memory configuration */
#define CSP_QFIFO_LEN 15
#define CSP_PORT_MAX_BIND 16
#define CSP_CONN_RXQUEUE_LEN 16
#define CSP_CONN_MAX 8
#define CSP_RDP_MAX_WINDOW 5
#define CSP_RTABLE_SIZE 10

/* Feature flags */
#define CSP_USE_RDP 1
#define CSP_USE_HMAC 0
#define CSP_USE_PROMISC 0
#define CSP_USE_DEDUP 0
#define CSP_USE_RTABLE 0
#define CSP_BUFFER_ZERO_CLEAR 1

/* External library dependencies - Not available on AVR */
#define CSP_HAVE_LIBSOCKETCAN 0
#define CSP_HAVE_LIBZMQ 0

/* Compatibility */
#define CSP_FIXUP_V1_ZMQ_LITTLE_ENDIAN 0

#endif /* CSP_AUTOCONFIG_H */

