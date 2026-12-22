#include "types.h"

/* The engine reads several adjacent values relative to the first scalar.
 * Keep those pairs in the same order as the player and camera routines. */
float g_playerWeaponFireDurations[8] = { 13.0f, 21.0f, 7.0f, 3.0f, 3.0f, 23.0f, 7.0f, 8.0f };

float g_respawnPlayerInitialFade = 1.0f;
float g_respawnPlayerInitialBob = 60.0f;

f32 k_spawnNearestPlayerInitialDistance = 9999999.0f;
f32 g_spawnDistancePadding = 0.0f;

const float g_playerAimSpringAcceleration = 0.080000006f;
const float g_playerAimSpringDamping = 0.52f;
const float g_playerAimProbeDistance = -5120.0f;
const float g_playerAimLockProbeDistance = -1024.0f;
const float g_playerAimLockDelay = 11.25f;
const float g_playerAimProbeRadius = 20.48f;
const float g_playerAimTargetSpringScale = 1.25f;
const float g_playerAimTargetHeightScale = 0.75f;


/* US emits the light and counter literals with their functions. */
#if !defined(VERSION_US)
float g_playerPrimaryLightForwardOffset = 204.79999f;
float g_playerPrimaryLightHeight = 0.5f;
float g_playerPrimaryLightRadius = 1.0f;
float g_playerSecondaryLightForwardOffset = 614.39996f;
float g_playerSecondaryLightHeight = 0.5f;
float g_playerSecondaryLightRadius = 1.0f;
float g_playerRangeLightFlickerInterval = 70.0f;
float g_playerRangeLightRapidFlickerInterval = 20.0f;
float g_playerRangeLightHeight = 0.5f;
float g_playerRangeLightRadius = 1.0f;

float g_playerAmmoNumberScaleStandard = 0.9f;
float g_playerAmmoNumberOffsetStandard = -9.0f;
float g_playerAmmoNumberScaleAlternate = 1.0f;
float g_playerAmmoNumberOffsetAlternate = 10.0f;
float g_playerAmmoIconHalfWidth = 32.0f;
float g_playerAmmoCounterAIconYOffset = 8.0f;
float g_playerAmmoCounterANumberXOffset = 6.0f;
float g_playerAmmoCounterANumberYOffset = 4.0f;
float g_playerAmmoCounterBIconYOffset = 8.0f;
float g_playerAmmoCounterBNumberXOffset = 6.0f;
float g_playerAmmoCounterBNumberYOffset = 4.0f;
float g_playerAmmoCounterCIconYOffset = 8.0f;
float g_playerAmmoCounterCNumberXOffset = 6.0f;
float g_playerAmmoCounterCNumberYOffset = 4.0f;

#endif
char s_hudPlayerNameFormat[] = "%s";

const char s_flyModeOffText[] = "Fly Mode Off";

float g_playerFlyYawInputScale = 0.0043633236f;
float g_playerFlyAimEaseRate = 0.9f;
float g_playerFlyPitchInputScale = 0.0021816618f;
float g_playerFlyLateralAcceleration = 8.533333f;
float g_playerFlyReverseSpeedScale = 102.399994f;
float g_playerFlyForwardSpeedScale = 102.399994f;
float g_playerFlyForwardSpeedDecay = 17.066666f;
float g_playerFlyStrafeAcceleration = 8.533333f;
float g_playerFlyLeftSpeedScale = 102.399994f;
float g_playerFlyRightSpeedScale = 102.399994f;
float g_playerFlyStrafeSpeedDecay = 17.066666f;
float g_playerFlyRiseAcceleration = 5.9733334f;
float g_playerFlyFallAcceleration = -5.9733334f;
float g_playerFlyVerticalSpeedDecay = 11.946667f;
float g_playerFlyPositiveYawPeriod = 3.1415927f;
float g_playerFlyNegativeYawPeriod = 1.5707964f;

float g_playerTargetFacingDistanceLimit = 1024.0f;
float g_playerTargetFacingPositiveWrapThreshold = 1.5707964f;
float g_playerTargetFacingNegativeWrapThreshold = -1.5707964f;
float g_playerTargetFacingYawPeriod = 6.2831855f;
float g_playerTargetFacingTurnThreshold = 1.5707964f;
float g_playerTargetFacingBodyYawThreshold = -1.5707964f;
float g_playerTargetFacingBodyYawPeriod = 6.2831855f;

const char s_playersText[] = "Players";

float k_playerRecordDefaultPair = 437.5f;
float k_playerRecordDefaultSecond = -675.0f;
float k_playerRecordDefaultVectorValues = 0.25f;
float k_playerRecordDefaultVectorSecond = 0.1875f;
float k_playerRecordDefaultScalar = 1.5707965f;

float g_playerJumpAscentSpeedScale = 389.12f;
float g_playerJumpAscentSpeedScaleSpecial = 481.28f;
float g_playerBotJumpAscentLimit = 3.0f;
float g_playerHumanJumpAscentLimit = 3.0f;

float g_playerMotionDamping = 0.5f;

float g_playerCubicComplementUnit = 1.0f;

float g_playerMotionResetAndProbeScales = 1.0f;

float g_playerMotionProbeHeightScale = 0.5f;

float g_playerOffsetMarkerHeightScale = 0.5f;
float g_playerOffsetMarkerScale = 1.0f;

float g_playerReserveBounds_de[2] = { 4.5f, 0.5f };

s32 g_baseAmmoCapacities[8] = { 50, 50, 5, 1, 3, 1, 1, 5415 };

s32 g_pickupSavedMusicPlaybackEnabled = 0;
s32 g_pickupPlaybackReserved = 0;
