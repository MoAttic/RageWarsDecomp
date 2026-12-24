#ifndef ENGINE_RUMBLE_H
#define ENGINE_RUMBLE_H
#include "types.h"
#include "Common/vector.h"
#include "Common/snapshot_actor.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
struct IntrusiveList;
struct Clip;
struct RumbleEffectNode;
struct RumbleNodePool;

/**
 * One playing rumble effect.
 *
 * @behavior Lets a pool keep, sample and retire an effect that shakes the controller around a world position.
 */
struct RumbleEffectNode {
    /** Previous node of the list that holds this one. @behavior Only the list functions MUST change it. */
    struct RumbleEffectNode *previous; /* +0x00 */
    /** Next node of the list that holds this one. @behavior Walks of the active list MUST follow it. */
    struct RumbleEffectNode *next; /* +0x04 */
    /** Clip that names the effect. @behavior Its mode and frames MUST select the two curves. */
    struct Clip *key; /* +0x08 */
    /** World position of the effect. @behavior Strength MUST fall off with the distance from it. */
    CVector3 position; /* +0x0C */
    /** Reach of the effect in world units. @behavior A value of 0 MUST give full strength everywhere. */
    f32 radius; /* +0x18 */
    /** Strength multiplier. @behavior The sampled strength MUST be scaled by it. */
    f32 strength; /* +0x1C */
    /** Playback of the amplitude curve. @behavior A finished curve MUST retire the node. */
    SampledEffectCurveState amplitudeCurve; /* +0x20 */
    /** Playback of the lifetime curve. @behavior It MUST advance only while the amplitude curve runs. */
    SampledEffectCurveState lifetimeCurve; /* +0x2C */
    /** Slot that points back at the node. @behavior MAY be null; a finished node MUST clear it. */
    struct RumbleEffectNode **owner; /* +0x38 */
};
typedef struct RumbleEffectNode RumbleEffectNode;

/**
 * Pool of rumble effect nodes.
 *
 * @behavior Owns the nodes of one controller and the level that is added to their strength.
 */
struct RumbleNodePool {
    /** Nodes ready for use. @behavior An allocation MUST take the head of this list. */
    IntrusiveList free; /* +0x00 */
    /** Running nodes. @behavior The strength total MUST walk this list. */
    IntrusiveList active; /* +0x14 */
    /** Base level of the pool. @behavior Both members MUST name the same word. */
    union {
        /** Base level as a word. @behavior A reset MUST clear it through this member. */
        s32 baseLevelWord;
        /** Base level. @behavior The strength total MUST start from it. */
        f32 baseLevel;
    }; /* +0x28 */
};
typedef struct RumbleNodePool RumbleNodePool;

extern float g_spatialEffectFalloffUnitGain;

extern void Rumble_InitEffectNode(struct RumbleEffectNode *effectNode, struct Clip *effectClip, CVector3 effectPosition, f32 valueStart, f32 valueEnd, void **ownerSlot);
extern s32 Rumble_TestEffectHandleCompletion(struct RumbleEffectNode *effectNode);
extern void Rumble_ClearEffectOwnerSlot(char *object);
extern f32 Rumble_EvaluateSpatialEffectNode(struct RumbleEffectNode *effectNode, u32 positionXBits, u32 positionYBits, u32 positionZBits);
void Rumble_FreeAllPoolNodes(struct RumbleNodePool *effectPool);
void Rumble_InitPoolNodes(struct RumbleNodePool *effectPool, void *nodeStorage, s32 nodeCount);
void Rumble_SetEffectOwnerSlot(struct RumbleEffectNode *effectNode, int ownerSlotAddress);
extern struct RumbleEffectNode *Rumble_AllocatePoolNode(struct RumbleNodePool *pool, struct Clip *key, CVector3 position, f32 radius, f32 strength, struct RumbleEffectNode **owner);
#endif
