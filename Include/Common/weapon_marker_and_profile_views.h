#ifndef COMMON_WEAPON_MARKER_AND_PROFILE_VIEWS_H
#define COMMON_WEAPON_MARKER_AND_PROFILE_VIEWS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/gameplay_camera.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
struct WeaponFireState;
struct WeaponMarkerControllerView;
/**
 * @behavior Partial view of a weapon marker controller with its callback owner and two remaining time counters.
 */
struct WeaponMarkerControllerView {
    char pad0[0x30];
    void * callback_owner;
    char pad30[0x130 - 0x30 - sizeof(void*)];
    f32 timeRemainingB;
    char pad130[0x148 - 0x130 - sizeof(f32)];
    f32 timeRemainingA;
};



struct WeaponHandOffsetView;
typedef struct WeaponHandOffsetView WeaponHandOffsetView;


union PlayerProfileOwnerReference;
/**
 * @behavior Owner reference stored as a raw address word or read as a character pointer.
 */
union PlayerProfileOwnerReference {
    s32 address;
    char * pointer;
};

union PlayerProfileOwnerReference;
typedef union PlayerProfileOwnerReference PlayerProfileOwnerReference;

struct PlayerProfileWeaponView;
/**
 * @behavior Partial view of a player profile exposing the camera owner reference at 0x5D8 and the selected action at 0x62E.
 */
struct PlayerProfileWeaponView {
    char pad0[0x5DC];
    PlayerProfileOwnerReference camera;
    char pad5DC[0x62E - 0x5DC - sizeof(PlayerProfileOwnerReference)];
    s16 selectedAction;
};


extern float g_weaponChargeCooldownLimit;

extern float g_alternateAmmoScreenMessageDuration;

struct ObjectWeaponsNextAvailableWeapon;
typedef struct ObjectWeaponsNextAvailableWeapon ObjectWeaponsNextAvailableWeapon;

struct WeaponMarkerActorContext;
/**
 * @behavior Partial view of an actor context exposing a state flag byte and the owner pointer at offset 0x1D8.
 */
struct WeaponMarkerActorContext {
    char pad0[0x1];
    u8 stateFlag;
    char pad1[0x1D8 - 0x1 - sizeof(u8)];
    void * owner;
};

extern int g_weaponHandMirrorX;


extern float g_weaponMarkerDeltaScale;

struct WeaponMarkerCallbackView;
/**
 * @behavior Partial view of a weapon marker exposing its two argument callback pointer at offset 0x5C.
 */
struct WeaponMarkerCallbackView {
    unsigned char padding_0[92];
    void (*callback)(void *, void *);
};

extern void Weaponai_InitializeSwitchForSingleRound(void *actor, struct WeaponFireState *fireState);


struct ObjectWeaponsNextAvailableWeapon;
/**
 * @behavior Partial view of a player weapon inventory with 43 weapon values at offset 0x603 and the selected weapon index.
 */
struct ObjectWeaponsNextAvailableWeapon {
    s8 pad603[0x603];
    s8 values[43];
    s16 selected;
};


struct WeaponHandOffsetView;
/**
 * @behavior Partial view of a weapon exposing its hand offset vector at offset 0x38.
 */
struct WeaponHandOffsetView {
    unsigned char padding_0[56];
    CVector3 handOffset;
};

struct PlayerProfileWeaponView;
typedef struct PlayerProfileWeaponView PlayerProfileWeaponView;


struct WeaponMarkerActorView;
typedef struct WeaponMarkerActorView WeaponMarkerActorView;

struct WeaponMarkerControllerView;
typedef struct WeaponMarkerControllerView WeaponMarkerControllerView;


struct WeaponMarkerActorView;
/**
 * @behavior Partial view of a player actor exposing selected action, pose, weapon, recenter suppression, cooldown and reaction flags.
 */
struct WeaponMarkerActorView {
    char pad0[0x62E];
    s16 selectedAction;
    char pad62E[0x650 - 0x62E - sizeof(s16)];
    s16 pose;
    char pad650[0x770 - 0x650 - sizeof(s16)];
    s16 weapon;
    char pad770[0x7E8 - 0x770 - sizeof(s16)];
    s32 recenterSuppressed;
    char pad7E8[0x11D8 - 0x7E8 - sizeof(s32)];
    f32 cooldown;
    char pad11D8[0x122C - 0x11D8 - sizeof(f32)];
    s32 reactionFlags;
};

extern float g_ammoCostPlayerViewMessageDuration;


struct WeaponMarkerActorContext;
typedef struct WeaponMarkerActorContext WeaponMarkerActorContext;



struct WeaponAnimationState;
/**
 * @behavior Partial view of a weapon animation exposing its playback speed at offset 0x168.
 */
struct WeaponAnimationState {
    char pad0[0x168];
    f32 speed;
};

extern float g_alternateAmmoPlayerViewMessageDuration;

extern float g_weaponAlternateChargeScales[2];



extern float g_weaponAlternateFireDelayLimit;

extern float g_weaponAlternateStunLimit;
extern float g_weaponAlternateChargeCueInterval;




extern float g_weaponChargeSpinScale;

struct PlayerProfileAttachmentView;
typedef struct PlayerProfileAttachmentView PlayerProfileAttachmentView;


extern int g_weaponHandMirrorZ;

struct WeaponMarkerCallbackView;
typedef struct WeaponMarkerCallbackView WeaponMarkerCallbackView;

struct WeaponAnimationState;
typedef struct WeaponAnimationState WeaponAnimationState;




extern int g_weaponHandMirrorY;

struct PlayerProfileAttachmentView;
/**
 * @behavior Partial view of an attachment exposing its scale vector at offset 0x50 and its owner pointer at 0x1D8.
 */
struct PlayerProfileAttachmentView {
    char pad0[0x50];
    CVector3 scale;
    char pad50[0x1D8 - 0x50 - sizeof(CVector3)];
    char * owner;
};



extern float g_ammoCostScreenMessageDuration;



/**
 * @behavior Marker node with an active flag, an extra word and matrix sets used to draw weapon markers.
 */
typedef struct MarkerNode { u8 pad0[0x1214]; s32 active; u8 pad1218[0x264]; s32 extra; u32 matrices[4][16], extraMatrices[4][16]; } MarkerNode;
/**
 * @behavior Partial view of an actor exposing its marker node pointer at offset 0x1D8.
 */
typedef struct MarkerActor { u8 pad0[0x1D8]; MarkerNode *node; } MarkerActor;
extern s32 g_lightingBufferIndex;
extern struct UnitVtx g_weaponRedMarkerVertices[];
extern s32 Geometry_SetModePreset(s32);
extern void Geometry_SetCombineMode(u32);
extern void Fx_DrawRedParticleQuad(u32);

extern s32 Weapon_IsSecondarySwitchGroup(s32);

extern s32 Weaponai_CanStartFiring(void *, void *);


extern void Playerai_EndHeldAlternateFire(void *actor);
#endif
