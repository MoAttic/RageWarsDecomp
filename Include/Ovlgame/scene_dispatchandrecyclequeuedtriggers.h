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
    /** The world record. @behavior Both record arrays and their counts MUST be read from it. */
    Shared_World world;
};

/**
 * Bank of frame item references.
 * @behavior Indexes outside 0 to count minus 1 MUST resolve to null.
 */
struct SceneFrameItemBank {
    /** Byte size of one item, as the set header stores it. @behavior The resolver MUST NOT read it. */
    s32 stride;
    /** Number of items. @behavior Indexes MUST stay below it. */
    s32 count;
    /** The items. @behavior Frames MUST point into this array. */
    struct SceneFrameItemReference items[1];
};

/**
 * Actor definition record scaled after unpacking.
 * @behavior Loading MUST scale the kind 1 and kind 11 dimensions exactly once. Unnamed spans are padding here.
 */
struct Ent {
    /** Common definition header. @behavior Its kind MUST select what is scaled. */
    ActorDefinitionHeader header;
    /** Radius of scalar radius kinds. @behavior Scaling MUST NOT change it. */
    f32 radius;
    /** Standing height. @behavior Scaling MUST NOT change it. */
    f32 standardHeight;
    /** Vertical base offset. @behavior Scaling MUST NOT change it. */
    f32 baseOffset;
    char pad24[0x4];
    /** Body radius of kind 1. @behavior Loading MUST scale it once. */
    f32 bodyRadius;
    /** Shadow radius. @behavior Scaling MUST NOT change it. */
    f32 shadowRadius;
    /** Body height of kind 1. @behavior Loading MUST scale it once. */
    f32 bodyHeight;
    /** Inactive height of kind 1. @behavior Loading MUST scale it once. */
    f32 inactiveHeight;
    char pad38[0x4];
    /** Territory radius. @behavior Scaling MUST NOT change it. */
    f32 territoryRadius;
    char pad40[0xC];
    /** Definition flags. @behavior Scaling MUST NOT change them. */
    s32 collisionFlags;
    /** First extent of kind 1. @behavior Loading MUST scale it once. */
    f32 typeOneExtent;
    /** Second extent of kind 1. @behavior Loading MUST scale it once. */
    f32 typeOneExtentB;
    /** Third extent of kind 1. @behavior Loading MUST scale it once. */
    f32 typeOneExtentC;
    char pad5C[0x90];
    /** Collision reach of kind 11. @behavior Loading MUST scale it once. */
    f32 kind11CollisionReach;
    /** Collision extent of kind 11. @behavior Loading MUST scale it once. */
    f32 kind11CollisionExtent;
};

/**
 * Point set of a route whose frames carry item references.
 * @behavior Loading MUST replace each item index with a bank pointer or null.
 */
struct ParticleEffectRelocationFrame {
    /** Byte size of one frame. @behavior MUST match the step from one frame to the next. */
    s32 stride;
    /** Number of frames. @behavior Loading MUST visit this many. */
    s32 count;
    /** Position of the first frame. @behavior Each slot holds the rest of one frame. */
    CVector3 firstPosition;
    /** Item reference of each frame. @behavior Loading MUST replace each index with a pointer or null. */
    ParticleEffectRelocationSlot slots[1];
};

/**
 * Group of particle effect pieces.
 * @behavior Loading MUST relocate every piece up to the count.
 */
struct PieceGroup {
    /** Byte size of one piece, as the set header stores it. @behavior The relocator MUST NOT read it. */
    s32 stride;
    /** Number of pieces. @behavior Loading MUST visit this many. */
    s32 count;
    /** The pieces. @behavior Their section offsets MUST be turned into addresses. */
    Piece pieces[1];
};

/**
 * World record that owns the trigger timer queues.
 * @behavior A dispatched entry MUST move from the active to the free list.
 */
struct SceneTriggerQueueOwner {
    /** The world record. @behavior Its model sections, routes and trigger timer lists are used. */
    Shared_World world;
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
