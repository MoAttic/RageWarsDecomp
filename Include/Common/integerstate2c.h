#ifndef COMMON_INTEGERSTATE2C_H
#define COMMON_INTEGERSTATE2C_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/actor_definition.h"
#include "Common/navigation_graph.h"
struct AiConfig;
struct Brain;


extern float g_actionBurstRestartRandomRange;

extern float g_actionBurstRandomRange;


extern float g_difficultyAimPositiveJitter;

struct NavigationRawByteStorage;
typedef struct NavigationRawByteStorage NavigationRawByteStorage;


extern float g_difficultyEngagementOtherMultiplier;

extern float g_actionSettingsRandomRange;

struct Shared_WeaponSlot;
typedef struct Shared_WeaponSlot Shared_WeaponSlot;


extern float g_aiCharacterSettingEasyScale;


extern float g_actionBurstAlternateDelayRandomRange;


extern float g_actionBurstPrimaryDelayRandomRange;


extern float g_aiCharacterSettingHardScale;

extern float g_difficultyAimNegativeJitter;

extern float g_aiCharacterSettingBaseScale;

extern float g_aiAttackRangeEasyScale;

extern float g_aiAggressionEasyScale;


extern float g_meterActionEffectDistanceLimit;

extern float g_actionPulseChanceRandomRange;

extern float g_aiAttackRangeHardScale;


extern float g_difficultyEngagementDefaultMultiplier;


extern float g_actionPulseChanceBase;


struct Shared_Arg0;
typedef struct Shared_Arg0 Shared_Arg0;


struct Shared_Arg0;
/**
 * The navigation graph as object linking sees it.
 * @behavior Linking MUST visit every search node of the graph.
 */
struct Shared_Arg0 {
    /** The graph. @behavior Its points and search nodes MUST be loaded. */
    CNavData graph;
};


extern float g_alternatingActionWaitRandomScale;


extern float g_meterActionChanceBase;


extern float g_meterActionChanceRandomRange;

extern float g_timedActionWaitRandomScale;

extern float g_aiAggressionBaseScale;


struct NavigationRawByteStorage;
/**
 * A byte window onto loaded navigation data.
 * @behavior Indexing MUST stay inside the loaded data.
 */
struct NavigationRawByteStorage {
    /** First byte of the storage. @behavior Readers MUST index from it within the loaded data. */
    char bytes[1];
};


extern float g_actionBurstAlternateChance;

struct Shared_WeaponSlot;
/**
 * A level actor as object linking sees it.
 * @behavior Linking MUST match the actor type or model against the point.
 */
struct Shared_WeaponSlot {
    /** The actor. @behavior Its definition MUST give the model index. */
    LevelActor actor;
};

struct Shared_WeaponSlot;


struct AiController;
struct AiConfig;
struct Brain;
extern void Portal_UpdateAlternatingActionBursts(struct AiController *controller, struct AiConfig *aiConfig);

extern void Portal_InitializeRandomActionSettings(void *object, void *settings);


extern float g_difficultyEngagementScale;

struct Controls;

extern float g_portalEngagementScale;


extern float g_aiAggressionHardScale;


extern float g_actionBurstAlternateAngleLimit;


extern float g_aiAttackRangeBaseScale;


extern void Portal_UpdateMeterGatedActionBurst(void *object, void *settings);


extern void Portal_UpdateCountedEffectAction(struct Brain *controller, struct AiConfig *config);

extern float g_alternatingActionTargetRange;


extern void Portal_UpdateRandomActionPulse(void *controller, void *settings);


extern void Portal_UpdateTimedActionBurst(void *controller, void *settings);


extern void Portal_UpdateHeldActionBurst(void *controller, void *settings);

extern float g_actionBurstPrimaryAngleLimit;


#include "Common/ai_behaviour_types.h"
/**
 * A character definition as the computer player reads it.
 * @behavior Difficulty scaling MUST start from these character values.
 */
typedef struct AiCharacterDefinition {
    /** Common definition header. @behavior MUST describe a character. */
    ActorDefinitionHeader header;
    /** Starting health. @behavior Spawning MUST shift it into health units. */
    s32 startHealth; /* 0x18 */
    /** Words the computer player does not read. @behavior AI code MUST NOT depend on them. */
    s32 wordsBeforeAggression[3];
    /** Aggression. @behavior MUST be scaled by difficulty before use. */
    f32 aggression; /* 0x28 */
    /** Engagement. @behavior MUST be scaled by difficulty before use. */
    f32 engagement; /* 0x2C */
    /** Attack range. @behavior MUST be scaled by difficulty before use. */
    f32 attackRange; /* 0x30 */
    /** Character specific setting. @behavior MUST be scaled by difficulty before use. */
    f32 characterSetting; /* 0x34 */
    /** Words the computer player does not read. @behavior AI code MUST NOT depend on them. */
    s32 wordsBeforeResourceFlags[3];
    /** Resource flag bits. @behavior Resource loading MAY test them. */
    u32 resourceFlagBits; /* 0x44 */
    /** Word the computer player does not read. @behavior AI code MUST NOT depend on it. */
    s32 wordBeforeLoadout;
    /** Starting weapon item ids. @behavior The second entry's low half MUST name the starting weapon. */
    u32 loadout[4]; /* 0x4C */
} AiCharacterDefinition;
/**
 * Timing settings of one computer player action.
 * @behavior Each roll MUST add a spread share to its base.
 */
typedef struct AiConfig {
    /** Base delay between attacks. @behavior Rolls MUST add it to the spread roll. */
    s32 primaryDelayBase; /* 0x0 */
    /** Spread of that delay. @behavior Rolls MUST stay within it. */
    s32 primaryDelaySpread; /* 0x4 */
    /** Base length of an attack. @behavior Rolls MUST add it to the spread roll. */
    s32 primaryDurationBase; /* 0x8 */
    /** Spread of that length. @behavior Rolls MUST stay within it. */
    s32 primaryDurationSpread; /* 0xC */
    /** Base countdown to the alternate phase. @behavior Rolls MUST add it to the spread roll. */
    s32 alternateCountdownBase; /* 0x10 */
    /** Spread of that countdown. @behavior Rolls MUST stay within it. */
    s32 alternateCountdownSpread; /* 0x14 */
    /** Pulse roll threshold. @behavior A pulse MUST need a roll above it. */
    s32 pulseChancePercent; /* 0x18 */
    /** Base delay of the alternate phase. @behavior Rolls MUST add it to the spread roll. */
    s32 alternateDelayBase; /* 0x1C */
    /** Spread of that delay. @behavior Rolls MUST stay within it. */
    s32 alternateDelaySpread; /* 0x20 */
    /** Base length of the alternate phase. @behavior Rolls MUST add it to the spread roll. */
    s32 alternateDurationBase; /* 0x24 */
    /** Spread of that length. @behavior Rolls MUST stay within it. */
    s32 alternateDurationSpread; /* 0x28 */
    /** Base meter cooldown. @behavior Rolls MUST add it to the spread roll. */
    s32 meterCooldownBase; /* 0x2C */
    /** Spread of that cooldown. @behavior Rolls MUST stay within it. */
    s32 meterCooldownSpread; /* 0x30 */
    /** Meter roll threshold. @behavior A burst MUST need a roll above it. */
    s32 meterThreshold; /* 0x34 */
} AiConfig;
#endif
