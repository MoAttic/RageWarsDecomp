#ifndef COMMON_LOADOUT_H
#define COMMON_LOADOUT_H
#include "types.h"
#include "Common/active.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"


struct Entry190;
/**
 * A health bonus stored at the 0x190 byte stride of the saved profiles.
 * @behavior Indexing by player slot MUST step by one whole profile.
 */
struct Entry190 {
    /** Extra starting health. @behavior Human players MUST add it to their health. */
    s32 value;
    u8 padAfterValue[0x18c];
};

struct CacheResourceNode;


struct Entry190;
typedef struct Entry190 Entry190;

struct CacheResourceNode;


struct Player;

struct Player;

extern f32 Playerai_GetSequenceFade(struct Player *rampState);


extern float g_playerOwnerHeightScale;


extern int Playerai_SetPositionAndFloor(void *player, void *newPosition);

struct Context;
extern void *Playerai_GetPlayerByViewIndex(struct Context *context, u32 viewPlayerIndex);

extern void Playerai_UpdateHeldWeaponPose(void *player);


extern float g_playerNearestLiveDistanceLimit;


struct PlayerHudEffect;
extern void Playerai_StopActiveEffect(struct PlayerHudEffect *effect);


extern void Playerai_SetAllPlayerTimeScales(char *object, f32 timeScale);

struct PlayerHudEffect;
extern void Playerai_SetTrackedRecordValue(struct PlayerHudEffect *record, int newValue);


extern float g_playerUndefinedActorHeight;


extern float g_playerDefaultOwnerHeight;
#endif
