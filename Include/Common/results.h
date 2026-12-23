#ifndef COMMON_RESULTS_H
#define COMMON_RESULTS_H
#include "Common/effect_slot_pool.h"
#include "types.h"
#include "Common/level_actor.h"
extern float g_effectDefaultUpperBound;



struct SceneEffect;
typedef struct SceneEffect SceneEffect;








struct SceneEffect;
struct ActorDefinitionHeader;
/**
 * @behavior Pool entry that wraps a full level actor with previous and next list links and a counted owner reference.
 */
struct SceneEffect {
    LevelActor actor; /* +0x0, extent 0x2E8 */
    struct SceneEffect *previous; /* +0x2E8 */
    struct SceneEffect *next; /* +0x2EC */
    s32 *ref; /* +0x2F0 */
    u8 unknown2F4[4];
};

/**
 * @behavior Pool of 32 SceneEffect actors with an intrusive free list and used list, as shared by the effect pool consumers.
 */
struct CAnimPool {
    SceneEffect DynAnims[32]; /* 0x0000 */
    IntrusiveList FreeList; /* 0x5F00 */
    IntrusiveList UsedList; /* 0x5F14 */
};
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"



struct SceneEffect;
struct EffectSlotPool;





















/**
 * @behavior Resident resource chunk that begins with a width word and a count word and is followed by the byte payload.
 */
typedef struct ResidentDataChunk {
    s32 width;
    s32 count;
    u8 data[1];
} ResidentDataChunk;
#endif
