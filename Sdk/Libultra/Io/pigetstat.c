#include <Pr/rcp.h>

#if defined(VERSION_US_REV1)

/**
 * Reads the parallel interface status register.
 * @return the value of PI_STATUS_REG
 */
unsigned int osPiGetStatus(void) {
    return IO_READ(PI_STATUS_REG);
}
#endif
