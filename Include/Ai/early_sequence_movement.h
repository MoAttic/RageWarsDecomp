#ifndef AI_EARLY_SEQUENCE_MOVEMENT_H
#define AI_EARLY_SEQUENCE_MOVEMENT_H

#include "Ai/early_movement.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Callbacks and collision data of the earlier stun, death, travel and sequence states. */
extern const u32 g_earlyResetStunFlags[];
extern const u32 g_earlyEmptyAfterReset[];
extern const u32 g_earlyResetStunAndReleaseHandles[];
extern const u32 g_earlyBeginRoundEndWait[];
extern const u32 g_earlyUpdateRoundEndWait[];
extern const u32 g_earlyStartGroundDeath[];
extern const u32 g_earlyWaitGroundDeath[];
extern const u32 g_earlyStartQuicksandDeath[];
extern const u32 g_earlyWaitQuicksandDeath[];
extern const u32 g_earlyStartPrimagenDeath[];
extern const u32 g_earlyWaitPrimagenDeath[];
extern const u32 g_earlyStartExplosiveDeath[];
extern const u32 g_earlyWaitExplosiveDeath[];
extern const u32 g_earlyStartImpalementDeath[];
extern const u32 g_earlyWaitImpalementDeath[];
extern const u32 g_earlyStartLavaDeath[];
extern const u32 g_earlyWaitLavaDeath[];
extern const u32 g_earlyStartCrawlDeath[];
extern const u32 g_earlyWaitCrawlDeath[];
extern const u32 g_earlyStartRunningDeath[];
extern const u32 g_earlyWaitRunningDeath[];
extern const u32 g_earlyStartBackwardDeath[];
extern const u32 g_earlyWaitBackwardDeath[];
extern const u32 g_earlyStartDrowningDeath[];
extern const u32 g_earlyWaitDrowningDeath[];
extern const u8 g_earlyDrowningAndFallingCollision[];
extern const u32 g_earlyStartFallingDeath[];
extern const u32 g_earlyWaitFallingDeath[];
extern const u32 g_earlyStartClimbingDeath[];
extern const u32 g_earlyWaitClimbingDeath[];
extern const u32 g_earlyInitializeModelEffect[];
extern const u32 g_earlyUpdateTravel[];
extern const u32 g_earlyClearWeaponLock[];
extern const u32 g_earlyStartMovingSequence[];
extern const u8 g_earlySequenceCollision[];
extern const u32 g_earlyResetWeaponLock[];
extern const u32 g_earlyStartStoppedSequence[];
extern const u32 g_earlyOffsetForForceMarker[];
extern const u32 g_earlyHazardDamage[];
extern const u32 g_earlyStartFacing[];
extern const u32 g_earlyUpdateFacing[];
extern const u32 g_earlyStartRoundView[];
extern const u32 g_earlyUpdateRoundView[];
extern const u32 g_earlyStartChestburster[];
extern const u32 g_earlyWaitChestburster[];
extern const u32 g_earlyStartSwimmingChestburster[];
extern const u32 g_earlyWaitSwimmingChestburster[];
extern const u32 g_earlyStartRaptorChestburster[];
extern const u32 g_earlyWaitRaptorChestburster[];
extern const u32 g_earlyStartSwimmingRaptorChestburster[];
extern const u32 g_earlyWaitSwimmingRaptorChestburster[];
extern const u32 g_earlyStartTransitionBeforeRunEnd[];
extern const u32 g_earlyUpdateTransitionBeforeRunEnd[];
extern const u32 g_earlySetRunEndFlag[];
extern const u32 g_earlyUpdateRunEndTransition[];
extern const u32 g_earlyRequestRegeneration[];
extern const u32 g_earlyStartRequestCinemaTrack[];
extern const u32 g_earlyRequestCinemaTrack[];
#endif

#endif
