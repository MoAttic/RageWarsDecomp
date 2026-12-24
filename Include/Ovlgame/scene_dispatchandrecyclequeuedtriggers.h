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
 * Level fields used to dispatch triggers.
 * @behavior Trigger dispatch reads the two item counts and item tables through this layout.
 */
struct Level {
    Shared_World world;
};
/**
 * Bank of frame items.
 * @behavior Scene loading reads the count and the item references of the bank through this layout.
 */
struct SceneFrameItemBank {
    s32 reservedWord;
    s32 count;
    struct SceneFrameItemReference items[1];
};
/**
 * Definition entry with scaled values.
 * @behavior Scene loading scales the value fields of kind 1 and kind 11 entries through this layout.
 */
struct Ent {
    ActorDefinitionHeader header;
    f32 radius;
    f32 standardHeight;
    f32 baseOffset;
    s32 reservedWordA;
    f32 bodyRadius;
    f32 shadowRadius;
    f32 bodyHeight;
    f32 inactiveHeight;
    s32 reservedWordB;
    f32 territoryRadius;
    char pad40[0xC];
    s32 collisionFlags;
    f32 typeOneExtent;
    f32 typeOneExtentB;
    f32 typeOneExtentC;
    char pad5C[0x90];
    f32 kind11CollisionReach;
    f32 kind11CollisionExtent;
};
/**
 * Frame of the particle effect relocation.
 * @behavior Scene loading walks the slots of the frame through this layout.
 */
struct ParticleEffectRelocationFrame {
    s32 reservedWord;
    s32 count;
    CVector3 firstPosition;
    ParticleEffectRelocationSlot slots[1];
};
/**
 * Group of particle effect pieces.
 * @behavior Scene loading walks the pieces of the group through this layout.
 */
struct PieceGroup {
    s32 reservedWord;
    s32 count;
    Piece pieces[1];
};
/**
 * Owner of the queued triggers.
 * @behavior Trigger code reads the model bank, the frame resources and the active and spare queues through this layout.
 */
struct SceneTriggerQueueOwner {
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
