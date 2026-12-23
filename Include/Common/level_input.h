#ifndef COMMON_LEVEL_INPUT_H
#define COMMON_LEVEL_INPUT_H
#include "Common/sharedplayer.h"
typedef struct LevelPlacedActorRecord LevelPlacedActorRecord;
/**
 * @behavior Placement record for one actor in a level file, holding its id, two vectors, kind, variant, resources, amount, spawn flags and owner index.
 */
struct LevelPlacedActorRecord {
    s32 actorId;
    f32 vec4[3];
    f32 vec10[3];
    u16 actorKind;
    u16 actorVariant;
    u16 resource20;
    u16 resource22;
    s16 amount24;
    u8 spawnFlags;
    u8 ownerIndex;
};
#endif
