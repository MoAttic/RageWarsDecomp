#ifndef ENGINE_INSTANCE_GOBJINST_LAYOUTS_H
#define ENGINE_INSTANCE_GOBJINST_LAYOUTS_H
#include "types.h"
#include "Common/sharedplayer.h"

/**
 * Timing record of one profiled frame section.
 *
 * @behavior Holds the start time, the frame number, the previous and current counts, and the previous, current
 *    and average durations.
 */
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
/**
 * Minimal view of a scene object's model.
 *
 * @behavior Skips 0x1C bytes and exposes the view mask at that offset.
 */
typedef struct SceneModelRef {
    u8 pad0[0x1C];
    u32 viewMask;
} SceneModelRef;
/**
 * Partial view of a placed scene object used by the cached draw path.
 *
 * @behavior Exposes the two keys, the model reference, the transform, the cached display list pointer, the
 *    resource key and flags, the bounds, the flag words, and the draw and update callbacks at their offsets.
 */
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
/**
 * Minimal view of an actor definition used for interaction tests.
 *
 * @behavior Exposes the definition kind and the flag word at offset 0x14.
 */
typedef struct InteractionDescriptor { s32 kind; char pad4[0x10]; s32 flags; } InteractionDescriptor;
/**
 * Minimal view of a linked actor used for interaction tests.
 *
 * @behavior Exposes the flag word at offset 0x1C and the linked word at 0x85C.
 */
typedef struct InteractionLink { char pad0[0x1C]; s32 flags; char pad20[0x83C]; s32 linked; } InteractionLink;
/**
 * Minimal view of an actor used by the interaction test.
 *
 * @behavior Exposes the actor kind, its definition descriptor, the flags, the attached link and the player link
 *    at their offsets.
 */
typedef struct InteractionActor {
    u8 kind; char pad1[0x17]; InteractionDescriptor *descriptor;
    char pad1C[0xE4]; s32 flags; char pad104[0x9C]; InteractionLink *attached;
    char pad1A4[0x34]; InteractionLink *player;
} InteractionActor;
#endif
