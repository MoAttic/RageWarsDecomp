#ifndef COMMON_WEAPON_MARKER_AND_PROFILE_VIEWS_H
#define COMMON_WEAPON_MARKER_AND_PROFILE_VIEWS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/gameplay_camera.h"
#include "Common/runtime_declarations.h"
#include "Common/aiprofile.h"
#include "Common/level_actor.h"
#include "Common/resident_event_handler.h"
struct WeaponFireState;


struct SharedTrackCamera;




extern float g_weaponChargeCooldownLimit;

extern float g_alternateAmmoScreenMessageDuration;

struct ObjectWeaponsNextAvailableWeapon;
typedef struct ObjectWeaponsNextAvailableWeapon ObjectWeaponsNextAvailableWeapon;

struct WeaponMarkerActorContext;
/**
 * A weapon actor as the per frame weapon update sees it.
 * @behavior The update MUST reach the owner through the actor link.
 */
struct WeaponMarkerActorContext {
    /** The actor. @behavior Its link MUST name the owning player. */
    LevelActor actor;
};

extern int g_weaponHandMirrorX;


extern float g_weaponMarkerDeltaScale;

extern void Weaponai_InitializeSwitchForSingleRound(void *actor, struct WeaponFireState *fireState);


struct ObjectWeaponsNextAvailableWeapon;
/**
 * A player as the replacement weapon search sees it.
 * @behavior The search MUST compare the second byte of each action entry.
 */
struct ObjectWeaponsNextAvailableWeapon {
    /** The player. @behavior Its selected action MUST be a valid slot. */
    Player record;
};


struct SharedTrackCamera;







extern float g_ammoCostPlayerViewMessageDuration;


struct WeaponMarkerActorContext;
typedef struct WeaponMarkerActorContext WeaponMarkerActorContext;



struct WeaponAnimationState;
/**
 * A player controller as the barrel spin updates see it.
 * @behavior Spin updates MUST set the feedback rate.
 */
struct WeaponAnimationState {
    /** The controller. @behavior Its spin rate MUST follow the held weapon. */
    Controller controller;
};

extern float g_alternateAmmoPlayerViewMessageDuration;

extern float g_weaponAlternateChargeScales[2];



extern float g_weaponAlternateFireDelayLimit;

extern float g_weaponAlternateStunLimit;
extern float g_weaponAlternateChargeCueInterval;




extern float g_weaponChargeSpinScale;



extern int g_weaponHandMirrorZ;

struct WeaponAnimationState;
typedef struct WeaponAnimationState WeaponAnimationState;




extern int g_weaponHandMirrorY;




extern float g_ammoCostScreenMessageDuration;



/**
 * A player as the red marker drawing sees it through the actor link.
 * @behavior Drawing MUST only happen while the overlay state is nonzero.
 */
typedef struct MarkerNode {
    /** The player. @behavior Its beam and dot matrices MUST be built for the frame. */
    Player record;
} MarkerNode;
/**
 * An actor as the red marker drawing receives it.
 * @behavior Its link MUST name the player that carries the marker.
 */
typedef struct MarkerActor {
    /** The actor seen as a player record. @behavior Its link MUST be non null. */
    Player record;
} MarkerActor;
extern s32 g_lightingBufferIndex;
extern struct UnitVtx g_weaponRedMarkerVertices[];
extern s32 Geometry_SetModePreset(s32);
extern void Geometry_SetCombineMode(u32);
extern void Fx_DrawRedParticleQuad(u32);

extern s32 Weapon_IsSecondarySwitchGroup(s32);

extern s32 Weaponai_CanStartFiring(void *, void *);


extern void Playerai_EndHeldAlternateFire(void *actor);
#endif
