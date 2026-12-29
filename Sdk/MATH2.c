
#include <Pr/rcp.h>

/* aigetlen.CPP */
/** Read the audio interface status register. */
unsigned int osAiGetStatus(void) {
    return IO_READ(AI_STATUS_REG);
}
