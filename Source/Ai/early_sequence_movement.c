#include "Ai/early_movement.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Stun, death and sequence states complete the two earlier player tables.
 * The EU build stores four entry labels in separate sections. */
extern const u8 g_earlyDefaultCollision[];
extern const u32 g_earlyResetStunFlags[];
extern const u32 g_earlyEmptyAfterReset[];
extern const u32 g_earlyResetStunAndReleaseHandles[];
extern const u32 g_earlyBeginRoundEndWait[];
extern const u32 g_earlyUpdateRoundEndWait[];
extern const u32 g_earlyStartGroundDeath[];
extern const u32 g_earlyWaitGroundDeath[];
extern const u8 g_earlyDeathCollision[];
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
extern const u8 g_earlyTravelCollision[];
extern const u32 g_earlyClearWeaponLock[];
extern const u32 g_earlyStartMovingSequence[];
extern const u8 g_earlySequenceCollision[];
extern const u32 g_earlyResetWeaponLock[];
extern const u32 g_earlyStartStoppedSequence[];
extern const u32 g_earlyOffsetForForceMarker[];
extern const u32 g_earlyHazardDamage[];
extern const u8 g_earlyGroundCollision[];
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

#if defined(VERSION_EU)
const u32 *const g_earlyStunEnter = g_earlyResetStunAndReleaseHandles;
#endif

const struct {
    const u32 *update;
    const u8 *collision;
    EarlyMovementSettings settings;
    EarlyMovementRow following[1];
} g_earlyStunAndReset = {
    0, g_earlyDefaultCollision,
    { 0, 0, 1, 0 },
    {
        { { g_earlyResetStunFlags, g_earlyEmptyAfterReset, g_earlyDefaultCollision }, { 0, 0, 1, 0 } },
    },
};

const EarlyMovementTargets g_earlyRoundEndTargets = { g_earlyBeginRoundEndWait, g_earlyUpdateRoundEndWait, g_earlyDefaultCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[12];
} g_earlyDeathStates = {
    { 0, 0, 1, 0 },
    {
        { { g_earlyStartGroundDeath, g_earlyWaitGroundDeath, g_earlyDeathCollision }, { 0, 7000, 1, 0 } },
        { { g_earlyStartQuicksandDeath, g_earlyWaitQuicksandDeath, g_earlyDeathCollision }, { 0, 7100, 1, 0 } },
        { { g_earlyStartPrimagenDeath, g_earlyWaitPrimagenDeath, g_earlyDeathCollision }, { 0, 7101, 1, 0 } },
        { { g_earlyStartExplosiveDeath, g_earlyWaitExplosiveDeath, g_earlyDeathCollision }, { 0, 7200, 1, 0 } },
        { { g_earlyStartImpalementDeath, g_earlyWaitImpalementDeath, g_earlyDeathCollision }, { 0, 7201, 1, 0 } },
        { { g_earlyStartLavaDeath, g_earlyWaitLavaDeath, g_earlyDeathCollision }, { 0, 7400, 1, 0 } },
        { { g_earlyStartCrawlDeath, g_earlyWaitCrawlDeath, g_earlyDeathCollision }, { 0, 7005, 1, 0 } },
        { { g_earlyStartRunningDeath, g_earlyWaitRunningDeath, g_earlyDeathCollision }, { 0, 7500, 1, 0 } },
        { { g_earlyStartBackwardDeath, g_earlyWaitBackwardDeath, g_earlyDeathCollision }, { 0, 7505, 1, 0 } },
        { { g_earlyStartDrowningDeath, g_earlyWaitDrowningDeath, g_earlyDrowningAndFallingCollision }, { 0, 7020, 1, 0 } },
        { { g_earlyStartFallingDeath, g_earlyWaitFallingDeath, g_earlyDrowningAndFallingCollision }, { 0, 7010, 1, 0 } },
        { { g_earlyStartClimbingDeath, g_earlyWaitClimbingDeath, g_earlyDeathCollision }, { 0, 7004, 1, 0 } },
    },
};

#if defined(VERSION_EU)
const u32 *const g_earlyRegenerationEnter = g_earlyRequestRegeneration;
#endif

