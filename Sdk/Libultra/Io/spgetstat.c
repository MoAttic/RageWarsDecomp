#include <Pr/rcp.h>

/**
 * Reads the signal processor status register.
 * @return the value of SP_STATUS_REG
 */
unsigned int __osSpGetStatus(void) {
    return IO_READ(SP_STATUS_REG);
}

