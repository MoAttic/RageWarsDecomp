#ifndef COMMON_RENDERSETTINGS_H
#define COMMON_RENDERSETTINGS_H
#include "types.h"
#include "Common/sharedplayer.h"
/**
 * @behavior Holds the session render settings at offset 0x26D8C, with a light direction that Ovlgame_InitializeRenderDirection normalises before it sets the ready flag.
 */
typedef struct RenderSettings {
    u8 padBeforeDirection[0x14];
    CVector3 direction; /* +0x14 */
    s32 ready; /* +0x20 */
} RenderSettings;
#endif
