#if defined(VERSION_US_REV1)
#include "Data/rest_source_records.h"
#include "Data/Overlays/encoded_callback.h"
#include "Common/ccollisionsetup_t.h"
#include "Common/player_sequence_state.h"
#include "Common/player_action_and_pose_views.h"
#include "Ai/ai_functions.h"
#include "Ai/player.h"
#include "Sound/playerai_sequence_waits.h"

struct BodyPlayerUpdateStandingState;
struct BodyPlayerUpdateWadingState;
struct BodyPlayerUpdateFloatingState;
struct PlayerRespawnBodyView;
extern char g_defaultActorCollisionInfo[];
extern s32 g_globalGameplayFlags[];

void Player_UpdateFlyMode(void *player, void *bodyActor);
void Player_UpdateStandingState(struct SharedPlayer *player, struct BodyPlayerUpdateStandingState *body);
void Playerai_UpdateWalkingMovement(void *playerContext, void *bodyContext);
void Player_UpdateWadingState(struct SharedPlayer *player, struct BodyPlayerUpdateWadingState *body);
void Player_UpdateFloatingState(struct SharedPlayer *player, struct BodyPlayerUpdateFloatingState *body);
void Player_UpdateSwimmingState(struct SharedPlayer *player, struct SharedPlayer *body);
void Playerai_ResetPlayerAfterDeath(struct SharedPlayer *player, struct PlayerRespawnBodyView *body);
void Playerai_UpdateTravelSequence(struct Player *player, void *body);
void Playerai_UpdateHazardDamage(struct SharedPlayer *player);
void Playerai_UpdateTargetFacing(void *player, void *body);
void Player_StartMovingOnStickInput(struct SharedPlayer *player, void *bodyActor);
void Player_UpdateGroundMoveState(struct SharedPlayer *player, void *bodyActor);
void Player_BeginJump(struct Player *player, void *bodyActor);
void Player_UpdateJumpAscent(void *player, struct LevelActor *actor);
void Player_UpdateLateralLeap(void *player, struct LevelActor *actor);
void Player_UpdateFloatPose(void *playerState, struct LevelActor *actor);
void Player_ResetStunAndReleaseHandles(void *widget);
void Playerai_UpdateShortSequenceWait(void *player);
void Playerai_StartGroundDeathSequence(void *player, void *body);

/* The normal and special animation tables each end with the last state's mode flags. */
u32 g_playerNormalFinalModeFlags = 2 << 16;

/* The player reads enter, update and the collision target at offsets 0, 4 and 8.
 * Only the callbacks omit the segment bit. */
