#include <Pr/rcp.h>

/**
 * Writes the signal processor status register.
 * @param statusCommand the set and clear bits to apply
 */
void __osSpSetStatus(unsigned int statusCommand) {
    IO_WRITE(SP_STATUS_REG, statusCommand);
}

