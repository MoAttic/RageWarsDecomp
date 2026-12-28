#ifndef COMMON_ANIMATION_POOL_H
#define COMMON_ANIMATION_POOL_H
#include "Engine/folded_constants.h"
struct EffectDesc;
struct SceneEffect;
struct CAnimPool;
#include "types.h"
#include "Common/world.h"
#include "Common/level_actor.h"

#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Animpool/animpool_spawndescribedsceneeffect.h"






struct EffectDesc;
typedef struct EffectDesc EffectDesc;


struct EffectDesc;
/**
 * Description of a scene effect to spawn, laid out as a level actor.
 *
 * @behavior A spawn reads the model index from kind, the model id from type, the definition, the owner from region,
 *    position0, the heading from yaw, the offset from position1 and the extent from scale.
 */
struct EffectDesc {
    LevelActor actor; /* actor record the effect is described by */
};

extern struct SceneEffect *Animpool_SpawnDescribedSceneEffect(struct CAnimPool *scene, struct EffectDesc *desc);

extern void *Animpool_AcquireSceneEffect(struct CAnimPool *pool, s32 *referenceCount);

struct CROMObjectInfo;
/**
 * Object information record of an animation object.
 *
 * @behavior Spawning from the animation pool takes the definition index from variation and the packed size factor
 *    from unitScale.
 */
struct CROMObjectInfo {
    Box bounds; /* model bounds */
    u8 headTrackStartNode; /* first node that tracks the head */
    u8 headTrackEndNode; /* last node that tracks the head */
    u8 headTrackFactor; /* strength of the head tracking */
    u16 variation; /* actor definition index */
    u16 unitScale; /* unit scale as the high half of a float */
};


struct ResourceEntry;
typedef struct ResourceEntry ResourceEntry;



struct Six;
/**
 * @behavior Record of six consecutive 32 bit integers.
 */
struct Six {
    int a; /* first word */
    int b; /* second word */
    int c; /* third word */
    int d; /* fourth word */
    int e; /* fifth word */
    int f; /* sixth word */
};








struct CROMObjectInfo;
typedef struct CROMObjectInfo CROMObjectInfo;


struct Anim;
extern void Gastate_ReleaseAnimationResource(struct Anim *animationState);






struct ResourceEntry;
/**
 * @behavior Resource table entry holding a span value and an element count as 16 bit fields.
 */
struct ResourceEntry {
    u16 reservedHalf;
    u16 span; /* span taken by animation loading */
    u16 reservedHalf2;
    u16 count; /* element count taken by animation loading */
};

struct Six;
typedef struct Six Six;

/* The list Animpool_ReleaseSceneEffect appends its record to. */


/**
 * Blend parameters of a transition into an animation.
 *
 * @behavior A nonzero frame count starts a blend that eases between the start and end values.
 */
typedef struct AnimationBlendEntry {
    u16 frames; /* blend length in frames */
    u16 exitToFrame; /* frame the previous animation exits to */
    u16 start; /* easing tangent at the start */
    u16 end; /* easing tangent at the end */
    f32 fps; /* playback rate of the transition */
} AnimationBlendEntry;

#endif
