#ifndef PLACEPLAYERLIGHT_PLACEPLAYERLIGHT_H
#define PLACEPLAYERLIGHT_PLACEPLAYERLIGHT_H
#include "Common/vector.h"
#include "types.h"
/**
 * Dynamic light descriptor: Gdynlight_AccumulateLightDirections reads the u16 radius; the rest is the light colour.
 * @behavior Dynamic light accumulation reads the radius of the light, and the rest is the light color.
 */
typedef struct DynLightPattern {
    u16 radius;
    u16 unusedAfterRadius;
    u8 color[4];
} DynLightPattern;
extern s32 g_hudCountInitialMoverScript[];
extern s32 g_hudLivesInitialMoverScript[];
extern s32 g_hudScoreInitialMoverScript[];
extern s32 g_hudSquadInitialMoverScript[];
extern s32 g_hudStatusWidgetSlideInMoverScript[];
extern s32 g_hudStatusWidgetLeftMoverScript[];
extern s32 g_hudStatusWidgetRightMoverScript[];
extern s32 g_hudStatusWidgetCenterMoverScript[];
extern DynLightPattern g_playerAlternateModeLightPattern;
extern DynLightPattern g_playerSecondaryLightPattern;
extern s32 k_PlaceplayerlightData[];
extern CVector3 g_playerRideBaseOffset;


/* The player effect and mode light patterns carry a different symbol name in each build. */
#if defined(VERSION_DE)
#define PLAYER_EFFECT_LIGHT_PATTERN g_playerEffectLightPatternGerman
#define PLAYER_MODE_LIGHT_PATTERN g_playerModeLightPatternGerman
#elif defined(VERSION_EU)
#define PLAYER_EFFECT_LIGHT_PATTERN g_playerEffectLightPatternEuropean
#define PLAYER_MODE_LIGHT_PATTERN g_playerModeLightPatternEuropean
#elif defined(VERSION_EU_X)
#define PLAYER_EFFECT_LIGHT_PATTERN g_playerEffectLightPatternWords
#define PLAYER_MODE_LIGHT_PATTERN g_playerModeLightPatternEuropeanX
#elif defined(VERSION_US)
#define PLAYER_EFFECT_LIGHT_PATTERN g_playerEffectLightPatternUs
#define PLAYER_MODE_LIGHT_PATTERN g_playerModeLightPatternUs
#elif defined(VERSION_US_REV1)
#define PLAYER_EFFECT_LIGHT_PATTERN g_playerEffectLightPattern
#define PLAYER_MODE_LIGHT_PATTERN g_playerModeLightPattern
#endif
extern DynLightPattern PLAYER_MODE_LIGHT_PATTERN;
extern DynLightPattern PLAYER_EFFECT_LIGHT_PATTERN;
#endif
