#ifndef DATA_OVERLAY_SN_RECORDS_H
#define DATA_OVERLAY_SN_RECORDS_H
#include "types.h"

/**
 * SN Systems files store integer fields in little endian order. Keeping the encoded fields byte-aligned also preserves the variable-length record ABI.
 * @behavior A 16 bit value is stored as two bytes in little endian order, so the record keeps the byte layout of the SN Systems files.
 */
typedef struct SnLe16 { u8 low; u8 high; } SnLe16;
/**
 * A 32 bit value stored as four little endian bytes.
 * @behavior A 32 bit value of an SN Systems file is stored as four bytes in little endian order.
 */
typedef struct SnLe32 { u8 byte0; u8 byte1; u8 byte2; u8 byte3; } SnLe32;
#define SN_LE16(value) { (value) & 0xFF, ((value) >> 8) & 0xFF }
#define SN_LE32(value) { (value) & 0xFF, ((value) >> 8) & 0xFF, ((value) >> 16) & 0xFF, ((value) >> 24) & 0xFF }

#endif
