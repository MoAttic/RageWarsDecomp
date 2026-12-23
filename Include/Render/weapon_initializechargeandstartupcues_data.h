#ifndef RENDER_WEAPON_INITIALIZECHARGEANDSTARTUPCUES_DATA_H
#define RENDER_WEAPON_INITIALIZECHARGEANDSTARTUPCUES_DATA_H
#include "Common/weapon_marker_and_profile_views.h"
#include "Common/player_score_table.h"
struct MatrixF;
/**
 * Player event counter of the force marker.
 * @behavior Weapon startup reads the event counter through this layout.
 */
struct PlayerForceMarkerCounterView {
    unsigned char padding_0[5848];
    u16 eventCounter;
};
/**
 * Player fields used by the tint blend.
 * @behavior Weapon startup reads the health and the reaction reserve through this layout.
 */
struct PlayerTintBlendStateView {
    unsigned char padding_0[1508];
    s32 health;
    unsigned char padding_5E8[3288];
    f32 reactionReserve;
};
/**
 * Effect timers of a player.
 * @behavior Weapon startup reads the five effect timers through this layout.
 */
struct PlayerEffectTimerSet {
    char pad[0x1248];
    Timer timers[5];
};
/**
 * Player fields of the alternate fire state.
 * @behavior Weapon startup reads the health and the alternate fire marker through this layout.
 */
struct PlayerAlternateFireStateView {
    unsigned char padding_0[1508];
    s32 health;
    unsigned char padding_5E8[3112];
    s32 alternateFireMarker;
    s32 alternateFireMarkerState;
};
/**
 * Player fields of the delayed damage.
 * @behavior Weapon code reads the damage state, delayed damage, its timer and the source through this layout.
 */
struct PlayerWeaponDelayStateView {
    char pad0[0x170];
    char damageState;
    char pad170[0x174 - 0x170 - sizeof(char)];
    s32 delayedDamage;
    char pad174[0x11E4 - 0x174 - sizeof(s32)];
    f32 delayedDamageTimer;
    char pad11E4[0x13E0 - 0x11E4 - sizeof(f32)];
    s32 damageSource;
};
/**
 * Player field that selects the force marker model.
 * @behavior Weapon startup reads the model selector through this layout.
 */
struct PlayerForceMarkerHandleView {
    char pad0[0x120C];
    s32 forceMarkerModelSelector;
};
/**
 * Player field of the weapon transition.
 * @behavior Weapon startup reads the transition parameter through this layout.
 */
struct PlayerWeaponTransitionParameterView {
    unsigned char padding_0[5840];
    s32 transitionParameter;
};
/**
 * Player view matrix of the force marker.
 * @behavior Weapon startup reads the view matrix through this layout.
 */
struct PlayerForceMarkerMatrixView {
    char pad0[0x160];
    MatrixF viewMatrix;
};
/**
 * Player field that holds the transform owner.
 * @behavior Weapon startup reaches the transform owner through this layout.
 */
struct PlayerForceMarkerOwnerView {
    char pad0[0x5DC];
    struct MatrixF * transformOwner;
};
/**
 * Player field of the looping sound.
 * @behavior Weapon startup reads the handle of the primary looping sound through this layout.
 */
struct PlayerLoopingSoundHandleView {
    unsigned char padding_0[4540];
    s32 primarySoundHandle;
};
/**
 * Player field of the force marker timer.
 * @behavior Weapon startup reads the remaining time through this layout.
 */
struct PlayerForceMarkerStateView {
    unsigned char padding_0[4684];
    s32 remainingTime;
};
extern void Playerai_StopPrimaryAttachedSound(void *);
void Playerai_StartTransitionState(void *player, s32 transitionParameter);
#include "Common/gameplay_transition.h"
struct Player;
extern void Playerai_StartSecondaryAttachedSound(struct Player *actor, s32 soundId);
#endif
