#include "types.h"

#if defined(VERSION_US_REV1)
float k_ResourcesLayoutOffsets[6] = {
    -132.0f, 64.0f, 64.0f, 24.0f, -12.0f, -48.0f,
};

float g_aiDistanceBounds[2] = {
    0.0f, 102.399994f,
};
#endif

#if defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_EU_X)
s32 g_playerSequenceAxisSigns[15] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, 1, 1, 1, 1,
};

#endif

s32 g_playerSequenceCompletionPending = 0;
