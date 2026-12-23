#ifndef SCENE_SIMPLE_INSTANCE_RECORD_H
#define SCENE_SIMPLE_INSTANCE_RECORD_H
#include "types.h"
#include "Common/sharedplayer.h"
/**
 * Simple instance of a level object.
 * @behavior The level loader reads the instance's visibility bits, position, radius, type, region, flags, id, variation and rotation from this record.
 */
typedef struct CROMSimpleInstance {
    s32 visBits;
    CVector3 position;
    f32 maxRadius;
    u16 type;
    u16 region;
    u16 flags;
    u16 id;
    u16 variation;
    s8 rotY;
    u8 pad;
} CROMSimpleInstance;
#endif
