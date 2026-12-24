#ifndef COMMON_COLORENTRY_H
#define COMMON_COLORENTRY_H
#include "types.h"
#include "Common/world.h"
#include "Common/sharedplayer.h"
extern float g_transitionAlphaUnsignedConversionBase;


struct ColorEntry;
/**
 * A fade duration paired with a red, green and blue color.
 *
 * @behavior The selection transition and its overlay read one entry per state.
 */
struct ColorEntry {
    /** Fade duration in seconds. @behavior Zero MUST mean no fade. */
    f32 value;
    /** Red channel. @behavior The overlay MUST draw it. */
    u8 red;
    /** Green channel. @behavior The overlay MUST draw it. */
    u8 green;
    /** Blue channel. @behavior The overlay MUST draw it. */
    u8 blue;
};


struct StridedTable;


struct ColorEntry;
typedef struct ColorEntry ColorEntry;

















extern float g_nearestRouteFrameAbsentIndex;






/**
 * One 0x38 byte record of section 1 of a platform route.
 *
 * @behavior Scene_FindNearestRouteFrame picks the record whose position is nearest.
 */
typedef struct AnimationPoseFrame {
    /** World position of the record. @behavior The nearest search MUST compare it. */
    CVector3 position;
    /** Record bytes after the position. @readers none. @behavior The nearest search MUST step over them. */
    u8 pad[0x2C];
} AnimationPoseFrame;

#endif
