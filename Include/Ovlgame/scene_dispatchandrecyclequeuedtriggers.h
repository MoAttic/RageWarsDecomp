#ifndef OVLGAME_SCENE_DISPATCHANDRECYCLEQUEUEDTRIGGERS_H
#define OVLGAME_SCENE_DISPATCHANDRECYCLEQUEUEDTRIGGERS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/trigger_and_float_value_operations.h"
#include "Common/level.h"
#include "Common/note_state.h"
#include "Common/actor_definition.h"
#include "Common/world.h"
typedef struct SceneTriggerQueueOwner SceneTriggerQueueOwner;
typedef struct PieceGroup PieceGroup;
typedef struct ParticleEffectRelocationFrame ParticleEffectRelocationFrame;
typedef struct Ent Ent;
typedef struct SceneFrameItemBank SceneFrameItemBank;
typedef struct Level Level;
struct ItemOvlSceneDispatchSelectedEntityKinds;
struct SceneTriggerQueueOwner;

/**
 * World record whose trigger tables are dispatched.
 * @behavior Both record arrays MUST be walked by their matching counts.
 */
struct Level {
    Shared_World world; /* record counts and arrays are read */
};

/**
 * Bank of frame item references.
 * @behavior Indexes outside 0 to count minus 1 MUST resolve to null.
 */
struct SceneFrameItemBank {
    s32 reservedWord; /* not read by the resolver */
    s32 count; /* number of items */
    struct SceneFrameItemReference items[1]; /* the items */
};

/**
 * Actor definition record scaled after unpacking.
 * @behavior Loading MUST scale the kind 1 and kind 11 dimensions exactly once. The two unnamed spans have no known reader.
 */
struct Ent {
    ActorDefinitionHeader header; /* kind selects what is scaled */
    f32 radius; /* radius of scalar radius kinds */
    f32 standardHeight; /* standing height */
    f32 baseOffset; /* vertical base offset */
    s32 reservedWordA; /* not read by the game code */
    f32 bodyRadius; /* kind 1, scaled */
    f32 shadowRadius; /* shadow radius */
    f32 bodyHeight; /* kind 1, scaled */
    f32 inactiveHeight; /* kind 1, scaled */
    s32 reservedWordB; /* not read by the game code */
    f32 territoryRadius; /* territory radius */
    char pad40[0xC];
    s32 collisionFlags; /* definition flags */
    f32 typeOneExtent; /* kind 1, scaled */
    f32 typeOneExtentB; /* kind 1, scaled */
    f32 typeOneExtentC; /* kind 1, scaled */
    char pad5C[0x90];
    f32 kind11CollisionReach; /* kind 11, scaled */
    f32 kind11CollisionExtent; /* kind 11 collision extent, scaled */
};

/**
 * Point set of a route whose frames carry item references.
 * @behavior Loading MUST replace each item index with a bank pointer or null.
 */
struct ParticleEffectRelocationFrame {
    s32 reservedWord; /* frame stride */
    s32 count; /* number of frames */
    CVector3 firstPosition; /* position of the first frame; each slot is the rest of one frame */
    ParticleEffectRelocationSlot slots[1]; /* item reference of each frame */
};

/**
 * Group of particle effect pieces.
 * @behavior Loading MUST relocate every piece up to the count.
 */
struct PieceGroup {
    s32 reservedWord; /* not read by the relocator */
    s32 count; /* number of pieces */
    Piece pieces[1]; /* the pieces */
};

/**
 * World record that owns the trigger timer queues.
 * @behavior A dispatched entry MUST move from the active to the free list.
 */
struct SceneTriggerQueueOwner {
    Shared_World world; /* model sections, routes and trigger timer lists are used */
};
/**
 * Release every active entry of owner and move it onto the spare list.
 * @behavior Every queued trigger of the owner is run, and its entries go back to the spare list for reuse.
 */
void Scene_DispatchAndRecycleQueuedTriggers(struct SceneTriggerQueueOwner *owner);

extern const f32 g_defaultEffectDirectionY;

extern s32 Match_InitParticleQuad(void);

extern void Player_StartPlayerAnimation(struct Player *animatedPlayer, s32 animationState);
#endif
