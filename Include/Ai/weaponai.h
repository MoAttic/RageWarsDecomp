#ifndef AI_WEAPONAI_H
#define AI_WEAPONAI_H
#include "types.h"
#include "Common/measured_storage.h"
#include "Common/weapon_marker_and_profile_views.h"
#include "Weapons/weapon_switch_actions.h"

/** Actor flag bits set while an AI controller drives the actor. */
#define ACTOR_FLAGS_AI_DRIVEN 0x300000
/** Player input bit held while the fire button is down. */
#define PLAYER_INPUT_FIRE 0x2000
/** Weapon flag bit that stops the weapon from requesting its default action state. */
#define WEAPON_FLAG_HOLD_ACTION 0x400
/** Actor states requested for a single shot and for repeating fire. */
#define ACTOR_STATE_FIRE_SINGLE 4
#define ACTOR_STATE_FIRE_REPEAT 8
/** Weapon fire modes: one shot per trigger pull, or repeating fire. */
#define WEAPON_FIRE_MODE_SINGLE 1
#define WEAPON_FIRE_MODE_REPEAT 2

struct Shared_Actor;
struct WeaponFireState;
extern u8 *g_weaponLockedNoticeTextEu[];

extern u8 *g_weaponLockedNoticeTextEuX[];

/* Measured 4-byte access; storage view, complete object unknown. */
/**
 * The alternate fire flag word of a weapon player.
 * @behavior Alternate fire code reads the flag word through this layout.
 */
struct WeaponAlternateFireFlagsView { unsigned char padding[1708]; s32 value; };
/* Measured 4-byte access; storage view, complete object unknown. */
/**
 * The level value used when a weapon trigger is released.
 * @behavior Released fire code reads the level value through this layout.
 */
struct WeaponReleasedFireLevelView { unsigned char padding[64]; f32 value; };

extern void Weaponai_DecaySpinAndActivateEffect(struct Shared_Actor *actor, struct WeaponFireState *weapon);

extern void Weaponai_ForwardActorStateRequest(void *actor, void *stateController, s32 action);
struct LevelActor;
struct Dest;
extern void Weaponai_UpdateChargeAndRepeatCue(struct LevelActor *actor, struct Dest *attack);
#endif
