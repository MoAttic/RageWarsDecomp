#ifndef AI_NAV_PLAYER_H
#define AI_NAV_PLAYER_H
#include "Common/ai_behaviour_types.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct AiBehaviourTable;
struct AiController;
struct Brain;
struct CVector3_t;
struct Player;

extern void Scaled_InitPlayerState(int *state, int player);
extern void Nav_UpdateComputerPlayerStatus(struct Brain *brain);
void Scaled_ClearAuxiliaryBehaviorState(struct AiController *controller);
void Scaled_ClearNodeQueue(struct AiController *controller);
struct CVector3_t *Scaled_GetControllerPosition(struct AiController *controller);
f32 Scaled_GetScaledAggression(struct AiController *controller);
int Scaled_IsSeekingPickup(struct AiController *object);
s32 Scaled_MatchesBehaviorStateFilter(struct AiController *controller);
extern f32 Scaled_GetScaledAttackRange(struct AiController *controller);
extern s32 Scaled_HasLineOfSight(struct Player **fromRef, struct Player *target);
extern void Scaled_UpdateTargetPitch(struct Brain *);
extern f32 Scaled_GetDifficultyEngagementAdjustment(struct AiController *controller);
extern f32 Scaled_UpdateDifficultyAimJitter(void *aiController);
extern void Scaled_SetPitchFromAngle(struct AiController *controller, float amount, s32 rate);
extern void Scaled_SetBehaviorTable(struct AiController *object, struct AiBehaviourTable *value);
extern void Scaled_HandlePlayerTimeout(struct Player **brain);
extern void Nav_UpdatePlayerSteering(struct AiController *controller);
extern f32 Scaled_DistanceToNode(struct AiController *controller, s32 nodeId);
extern void Nav_SteerAlongRoute(struct AiController *controller);
extern f32 Nav_SteerTowardPoint(struct AiController *brain, struct CVector3_t *target, f32 rate, f32 offset);
extern f32 Scaled_ScaleCharacterSettingByDifficulty(struct AiController *controller);
extern s32 Scaled_SetBehaviourState(struct AiController *controller, s32 behaviourId);
void Nav_ResetPlayerState(s32 *state);
void Nav_UpdateTargetSteering(struct AiController *controller);
extern void Scaled_ResetBehaviorState(void *object);
s32 Scaled_AdvanceNodeQueue(AiController *queue);

#endif
