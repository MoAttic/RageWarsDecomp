#ifndef COMMON_LOADOUT_H
#define COMMON_LOADOUT_H
#include "types.h"
#include "Common/active.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
struct PlayerSequenceFadeView;
struct Shared_Effect;
struct TrackedRecordValueView;
struct Loadout;
/**
 * @behavior Describes a weapon loadout and exposes the per-weapon ammo capacity table at offset 0x108.
 */
struct Loadout {
    char pad0[0x108];
    int capacity[1];
};
struct Loadout;
struct PlayerWeaponsGetAmmoCapacity;
/**
 * @behavior Player view used when looking up ammo capacity, exposing the loadout pointer, character index and bot flag.
 */
struct PlayerWeaponsGetAmmoCapacity {
    char pad0[0x18];
    struct Loadout *loadout;
    char pad1C[0x5D4 - 0x1C];
    int character;
    char pad5D8[0x1450 - 0x5D8];
    int isBot;
};



struct Entry190;
/**
 * @behavior Table entry of 0x190 bytes whose first word holds an integer value and whose remainder is opaque.
 */
struct Entry190 {
    s32 value;
    u8 pad[0x18C];
};

struct CacheResourceNode;


struct PlayerViewRenderListNode;
/**
 * @behavior Linked list node for a player view, carrying the model kind, the view pointer and the next node.
 */
struct PlayerViewRenderListNode {
    char pad0[0xE4];
    u16 modelKind;
    char padE4[0x5DC - 0xE4 - sizeof(u16)];
    void * view;
    char pad5DC[0x16E0 - 0x5DC - sizeof(void*)];
    void * next;
};

struct PlayerHealthDefinitionView;
/**
 * @behavior Player view exposing the health definition pointer, player index, options pointer and computer controlled flag.
 */
struct PlayerHealthDefinitionView {
    char pad0[0x18];
    void * definition;
    char pad18[0x5D4 - 0x18 - sizeof(void*)];
    s32 playerIndex;
    char pad5D4[0x5D8 - 0x5D4 - sizeof(s32)];
    char * options;
    char pad5D8[0x1450 - 0x5D8 - sizeof(char*)];
    s32 computerControlled;
};


struct Entry190;
typedef struct Entry190 Entry190;

struct CacheResourceNode;


struct PlayerSequenceFadeView;
typedef struct PlayerSequenceFadeView PlayerSequenceFadeView;

struct PlayerSequenceFadeView;
/**
 * @behavior Player view exposing the sequence fade value at offset 0x840 and its override flag.
 */
struct PlayerSequenceFadeView {
    char pad0[0x840];
    f32 value;
    char pad844[4];
    s32 override;
};

extern f32 Playerai_GetSequenceFade(struct PlayerSequenceFadeView *rampState);

struct PlayerViewListNode;
/**
 * @behavior Linked list node for a player, carrying the view pointer and the next node pointer.
 */
struct PlayerViewListNode {
    char pad0[0x5DC];
    void * view;
    char pad5DC[0x16E0 - 0x5DC - sizeof(void*)];
    void * next;
};


struct IntegerStateD4;
typedef struct IntegerStateD4 IntegerStateD4;



extern float g_playerOwnerHeightScale;

struct PlayerWeaponsGetAmmoCapacity;
typedef struct PlayerWeaponsGetAmmoCapacity PlayerWeaponsGetAmmoCapacity;


struct Node_Weapons_EndRound;
/**
 * @behavior Linked list node of a player used at round end, holding the weapon state pointer and the round end timer.
 */
struct Node_Weapons_EndRound {
    u8 pad0[0x5D8];
    u8 *state;
    u8 pad5DC[0x280];
    s32 roundEndTimer;
    u8 pad860[0xE80];
    struct Node_Weapons_EndRound *next;
};



struct IntegerStateD4;
/**
 * @behavior State block whose word at offset 0xD0 is cleared to reset an integer value.
 */
struct IntegerStateD4 {
    unsigned char padding_0[208];
    s32 clearedWord;
};


struct PlayerTimeScaleListNode;
/**
 * @behavior Linked list node of a player holding its time scale factor at offset 0x670 and the next node pointer.
 */
struct PlayerTimeScaleListNode {
    char pad0[0x670];
    f32 timeScale;
    char pad670[0x16E0 - 0x670 - sizeof(f32)];
    char * next;
};

extern int Playerai_SetPositionAndFloor(void *player, void *newPosition);

struct Context;
extern void *Playerai_GetPlayerByViewIndex(struct Context *context, u32 viewPlayerIndex);

extern void Playerai_UpdateHeldWeaponPose(void *player);



struct TrackedRecordValueView;
typedef struct TrackedRecordValueView TrackedRecordValueView;

extern float g_playerNearestLiveDistanceLimit;




extern void Playerai_StopActiveEffect(struct Shared_Effect *effect);


extern void Playerai_SetAllPlayerTimeScales(char *object, f32 timeScale);

extern void Playerai_SetTrackedRecordValue(struct TrackedRecordValueView *record, int newValue);




extern float g_playerUndefinedActorHeight;



struct Node_Weapons_EndRound;
typedef struct Node_Weapons_EndRound Node_Weapons_EndRound;

struct GlobalState;
typedef struct GlobalState GlobalState;




struct PlayerPositionListNode;
typedef struct PlayerPositionListNode PlayerPositionListNode;


struct TrackedRecordValueView;
/**
 * @behavior Record view exposing a tracked integer value at offset 0x4 and its repeated copy at offset 0xB4.
 */
struct TrackedRecordValueView {
    char pad0[0x4];
    int value;
    char pad4[0xB4 - 0x4 - sizeof(int)];
    int repeatedValue;
};








struct PlayerHealthDefinitionView;
typedef struct PlayerHealthDefinitionView PlayerHealthDefinitionView;


struct PlayerViewListNode;
typedef struct PlayerViewListNode PlayerViewListNode;

struct PlayerViewRenderListNode;
typedef struct PlayerViewRenderListNode PlayerViewRenderListNode;

struct GlobalState;
/**
 * @behavior Global weapon state holding the primary and alternate fire modes and the restriction flags.
 */
struct GlobalState {
    u8 pad0[0x1C];
    s32 reservedWordFirst;
    s32 primaryFireMode;
    s32 alternateFireMode;
    s32 reservedWordSecond;
    u8 pad2C[0x28];
    s32 restricted; /* 0x54 */
    u8 pad58[0x10];
    s32 restrictionActive; /* 0x68 */
};

struct Node_Weapons_EndRound;

struct PlayerTimeScaleListNode;
typedef struct PlayerTimeScaleListNode PlayerTimeScaleListNode;

struct PlayerPositionListNode;
/**
 * @behavior Linked list node of a player holding its X, Y and Z position and the next node pointer.
 */
struct PlayerPositionListNode {
    char pad0[0x8];
    f32 positionX;
    char pad8[0xC - 0x8 - sizeof(f32)];
    f32 positionY;
    char padC[0x10 - 0xC - sizeof(f32)];
    f32 positionZ;
    char pad10[0x16E0 - 0x10 - sizeof(f32)];
    void * next;
};

extern float g_playerDefaultOwnerHeight;
#endif
