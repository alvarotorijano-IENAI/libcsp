/*****************************************************************************
 * Endian compatibility header for AVR/Arduino
 * 
 * Provides endian conversion functions that CSP needs.
 * AVR is little-endian, so we need to swap bytes for big-endian conversions.
 * 
 * This file replaces the standard <endian.h> for AVR builds.
 *****************************************************************************/

#ifndef ENDIAN_H
#define ENDIAN_H

#include <stdint.h>
#include <string.h>

/* AVR is little-endian, so we need byte swapping for big-endian */

/* Host to Big Endian 16-bit */
static inline uint16_t htobe16(uint16_t host_16bits) {
    #if defined(__GNUC__) && (__GNUC__ >= 4)
        return __builtin_bswap16(host_16bits);
    #else
        return ((host_16bits & 0x00FF) << 8) | ((host_16bits & 0xFF00) >> 8);
    #endif
}

/* Host to Big Endian 32-bit */
static inline uint32_t htobe32(uint32_t host_32bits) {
    #if defined(__GNUC__) && (__GNUC__ >= 4)
        return __builtin_bswap32(host_32bits);
    #else
        return ((host_32bits & 0x000000FF) << 24) |
               ((host_32bits & 0x0000FF00) << 8) |
               ((host_32bits & 0x00FF0000) >> 8) |
               ((host_32bits & 0xFF000000) >> 24);
    #endif
}

/* Host to Big Endian 64-bit */
static inline uint64_t htobe64(uint64_t host_64bits) {
    #if defined(__GNUC__) && (__GNUC__ >= 4)
        return __builtin_bswap64(host_64bits);
    #else
        uint32_t low = (uint32_t)(host_64bits & 0xFFFFFFFF);
        uint32_t high = (uint32_t)((host_64bits >> 32) & 0xFFFFFFFF);
        return ((uint64_t)htobe32(low) << 32) | htobe32(high);
    #endif
}

/* Big Endian to Host 16-bit */
static inline uint16_t be16toh(uint16_t big_endian_16bits) {
    return htobe16(big_endian_16bits);  // Same as htobe16 for little-endian host
}

/* Big Endian to Host 32-bit */
static inline uint32_t be32toh(uint32_t big_endian_32bits) {
    return htobe32(big_endian_32bits);  // Same as htobe32 for little-endian host
}

/* Big Endian to Host 64-bit */
static inline uint64_t be64toh(uint64_t big_endian_64bits) {
    return htobe64(big_endian_64bits);  // Same as htobe64 for little-endian host
}

/* Little Endian to Host 32-bit (no-op for little-endian host) */
static inline uint32_t le32toh(uint32_t little_endian_32bits) {
    return little_endian_32bits;  // No conversion needed on little-endian host
}

/* Little Endian to Host 16-bit (no-op for little-endian host) */
static inline uint16_t le16toh(uint16_t little_endian_16bits) {
    return little_endian_16bits;  // No conversion needed on little-endian host
}

/* Host to Little Endian 16-bit (no-op for little-endian host) */
static inline uint16_t htole16(uint16_t host_16bits) {
    return host_16bits;  // No conversion needed on little-endian host
}

/* Host to Little Endian 32-bit (no-op for little-endian host) */
static inline uint32_t htole32(uint32_t host_32bits) {
    return host_32bits;  // No conversion needed on little-endian host
}

#endif /* ENDIAN_H */
