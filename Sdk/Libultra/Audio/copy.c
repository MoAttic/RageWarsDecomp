#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/audio_initialize.h"

/** Copy the requested number of bytes. */
void alCopy(void *source, void *destination, s32 count) {
    u8 *src = source;
    u8 *dst = destination;
    int index;
    for (index = 0; index < count; index++) {
        *dst++ = *src++;
    }
}
