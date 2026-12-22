#ifndef ENGINE_INSTANCE_GOBJINST_LAYOUTS_H
#define ENGINE_INSTANCE_GOBJINST_LAYOUTS_H
#include "types.h"
#include "Common/sharedplayer.h"

struct Shared_FrameProfile {
    u64 start;
    u32 unknown08[2];
    s32 frame;
    s32 prevCount;
    s32 count;
    u32 reservedWord;
    f32 prev;
    f32 cur;
    f32 avg;
};
typedef struct SceneModelRef {
    u8 pad0[0x1C];
    u32 viewMask;
} SceneModelRef;
struct SceneObject {
    u8 pad0;
    s8 firstKey;
    s8 secondKey;
    u8 pad3[0x11];
    SceneModelRef *model;
    u8 pad18[0x5C];
    f32 transform[16];
    u8 padB4[0xC];
    Gfx *cached;
    s32 resource;
    u8 padC8[8];
    s32 resourceFlags;
    u8 padD4[0x14];
    Box bounds;
    u32 flags;
    u8 pad104[0x6C];
    s32 behaviorFlags;
    u8 pad174[0x108];
    void (*draw)(struct SceneObject *, void *, struct DrawContext *);
    u8 pad280[0xC];
    void (*update)(struct SceneObject *, void *);
};
typedef struct InteractionDescriptor { s32 kind; char pad4[0x10]; s32 flags; } InteractionDescriptor;
typedef struct InteractionLink { char pad0[0x1C]; s32 flags; char pad20[0x83C]; s32 linked; } InteractionLink;
typedef struct InteractionActor {
    u8 kind; char pad1[0x17]; InteractionDescriptor *descriptor;
    char pad1C[0xE4]; s32 flags; char pad104[0x9C]; InteractionLink *attached;
    char pad1A4[0x34]; InteractionLink *player;
} InteractionActor;
#endif
