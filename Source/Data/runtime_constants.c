#include "types.h"

f32 g_barrelApproachClearance = 51.199997f;
s32 g_multiplayerItemRenderState = -1;
f32 g_playerOutOfBoundsAndMarkerHeightConstants = 5120.0f;
f32 g_playerSurfaceAudioHeightScale = 0.0009765625f;
f32 g_playerSurfaceAudioHeightThreshold = 1024.0f;
s32 g_profileGameSpeedSelection = 5;
struct {
    char miniGames[12];
    char blank[8];
    char trapShoot[11];
    u8 residue[5];
} g_profileGameSpeedSelectionTail = {
    "MiniGames", "BLANK", "Trap Shoot",
#if defined(VERSION_US)
    { ':', '\\', 'P', 'r', 'o' }
#elif defined(VERSION_US_REV1)
    { 'A', 'N', 'T', 'E', 'D' }
#elif defined(VERSION_DE)
    { 0xCC, 0x41, 0xC0, 0, 0 }
#elif defined(VERSION_EU)
    { 0xF8, 0, 0x40, 0xB1, 8 }
#elif defined(VERSION_EU_X)
    { 0x24, 0x8F, 0xB4, 0, 0x20 }
#endif
};
f32 k_actionFadeStrengthScale = 8.5f;
f32 k_breakableDamageScale = 0.007874016f;
f32 k_turretStateTimeout = 675.0f;
f32 k_xmathAtanQuadrantOffsets[] = { 0.0f, 3.1415927f, 0.0f, -3.1415927f };

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
f32 g_actorApproachRadiusMargin = 51.199997f;
f32 g_barrelInitialBestTargetDistance = 3.4028235e+38f;
f32 k_barrelTargetAimOffsets[] = { 51.199997f, 3.1415927f };
#endif

char g_audioEnvelopeSourceAssertText[4] = "EX";

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const f32 g_barrelFlaggedEffectRandomRanges[] = { 450.0f };
f32 k_barrelPrimarySoundRandomMaximum = 600.0f;
f32 k_barrelSecondarySoundRandomMaximum = 600.0f;
f32 k_barrelSecondarySoundRandomMinimum = 450.0f;
#endif

f32 g_effectContributionInitialScale[] = { 255.0f, 255.0f };
f32 k_turretInitialSpeeds[] = { -1.5707965f, -1.5707965f };
s32 g_frontendActiveVideoModeIndex = -1;
f32 g_playerRideBumpThreshold = 400.0f;
f32 g_playerSurfaceAudioBaseLevel = 1.0f;
f32 g_menuDefaultEventWord = 1.0f;
f64 g_menuTimeTickScale = 1000.0;
/* The remaining four coefficients follow in the SDK sine table. */
const f64 g_sinePolynomialCoefficients[] = { 1.0 };

f32 g_playerAimMarkerDepth = 3.0f;
/* The camera selects the second set of four sprite corners. */
f32 g_hudSpriteHorizontalOffsets[8] = {
    -118.0f, 74.0f, 74.0f, -118.0f,
    -132.0f, -132.0f, 64.0f, 64.0f,
};
f32 g_hudPlayerMarkerHorizontalOffsets[3] = { 24.0f, -12.0f, -48.0f };

const u8 g_formatUppercaseHexDigits[20] = "0123456789ABCDEF";

#if defined(VERSION_US_REV1)
f32 k_damageOverlayDistanceAndAngle[] = { 384.0f, 1.5707965f };
f32 k_barrelOverlayScales[] = { 1024.0f, 0.5f, 0.5f };
/* Low addresses of the three return sequences in Level_GetScreenEventTable. */
extern char addrLow_Level_GetScreenEventTablePlayerCountCase[];
extern char addrLow_Level_GetScreenEventTablePakActionCase[];
extern char addrLow_Level_GetScreenEventTableExtraOptionsCase[];
char *g_levelScreenEventCases[] = {
    addrLow_Level_GetScreenEventTablePlayerCountCase,
    addrLow_Level_GetScreenEventTablePakActionCase,
    addrLow_Level_GetScreenEventTableExtraOptionsCase
};
f32 k_initialDialogScale = 120.0f;
#endif

#if defined(VERSION_US)
/* The preview copies the first 24 bytes into each lighting slot. */
struct {
    u8 ambient[8];
    u8 diffuse[8];
    u8 direction[8];
    char suffix[8];
} g_menuModelPreviewLighting = {
    { 150, 150, 150, 0, 150, 150, 150, 0 },
    { 200, 200, 200, 0, 200, 200, 200, 0 },
    { 0, 0, 50 },
    "ON_CHARG"
};
f32 g_playerAmmoCounterANumberXOffset = 6.0f;
f32 g_playerAmmoCounterANumberYOffset = 4.0f;
f32 g_playerAmmoCounterBNumberXOffset = 6.0f;
f32 g_playerAmmoCounterBNumberYOffset = 4.0f;
f32 g_playerAmmoCounterCNumberXOffset = 6.0f;
f32 g_playerAmmoCounterCNumberYOffset = 4.0f;
f32 g_playerAmmoNumberOffsetAlternate = 10.0f;
f32 g_playerAmmoNumberOffsetStandard = -9.0f;
f32 g_playerAmmoNumberScaleAlternate = 1.0f;
f32 g_playerAmmoNumberScaleStandard = 0.9f;
f32 g_playerPrimaryLightForwardOffset = 204.79999f;
f32 g_playerPrimaryLightRadius = 1.0f;
f32 g_playerRangeLightFlickerInterval = 70.0f;
f32 g_playerRangeLightRadius = 1.0f;
f32 g_playerRangeLightRapidFlickerInterval = 20.0f;
f32 g_playerSecondaryLightForwardOffset = 614.39996f;
#endif

#if defined(VERSION_US)
const char g_profileEquateEndFragment[12] = "equ\004.eosR";
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
char g_profileQuantityFormat[8] = "%02d";
#endif

#if defined(VERSION_DE) || defined(VERSION_US)
s32 g_frontendMenuModelFlag = 1;
#endif

#if defined(VERSION_DE)
char g_profilePaddedQuantityFormat[8] = "\0\0\0\0%3d";
#endif

#if defined(VERSION_EU_X)
s32 g_matchOptionValues[] = { 24, 25, 28 };
#elif defined(VERSION_US_REV1)
/* These gaps duplicate literals one 4 KiB page later, from player damage and
 * Camera_AnimateViewColorsAndLight respectively. */
const f32 g_aimJitterDamageScaleFill[2] = { 0.25f, 256.0f };
const f32 g_patrolCameraColorFill[3] = { 64.0f, 48.0f, 255.0f };
s32 g_matchOptionValues[] = { 2, 3, 8 };
#endif
