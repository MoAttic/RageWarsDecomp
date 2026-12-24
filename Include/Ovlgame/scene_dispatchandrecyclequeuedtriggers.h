#ifndef OVLGAME_SCENE_DISPATCHANDRECYCLEQUEUEDTRIGGERS_H
#define OVLGAME_SCENE_DISPATCHANDRECYCLEQUEUEDTRIGGERS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/trigger_and_float_value_operations.h"
#include "Common/level.h"
#include "Common/note_state.h"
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
    char pad0[0x11C0];
    s32 counts[2];
    char pad11C8[8];
    struct ItemOvlSceneDispatchSelectedEntityKinds *items[2];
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
    u32 kind;
    char pad4[0x24];
    f32 scaledValueA;
    char pad2C[4];
    f32 scaledValueB;
    f32 scaledValueC;
    char pad38[0x18];
    f32 scaledValueD;
    f32 scaledValueE;
    f32 scaledValueF;
    char pad5C[0x90];
    f32 scaledKind11ValueA;
    f32 scaledKind11ValueB;
};
/**
 * Frame of the particle effect relocation.
 * @behavior Scene loading walks the slots of the frame through this layout.
 */
struct ParticleEffectRelocationFrame {
    s32 reservedWord;
    s32 count;
    char pad8[0xC];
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
    char pad0[0x6C];
    void *modelBankData;
    char pad70[0xC];
    void *frameResourceData;
    char pad80[0x1158];
    struct EntryOvlSceneDispatchAndRecycleQueuedTriggers *active;
    char pad11DC[0x10];
    struct EntryOvlSceneDispatchAndRecycleQueuedTriggers *spare;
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