const struct {
    const u32 *update;
    const u8 *collision;
    EarlyMovementSettings settings;
    EarlyMovementRow following[12];
} g_earlySequenceStates = {
    0, g_earlyDeathCollision,
    { 0, 0, 1, 0 },
    {
        { { g_earlyInitializeModelEffect, g_earlyUpdateTravel, g_earlyTravelCollision }, { 0, 2030, 1, 0 } },
        { { g_earlyClearWeaponLock, g_earlyStartMovingSequence, g_earlySequenceCollision }, { 0x8000, 2010, 2, 0 } },
        { { g_earlyResetWeaponLock, g_earlyStartStoppedSequence, g_earlySequenceCollision }, { 0x8000, 2010, 3, 0 } },
        { { g_earlyOffsetForForceMarker, g_earlyHazardDamage, g_earlyGroundCollision }, { 0, 9200, 2, 0 } },
        { { g_earlyStartFacing, g_earlyUpdateFacing, g_earlyGroundCollision }, { 0, 1, 2, 0 } },
        { { g_earlyStartRoundView, g_earlyUpdateRoundView, g_earlyGroundCollision }, { 0, 1, 2, 0 } },
        { { g_earlyStartChestburster, g_earlyWaitChestburster, g_earlyDeathCollision }, { 0, 7043, 1, 0 } },
        { { g_earlyStartSwimmingChestburster, g_earlyWaitSwimmingChestburster, g_earlyDeathCollision }, { 0, 7044, 1, 0 } },
        { { g_earlyStartRaptorChestburster, g_earlyWaitRaptorChestburster, g_earlyDeathCollision }, { 0, 7045, 1, 0 } },
        { { g_earlyStartSwimmingRaptorChestburster, g_earlyWaitSwimmingRaptorChestburster, g_earlyDeathCollision }, { 0, 7046, 1, 0 } },
        { { g_earlyStartTransitionBeforeRunEnd, g_earlyUpdateTransitionBeforeRunEnd, g_earlyGroundCollision }, { 0, 23300, 2, 0 } },
        { { g_earlySetRunEndFlag, g_earlyUpdateRunEndTransition, g_earlyGroundCollision }, { 0, 23301, 2, 0 } },
    },
};

#if defined(VERSION_EU)
const u32 *const g_earlySecondStunEnter = g_earlyResetStunAndReleaseHandles;
#endif

const struct {
    const u32 *update;
    const u8 *collision;
    EarlyMovementSettings settings;
    EarlyMovementRow following[1];
} g_earlySecondStunAndReset = {
    0, g_earlyDefaultCollision,
    { 0, 0, 1, 0 },
    {
        { { g_earlyResetStunFlags, g_earlyEmptyAfterReset, g_earlyDefaultCollision }, { 0, 0, 1, 0 } },
    },
};

const EarlyMovementTargets g_earlySecondRoundEndTargets = { g_earlyBeginRoundEndWait, g_earlyUpdateRoundEndWait, g_earlyDefaultCollision };