#define PLAYER_CALLBACK(fn) ((void *)ENCODED_CALLBACK_ADDRESS(fn))
PlayerActionStateRecord g_playerSpecialActionStates[47] = {
    { PLAYER_CALLBACK(Player_ZeroBodyVelocity), PLAYER_CALLBACK(Player_UpdateFlyMode),
      &g_secondaryCollisionContext[6].info, 0, 1, 2 << 16 }, /* 0 */
    { 0, PLAYER_CALLBACK(Player_UpdateFlyMode),
      &g_secondaryCollisionContext[6].info, 0, 1, 2 << 16 }, /* 1 */
    { PLAYER_CALLBACK(Player_StartMovingOnStickInput), PLAYER_CALLBACK(Player_UpdateStandingState),
      &g_secondaryCollisionContext[1].info, 0, 24100, 2 << 16 }, /* 2 */
    { PLAYER_CALLBACK(Player_EmptyHandlerAfterStartMovingOnStickInput_de), PLAYER_CALLBACK(Playerai_UpdateWalkingMovement),
      &g_secondaryCollisionContext[1].info, 0, 24105, 3 << 16 }, /* 3 */
    { PLAYER_CALLBACK(Player_EmptyHandlerBeforeUpdateGroundMoveState_de), PLAYER_CALLBACK(Player_UpdateGroundMoveState),
      &g_secondaryCollisionContext[1].info, 0, 2660, 3 << 16 }, /* 4 */
    { PLAYER_CALLBACK(Player_BeginJump), PLAYER_CALLBACK(Player_UpdateJumpAscent),
      &g_collisionSurfaceExcludedFromTraceJumpEntry, 2048, 24109, 2 << 16 }, /* 5 */
    { 0, PLAYER_CALLBACK(Player_UpdateJumpAirMotion),
      &g_collisionSurfaceExcludedFromTraceJumpEntry, 2048, 24109, 2 << 16 }, /* 6 */
    { PLAYER_CALLBACK(Player_BeginLateralLeap), PLAYER_CALLBACK(Player_UpdateLateralLeap),
      &g_secondaryCollisionContext[1].info, 0, 24109, 2 << 16 }, /* 7 */
    { 0, PLAYER_CALLBACK(Player_UpdateLeapMotion),
      &g_secondaryCollisionContext[1].info, 0, 24109, 2 << 16 }, /* 8 */
    { PLAYER_CALLBACK(Player_ClearGlobalFlagBit), PLAYER_CALLBACK(Player_UpdateWadingState),
      g_globalGameplayFlags, 128, 2210, 2 << 16 }, /* 9 */
    { PLAYER_CALLBACK(Player_ClearGlobalFlagBit), PLAYER_CALLBACK(Player_UpdateWadingState),
      g_globalGameplayFlags, 128, 2210, 3 << 16 }, /* 10 */
    { PLAYER_CALLBACK(Player_AbsorbImpact), PLAYER_CALLBACK(Player_UpdateFloatingState),
      &g_lowGravityWaterDragCollisionInfo, 64, 2210, 2 << 16 }, /* 11 */
    { PLAYER_CALLBACK(Player_AbsorbImpact), PLAYER_CALLBACK(Player_UpdateFloatingState),
      &g_lowGravityWaterDragCollisionInfo, 64, 2210, 3 << 16 }, /* 12 */
    { PLAYER_CALLBACK(Player_DampMotion), PLAYER_CALLBACK(Player_UpdateFloatPose),
      &g_collisionSurfaceExcludedFromTraceTravelEntry, 0, 24105, 2 << 16 }, /* 13 */
    { PLAYER_CALLBACK(Player_DampMotion), PLAYER_CALLBACK(Player_UpdateFloatPose),
      &g_collisionSurfaceExcludedFromTraceTravelEntry, 0, 24105, 2 << 16 }, /* 14 */
    { PLAYER_CALLBACK(Player_ResetMovementInput), PLAYER_CALLBACK(Player_UpdateSwimmingState),
      &g_supportingPlatformCollisionQuery[1].info, 256, 24104, 2 << 16 }, /* 15 */
    { PLAYER_CALLBACK(Player_ResetObjectVelocity), PLAYER_CALLBACK(Player_EmptyHandlerAfterResetObjectVelocity_de),
      &g_secondaryCollisionContext[1].info, 524288, 24100, 2 << 16 }, /* 16 */
    { PLAYER_CALLBACK(Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de), PLAYER_CALLBACK(Player_AimPreviousPositionAtReset),
      &g_secondaryCollisionContext[6].info, 1048576, 24100, 2 << 16 }, /* 17 */
    { PLAYER_CALLBACK(Playerai_ResetPlayerAfterDeath), PLAYER_CALLBACK(Player_EmptyHandlerAfterAimPreviousPositionAtReset_de),
      &g_groundFrictionCollisionInfo, 0, 0, 1 << 16 }, /* 18 */
    { PLAYER_CALLBACK(Player_ResetStunAndReleaseHandles), 0,
      g_defaultActorCollisionInfo, 0, 0, 1 << 16 }, /* 19 */
    { PLAYER_CALLBACK(Player_ResetStunFlags), PLAYER_CALLBACK(Player_EmptyHandlerAfterResetStunFlags_de),
      g_defaultActorCollisionInfo, 0, 0, 1 << 16 }, /* 20 */
    { PLAYER_CALLBACK(Playerai_BeginRoundEndWait), PLAYER_CALLBACK(Playerai_UpdateRoundEndWait),
      g_defaultActorCollisionInfo, 0, 0, 1 << 16 }, /* 21 */
    { PLAYER_CALLBACK(Playerai_StartGroundDeathSequence), PLAYER_CALLBACK(Playerai_UpdateGroundDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7000, 1 << 16 }, /* 22 */
    { PLAYER_CALLBACK(Playerai_StartQuicksandDeathSequence), PLAYER_CALLBACK(Playerai_UpdateQuicksandDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7100, 1 << 16 }, /* 23 */
    { PLAYER_CALLBACK(Playerai_StartPrimagenDeathSequence), PLAYER_CALLBACK(Playerai_UpdatePrimagenDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7101, 1 << 16 }, /* 24 */
    { PLAYER_CALLBACK(Playerai_StartExplosiveDeathSequence), PLAYER_CALLBACK(Playerai_UpdateExplosiveDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7200, 1 << 16 }, /* 25 */
    { PLAYER_CALLBACK(Playerai_StartImpalementDeathSequence), PLAYER_CALLBACK(Playerai_UpdateImpalementDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7201, 1 << 16 }, /* 26 */
    { PLAYER_CALLBACK(Playerai_StartLavaDeathSequence), PLAYER_CALLBACK(Playerai_UpdateLavaDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7400, 1 << 16 }, /* 27 */
    { PLAYER_CALLBACK(Playerai_StartDisabledCrawlDeathSequence), PLAYER_CALLBACK(Playerai_UpdateCrawlDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7005, 1 << 16 }, /* 28 */
    { PLAYER_CALLBACK(Playerai_StartRunningDeathSequence), PLAYER_CALLBACK(Playerai_UpdateRunningDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7500, 1 << 16 }, /* 29 */
    { PLAYER_CALLBACK(Playerai_StartBackwardMovingDeathSequence), PLAYER_CALLBACK(Playerai_UpdateBackwardMovingDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7505, 1 << 16 }, /* 30 */
    { PLAYER_CALLBACK(Playerai_StartViewSavingDrowningDeathSequence), PLAYER_CALLBACK(Playerai_UpdateDrowningDeathSequenceWait),
      &g_supportingPlatformCollisionQuery[4].info, 0, 7020, 1 << 16 }, /* 31 */
    { PLAYER_CALLBACK(Playerai_StartFallingDeathSequence), PLAYER_CALLBACK(Playerai_UpdateFallingDeathSequenceWait),
      &g_supportingPlatformCollisionQuery[4].info, 0, 7010, 1 << 16 }, /* 32 */
    { PLAYER_CALLBACK(Playerai_StartClimbingDeathSequence), PLAYER_CALLBACK(Playerai_UpdateClimbingDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7011, 1 << 16 }, /* 33 */
    { PLAYER_CALLBACK(Playerai_RequestLifeRegenerationTrack), 0,
      &g_groundFrictionCollisionInfo, 0, 0, 1 << 16 }, /* 34 */
    { PLAYER_CALLBACK(Playerai_InitializeActorModelEffect), PLAYER_CALLBACK(Playerai_UpdateTravelSequence),
      &g_collisionSurfaceExcludedFromTraceTravelEntry, 0, 24109, 1 << 16 }, /* 35 */
    { PLAYER_CALLBACK(Playerai_ClearPlayerWeaponLock), PLAYER_CALLBACK(Playerai_EnterMovingSequenceState),
      &g_portalDefaultCollisionQueryTail, 32768, 24105, 2 << 16 }, /* 36 */
    { PLAYER_CALLBACK(Playerai_ResetPlayerWeaponLock), PLAYER_CALLBACK(Playerai_EnterStoppedSequenceState),
      &g_portalDefaultCollisionQueryTail, 32768, 24105, 3 << 16 }, /* 37 */
    { PLAYER_CALLBACK(Playerai_OffsetActorForForceMarker), PLAYER_CALLBACK(Playerai_UpdateHazardDamage),
      &g_secondaryCollisionContext[1].info, 0, 9200, 2 << 16 }, /* 38 */
    { PLAYER_CALLBACK(Playerai_NoopRoundEndWaitFirst_de), PLAYER_CALLBACK(Playerai_UpdateTargetFacing),
      &g_secondaryCollisionContext[1].info, 0, 24100, 2 << 16 }, /* 39 */
    { PLAYER_CALLBACK(Playerai_NoopRoundEndWaitSecond_de), PLAYER_CALLBACK(Playerai_UpdateRoundEndViewAngles),
      &g_secondaryCollisionContext[1].info, 0, 24100, 2 << 16 }, /* 40 */
    { PLAYER_CALLBACK(Playerai_NoopRoundEndViewAngles_de), PLAYER_CALLBACK(Playerai_UpdateShortSequenceWait),
      &g_secondaryCollisionContext[1].info, 0, 7043, 2 << 16 }, /* 41 */
    { PLAYER_CALLBACK(Playerai_StartSwimmingChestbursterDeathSequence), PLAYER_CALLBACK(Playerai_UpdateSwimmingChestbursterDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7044, 1 << 16 }, /* 42 */
    { PLAYER_CALLBACK(Playerai_StartRaptorChestbursterDeathSequence), PLAYER_CALLBACK(Playerai_UpdateRaptorChestbursterDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7045, 1 << 16 }, /* 43 */
    { PLAYER_CALLBACK(Playerai_StartSwimmingRaptorChestbursterDeathSequence), PLAYER_CALLBACK(Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait),
      &g_groundFrictionCollisionInfo, 0, 7046, 1 << 16 }, /* 44 */
    { PLAYER_CALLBACK(Playerai_NoopBastilleSquatStart), PLAYER_CALLBACK(Playerai_NoopBastilleSquatUpdate),
      &g_secondaryCollisionContext[1].info, 0, 23300, 2 << 16 }, /* 45 */
    { PLAYER_CALLBACK(Playerai_SetRunEndFlag), PLAYER_CALLBACK(Playerai_UpdateRunEndTransition),
      &g_secondaryCollisionContext[1].info, 0, 23301, 2 << 16 }, /* 46 */
};
#undef PLAYER_CALLBACK

s16 g_playerStateDialogGroups[12] = { 0, 299, 299, 299, 299, 299, 299, 299, 299, 299, 299, 0 };
f32 g_hudDialogSpriteOffset = -0.25f;
#endif
