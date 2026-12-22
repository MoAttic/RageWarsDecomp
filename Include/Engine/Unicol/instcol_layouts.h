#ifndef ENGINE_UNICOL_INSTCOL_LAYOUTS_H
#define ENGINE_UNICOL_INSTCOL_LAYOUTS_H
#include "types.h"

typedef struct HitOwner {
    u8 kind;
    u8 pad1[7];
    CVector3 position;
    u8 pad14[0x104];
    u32 *rules;
    u8 pad11C[0x10];
    LevelActor *target;
} HitOwner;
typedef struct HitSelf {
    HitOwner *owner;
    u8 pad4[0x3C];
    HitState *state;
    u8 pad44[0x40];
    Box box;
    u8 pad9C[0xE0];
    f32 range;
} HitSelf;
#endif