const struct {
    EarlyMovementSettings settings;
    EarlyMovementRow following[12];
} g_earlySecondDeathStates = {
    { 0, 0, 1, 0 },
    {
        { { g_earlyStartGroundDeath, g_earlyWaitGroundDeath, g_earlyDeathCollision }, { 0, 7000, 1, 0 } },
        { { g_earlyStartQuicksandDeath, g_earlyWaitQuicksandDeath, g_earlyDeathCollision }, { 0, 7100, 1, 0 } },
        { { g_earlyStartPrimagenDeath, g_earlyWaitPrimagenDeath, g_earlyDeathCollision }, { 0, 7101, 1, 0 } },
        { { g_earlyStartExplosiveDeath, g_earlyWaitExplosiveDeath, g_earlyDeathCollision }, { 0, 7200, 1, 0 } },
        { { g_earlyStartImpalementDeath, g_earlyWaitImpalementDeath, g_earlyDeathCollision }, { 0, 7201, 1, 0 } },
        { { g_earlyStartLavaDeath, g_earlyWaitLavaDeath, g_earlyDeathCollision }, { 0, 7400, 1, 0 } },
        { { g_earlyStartCrawlDeath, g_earlyWaitCrawlDeath, g_earlyDeathCollision }, { 0, 7005, 1, 0 } },
        { { g_earlyStartRunningDeath, g_earlyWaitRunningDeath, g_earlyDeathCollision }, { 0, 7500, 1, 0 } },
        { { g_earlyStartBackwardDeath, g_earlyWaitBackwardDeath, g_earlyDeathCollision }, { 0, 7505, 1, 0 } },
        { { g_earlyStartDrowningDeath, g_earlyWaitDrowningDeath, g_earlyDrowningAndFallingCollision }, { 0, 7020, 1, 0 } },
        { { g_earlyStartFallingDeath, g_earlyWaitFallingDeath, g_earlyDrowningAndFallingCollision }, { 0, 7010, 1, 0 } },
        { { g_earlyStartClimbingDeath, g_earlyWaitClimbingDeath, g_earlyDeathCollision }, { 0, 7011, 1, 0 } },
    },
};

#if defined(VERSION_EU)
const u32 *const g_earlySecondRegenerationEnter = g_earlyRequestRegeneration;
#endif

const struct {
    const u32 *update;
    const u8 *collision;
    EarlyMovementSettings settings;
    EarlyMovementRow following[12];
    u16 repeatedValues[12];
    f32 positions[15];
    s32 switches[16];
    f32 scales[3];
    char symbol[4];
} g_earlySecondSequenceStates = {
    0, g_earlyDeathCollision,
    { 0, 0, 1, 0 },
    {
        { { g_earlyInitializeModelEffect, g_earlyUpdateTravel, g_earlyTravelCollision }, { 0, 24109, 1, 0 } },
        { { g_earlyClearWeaponLock, g_earlyStartMovingSequence, g_earlySequenceCollision }, { 0x8000, 24105, 2, 0 } },
        { { g_earlyResetWeaponLock, g_earlyStartStoppedSequence, g_earlySequenceCollision }, { 0x8000, 24105, 3, 0 } },
        { { g_earlyOffsetForForceMarker, g_earlyHazardDamage, g_earlyGroundCollision }, { 0, 9200, 2, 0 } },
        { { g_earlyStartFacing, g_earlyUpdateFacing, g_earlyGroundCollision }, { 0, 24100, 2, 0 } },
        { { g_earlyStartRoundView, g_earlyUpdateRoundView, g_earlyGroundCollision }, { 0, 24100, 2, 0 } },
        { { g_earlyStartRequestCinemaTrack, g_earlyRequestCinemaTrack, g_earlyGroundCollision }, { 0, 7043, 2, 0 } },
        { { g_earlyStartSwimmingChestburster, g_earlyWaitSwimmingChestburster, g_earlyDeathCollision }, { 0, 7044, 1, 0 } },
        { { g_earlyStartRaptorChestburster, g_earlyWaitRaptorChestburster, g_earlyDeathCollision }, { 0, 7045, 1, 0 } },
        { { g_earlyStartSwimmingRaptorChestburster, g_earlyWaitSwimmingRaptorChestburster, g_earlyDeathCollision }, { 0, 7046, 1, 0 } },
        { { g_earlyStartTransitionBeforeRunEnd, g_earlyUpdateTransitionBeforeRunEnd, g_earlyGroundCollision }, { 0, 23300, 2, 0 } },
        { { g_earlySetRunEndFlag, g_earlyUpdateRunEndTransition, g_earlyGroundCollision }, { 0, 23301, 2, 0 } },
    },
    { 0, 299, 299, 299, 299, 299, 299, 299, 299, 299, 299, 0 },
    {
        -0.25f, 3.0f, -118.0f, 74.0f, 74.0f, -118.0f, -132.0f,
        -132.0f, 64.0f, 64.0f, 24.0f, -12.0f, -48.0f, 0.0f, 102.399994f,
    },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, 1, 1, 1, 1, 0 },
    { 400.0f, 0.35f, 0.00625f },
    "EL16",
};

#endif
