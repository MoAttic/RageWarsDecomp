#ifndef AI_CBARREL_LAYOUTS_H
#define AI_CBARREL_LAYOUTS_H
#include "types.h"

typedef struct CActor_t {
    u8 type;
    u8 pad001[0x1B];
    CVector3 position;
    u8 pad028[0xBC];
    u16 objectId;
    u8 pad0E6[0x10A];
    s32 eventValue;
    u8 pad1F4[0xA8];
    s32 eventCount;
} CActor_t;
typedef struct SourceBarrelUpdateActorController {
    char pad0[8];
    Triple position;
    char pad14[4];
    s32 *kind;
    char pad1c[0x50];
    f32 height;
    char pad70[0x90];
    s32 flags;
    char pad104[0x98];
    s32 active;
} SourceBarrelUpdateActorController;
typedef struct DestBarrelUpdateActorController {
    char pad0[0x40];
    f32 value;
    char pad44[4];
    Triple old_position;
    Triple position;
    f32 height;
    char pad64[0x69];
    u8 timer;
    char padce[0x2E];
    CompactOptionsPageView *aux;
    char pad100[8];
    void (*callback)(SourceBarrelUpdateActorController *, struct DestBarrelUpdateActorController *);
} DestBarrelUpdateActorController;
#endif
