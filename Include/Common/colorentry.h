#ifndef COMMON_COLORENTRY_H
#define COMMON_COLORENTRY_H
#include "types.h"
#include "Common/world.h"
#include "Common/sharedplayer.h"
extern float g_transitionAlphaUnsignedConversionBase;


struct ColorEntry;
/**
 * @behavior Holds a float value paired with a red, green and blue byte color.
 */
struct ColorEntry {
    f32 value;
    u8 red;
    u8 green;
    u8 blue;
    u8 pad;
};


struct StridedTable;


struct ColorEntry;
typedef struct ColorEntry ColorEntry;

















extern float g_nearestRouteFrameAbsentIndex;






/**
 * @behavior Holds one 0x38-byte pose record of animation clip section 1, whose position selects the nearest frame and whose remaining pose data feeds the animation routines.
 */
typedef struct AnimationPoseFrame {
    CVector3 position;
    u8 poseData[0x38 - sizeof(CVector3)];
} AnimationPoseFrame;

#endif
