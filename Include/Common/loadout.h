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
    /** Rest of the profile stride. @behavior Health bonus readers MUST NOT use it. */
    u8 profileStrideRemainder[0x18C];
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


extern void Playerai_StopActiveEffect(struct Shared_Effect *effect);


extern void Playerai_SetAllPlayerTimeScales(char *object, f32 timeScale);

struct PlayerHudEffect;
extern void Playerai_SetTrackedRecordValue(struct PlayerHudEffect *record, int newValue);


extern float g_playerUndefinedActorHeight;


struct GlobalState;
typedef struct GlobalState GlobalState;


struct GlobalState;
/**
 * Head of a weapon record up to its two ammo class table pointers, read as words.
 * @behavior Fire mode lookups MUST choose by the weapon action mode.
 */
struct GlobalState {
    /** Resource table of the weapon. @behavior Fire mode lookups MAY ignore it. */
    void **resource;
    /** Weapon model id. @behavior Fire mode lookups MAY ignore it. */
    u16 model;
    /** Weapon icon id. @behavior Fire mode lookups MAY ignore it. */
    u16 icon;
    /** Ammo capacity and alternate settings. @behavior Fire mode lookups MUST NOT change them. */
    s16 settings[6];
    /** Pickup availability flags. @behavior Fire mode lookups MAY ignore them. */
    u32 flags;
    /** Charge rate. @behavior Fire mode lookups MAY ignore it. */
    f32 chargeRate;
    /** Word between the rate and the tables. @behavior Fire mode lookups MUST NOT use it. */
    s32 wordBeforeClasses;
    /** Primary ammo class table, as a word. @behavior MUST be returned in action mode 1. */
    s32 primaryFireMode; /* 0x20 */
    /** Alternate ammo class table, as a word. @behavior MUST be returned in other modes. */
    s32 alternateFireMode; /* 0x24 */
};


extern float g_playerDefaultOwnerHeight;
#endif
