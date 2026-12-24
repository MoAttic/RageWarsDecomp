#ifndef COMMON_RENDERSETTINGS_H
#define COMMON_RENDERSETTINGS_H
#include "types.h"
#include "Common/sharedplayer.h"

/**
 * Render settings of the session at offset 0x26D8C.
 * @behavior The light direction MUST be normalized before the ready flag is set. The leading words have no known reader.
 */
typedef struct RenderSettings {
    u8 padBeforeDirection[0x14];
    CVector3 direction; /* +0x14: unit light direction */
    s32 ready; /* +0x20: nonzero once the direction is set */
} RenderSettings;
#endif
