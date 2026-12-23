#ifndef COMMON_PLAYER_SEQUENCE_STATE_H
#define COMMON_PLAYER_SEQUENCE_STATE_H
struct SharedPlayer;
#ifndef COMMON_INTEGERSTATE244_DECLARATIONS_H
#define COMMON_INTEGERSTATE244_DECLARATIONS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/gameplay_transition.h"
#include "Common/libsn_and_resident_callbacks.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#include "Ai/Player/player_placeplayerforround.h"
struct PlayerSequenceRunEndStateView;
typedef struct PlayerSequenceRunEndStateView PlayerSequenceRunEndStateView;



struct Player1680;
struct Player;
struct TransientDamagePlayerView;
struct TransientPlayerDamagePacket;
extern void Playerai_NoopRoundEndViewAngles_de(void);

extern void Playerai_SetRunEndFlag(struct SharedPlayer *player);


extern void Player_AimPreviousPositionAtReset(void *aimPlayerState);

extern void Player_EmptyHandlerAfterResetStunAndReleaseHandles_de(void);


extern float g_playerLateralLeapVerticalSpeed;





extern float g_playerRunEndTransitionDelay;


extern void Playerai_NoopBastilleSquatStart(void);

extern float g_playerShortSequenceWaitLimit;

extern float g_playerFloatPoseMinimumDuration;






extern float g_playerMotionDamping;

extern float g_playerLateralLeapInitialVerticalSpeed;

extern float g_playerFloatForwardAnimationThreshold;

extern float g_playerLateralLeapDuration;





struct PlayerSequenceRunEndStateView;
/**
 * @behavior Overlays a player record to expose the burst request and the action flag frame counter used at the end of a run.
 */
struct PlayerSequenceRunEndStateView {
    unsigned char padding_0[572];
    s32 burstRequest;
    s32 actionFlagFrames;
};

extern float g_playerLateralLeapNegativeInputSpeed;

extern void Player_ClearGlobalFlagBit(void);


extern void Player_EmptyHandlerAfterAimPreviousPositionAtReset_de(void);


extern void Playerai_NoopRoundEndWaitSecond_de(void);




extern float g_playerRunEndModelScale;


extern void Player_EmptyHandlerAfterResetStunFlags_de(void);

extern void Playerai_NoopBastilleSquatUpdate(void);



extern void Player_EmptyHandlerAfterStartMovingOnStickInput_de(void);


extern float g_playerLateralLeapPositiveInputSpeed;

struct PlayerStrafeVelocityView;
typedef struct PlayerStrafeVelocityView PlayerStrafeVelocityView;


extern void Player_EmptyHandlerBeforeUpdateGroundMoveState_de(void);

extern void Player_ResetStunFlags(void *actorState);




extern void Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de(void);



extern float g_playerFloatReverseAnimationThreshold;


struct PlayerStrafeVelocityView;
/**
 * @behavior Overlays a player record to expose its strafe velocity at offset 1700 and its lateral leap speed.
 */
struct PlayerStrafeVelocityView {
    unsigned char padding_0[1700];
    f32 strafe;
    unsigned char padding_6A8[28];
    f32 lateralLeapSpeed;
};









extern float g_playerJumpInitialSpeedScale;

extern void Player_EmptyHandlerAfterResetObjectVelocity_de(void);

extern void Playerai_NoopRoundEndWaitFirst_de(void);

extern void Graphu64_EaseValueToward(f32 *value, f32 target, f32 rate);
extern void Player_UpdateLeapMotion(s32 player, s32 body);


struct PlayerSequenceActorView;
extern void Playerai_TryStartPlayerSequence(struct PlayerSequenceActorView *a, void *b, int c);




#endif
extern s32 Playerai_GetWeaponAmmo(void *actor, s32 weaponId);
extern s32 Playerai_GetWeaponClassId(struct Player *player, s32 weaponId);
extern void Playerai_BuildEyeMarkerTransform(struct Player1680 *player);
extern void Playerai_DrawHudSprite1FC(char *player, char *view);
extern void Playerai_DrawHudSprite201(char *player, char *view);
extern void Playerai_UpdateReactionReserve(void *player);
#endif
