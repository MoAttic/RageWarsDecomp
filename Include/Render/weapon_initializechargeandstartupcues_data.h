#ifndef RENDER_WEAPON_INITIALIZECHARGEANDSTARTUPCUES_DATA_H
#define RENDER_WEAPON_INITIALIZECHARGEANDSTARTUPCUES_DATA_H
#include "Common/weapon_marker_and_profile_views.h"
#include "Common/player_score_table.h"
struct MatrixF;
/**
 * Effect timers of a player.
 * @behavior Weapon startup reads the five effect timers through this layout.
 */
struct PlayerEffectTimerSet {
    char pad[0x1248];
    Timer timers[5];
};
/**
 * Player view matrix of the force marker.
 * @behavior Weapon startup reads the view matrix through this layout.
 */
struct PlayerForceMarkerMatrixView {
    char pad0[0x160];
    MatrixF viewMatrix;
};
extern void Playerai_StopPrimaryAttachedSound(void *);
void Playerai_StartTransitionState(void *player, s32 transitionParameter);
#include "Common/gameplay_transition.h"
struct Player;
extern void Playerai_StartSecondaryAttachedSound(struct Player *actor, s32 soundId);
#endif
