#ifndef ENGINE_INSTANCE_GOBJINST_LAYOUTS_H
#define ENGINE_INSTANCE_GOBJINST_LAYOUTS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/actorresourceheader.h"
#include "Common/level_actor.h"
#include "Common/packed.h"

/**
 * Timing record of one profiled frame section.
 * @behavior Totals MUST be rolled over when the frame number changes.
 */
struct Shared_FrameProfile {
    u64 start; /* count register at section start */
    u32 pad08[2]; /* bytes with no known use */
    s32 frame; /* frame the current totals belong to */
    s32 prevCount; /* sections of the previous frame */
    s32 count; /* sections of the current frame */
    u32 pad1C; /* bytes with no known use */
    f32 prev; /* duration of the previous frame */
    f32 cur; /* duration of the current frame */
    f32 avg; /* running average duration */
};
/**
 * Actor seen by the cached display list draw.
 * @behavior The draw callback MUST be set before the actor is drawn.
 */
struct SceneObject {
    u8 kind; /* actor kind */
    s8 firstKey; /* model variant */
    s8 secondKey; /* shadow model variant */
    s8 renderPass; /* texture pass */
    s16 modelIndex; /* object type */
    CVector3 position; /* world position */
    CGameRegion *region; /* region the actor stands in */
    struct ActorDefinitionHeader *definition; /* actor definition */
    CVector3 velocity; /* velocity */
    CVector3 current; /* current position */
    void *instanceBelow; /* actor stood upon */
    s32 collisionFlags; /* collision result flags */
    s32 groundMaterial; /* material of the ground */
    f32 groundHeight; /* height of the ground */
    CVector3 groundNormal; /* normal of the ground */
    CVector3 scale; /* model scale */
    CQuatern groundRotation; /* rotation onto the ground */
    f32 yaw; /* heading */
    f32 collisionYOffset; /* collision height offset */
    f32 transform[16]; /* world matrix */
    void *drawMatrices; /* matrix buffer of this frame */
    void *lastFrameDrawMatrices; /* matrix buffer of the previous frame */
    void *shadow; /* shadow matrix */
    Gfx *cached; /* cached display list */
    s32 resource; /* model resource key */
    s32 resourceKey; /* object info key */
    s32 animationKey; /* animation set key */
    s32 resourceFlags; /* model resource size */
    s32 resourceAlignment; /* object info size */
    s32 resourceHandle; /* current model number */
    s32 resourceState; /* current model key */
    s32 resourceWindow; /* current model size */
    u16 type; /* type flag */
    s8 animationCount; /* number of animations */
    u8 modelCount; /* number of models */
    Box bounds; /* world-space bounds */
    u32 flags; /* actor flags */
    struct Anim currentTrack; /* playing animation */
    struct Anim previousTrack; /* animation blended from */
    s16 blendLength; /* blend duration */
    f32 blender; /* blend weight */
    f32 blendPosition; /* blend progress */
    u8 blendStart; /* first blend frame */
    u8 blendFinish; /* last blend frame */
    u8 shadowAlpha; /* shadow opacity */
    u8 activeSwooshes; /* ribbons holding the actor */
    Shared_ParticleLighting lighting[2] __attribute__((aligned(8))); /* per buffer lights */
    ActorBoneTwistState ai; /* AI state and callbacks */
};
typedef struct SceneObject SceneObject;
/**
 * Interaction mode of an actor state.
 * @behavior Holds the entry and update callbacks, the collision settings the actor moves with and the
 * interaction flags of one mode. Flag 0x10000 MUST refuse the interaction of a kind 1 actor.
 */
typedef struct InteractionModeInfo {
    s32 id; /* mode id */
    void *enter; /* entry callback */
    void *update; /* update callback */
    struct CCollisionInfo2_t *collisionInfo; /* collision settings of the mode */
    u8 pad10[0xC]; /* bytes with no known use */
    s32 flags; /* interaction flags */
} InteractionModeInfo;
/**
 * Actor tested for an interaction.
 * @behavior The definition MUST NOT be null.
 */
typedef struct InteractionActor {
    struct LevelActor actor; /* the whole actor record */
} InteractionActor;
#endif
