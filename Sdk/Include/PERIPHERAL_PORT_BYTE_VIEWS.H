#ifndef PERIPHERAL_PORT_BYTE_VIEWS_H
#define PERIPHERAL_PORT_BYTE_VIEWS_H
#include "types.h"

typedef struct ReadWordByte ReadWordByte;

/**
 * Stack scratch of the debug link port: a word read from the port and the bytes taken from it.
 * @behavior Callers MUST refill it from the port before each use.
 */
struct ReadWordByte {
    /** Word read from the link. @behavior MUST hold the latest port read. */
    s32 word;
    /** First byte taken from the word. @behavior MUST be the byte to echo or store. */
    u8 byte;
    /** Second byte taken from the word. @behavior MUST be set only by readers that need two. */
    u8 value;
};

/**
 * Initialises the debug link port.
 * @behavior MUST run before the first link transfer.
 * @return the port setup result
 */
extern s32 Libultra_InitDebugLink(void);
/**
 * Sends one byte over the debug link.
 * @behavior MUST report whether the port took the byte.
 * @param value byte to send
 * @return nonzero on success
 */
extern s32 Libultra_WriteDebugLinkByte(s32 value);
#endif
