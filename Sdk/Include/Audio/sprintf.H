#ifndef AUDIO_SPRINTF_H
#define AUDIO_SPRINTF_H
#include "types.h"
/* sprintf: formats into buffer and returns the length written. */
extern s32 Libc_FormatString(char *buffer, const char *format, ...);
/* _Printf output routine of sprintf: copies a span and returns the next output position. */
extern void *proutSprintf(void *destination, const void *source, s32 count);
#endif
