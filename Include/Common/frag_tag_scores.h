#ifndef COMMON_FRAG_TAG_SCORES_H
#define COMMON_FRAG_TAG_SCORES_H
#include "Ai/player_updatefragtagselection.h"
#include "Common/gameplay_camera.h"
#include "Common/particle_lighting.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/resident_event_handler.h"
#include "Common/multiplayeroptions.h"
struct Player;

extern float g_playerTargetFacingTurnThreshold;

extern float g_playerTargetFacingBodyYawPeriod;

#include "Common/rendercounters.h"
#include "Ai/Player/playerai_entermovingsequencestate_data.h"
extern const char s_playersText[];
#include "Engine/Cache/mutex.h"

struct Root;

extern float g_playerMatchCountdownDigitLimit;

extern float g_playerTargetFacingPositiveWrapThreshold;

/**
 * Heads up display globals at the sprite mode word.
 * @behavior Player_DrawMatchCountdown reads fade and takes the address of state as its timer record.
 */
struct HudGlobals {
    /** Sprite fade level. */
    u8 fade;
    u8 pad1;
    /** First byte of the display state. */
    u8 state;
};

struct Round;
typedef struct Round Round;

extern float g_playerTargetFacingBodyYawThreshold;

/**
 * Player damage state and health that drive the damage visuals.
 * @behavior The visuals read damageState and health.
 */
struct PlayerDamageVisualState {
    char pad0[0x170];
    /** Damage state byte. */
    char damageState;
    char pad171[0x5E4 - 0x171];
    /** Remaining health. */
    s32 health;
};

extern float g_playerTargetFacingYawPeriod;

/**
 * World record words past the player list.
 * @behavior Player_UpdateWorldPlayers advances spin by 5 degrees each frame and wraps it at 360.
 */
struct WorldWeaponsUpdateWorldPlayers {
    u8 pad0[0x40];
    /** Spin angle in degrees. */
    s32 spin;
};

/**
 * Receiving end of a transfer inside a player record.
 * @behavior The transfer reads index and amount.
 */
struct Receiver {
    char pad0[0x5A4];
    /** Ammo type given. */
    s32 index;
    /** Amount given. */
    s32 amount;
};

extern float g_playerMatchCountdownDigitOffsets;

/**
 * A damage over time effect on a player.
 * @behavior Damage updates count the frames down and issue the total damage over them.
 */
struct CPlayerDamageOverTime_t {
    char pad0[0x4];
    /** Frames the effect still lasts. */
    f32 m_FramesRemaining;
    /** Source of the damage. */
    void * m_pDamageSource;
    /** Total damage to deal. */
    f32 m_TotalDamage;
    /** Damage dealt so far. */
    f32 m_DamageIssued;
    /** Nonzero for the inflator effect. */
    s32 m_bIsInflator;
};

struct PlayerWorldActorTables;

typedef struct IntegerStateB4C IntegerStateB4C;

struct ViewState;

/**
 * World record lists of the players that can receive an interaction.
 * @behavior The registration loop appends to both lists up to 512 and 128 entries.
 */
struct IntegerStateB4C {
    u8 pad0[0x944];
    /** Number of entries of the first list. */
    s32 itemCount1;
    /** Entries of the second list. */
    void *secondItemSlots[128];
    /** Number of entries of the second list. */
    s32 itemCount2;
};

typedef struct CPlayerDamageOverTime_t CPlayerDamageOverTime;

/**
 * State of the running round: the state word and its rules.
 * @behavior The update loops skip their work in states 8 and 11 and read rules.
 */
struct Game {
    /** Round state. */
    s32 state;
    char pad4[0x24 - 0x4];
    /** Rules of the round. */
    CGameStatus rules;
};

typedef struct Receiver Receiver;

extern float g_playerTargetFacingNegativeWrapThreshold;

extern float g_playerMatchCountdownCenterXScale;

typedef struct HudGlobals HudGlobals;

typedef struct Game Game;

/**
 * Match words the player update reads before it opens the frontend.
 * @behavior A start press opens the frontend unless rules.locked and allowed are both set.
 */
struct MenuWeaponsUpdateWorldPlayers {
    u8 pad0[0xCC9];
    /** Nonzero while the lock of the rules applies. */
    u8 allowed;
    u8 padCCA[0x1278 - 0xCCA];
    /** Set when the frontend is opened during play. */
    s32 open;
    u8 unread127C[0x1284 - 0x127C]; /* @unread */
    /** Menu rules of the match. */
    MenuRules rules;
};

/**
 * A hit on a player: who dealt it and how much.
 * @behavior Playerai_CreditDamageSource scales amount according to the source.
 */
struct TransientPlayerDamagePacket {
    /** Actor or player that dealt the hit, or null. */
    struct Player *source;
    /** Damage amount. */
    int amount;
};

typedef struct WorldWeaponsUpdateWorldPlayers WorldWeaponsUpdateWorldPlayers;

typedef struct HudState HudState;

/**
 * Countdown timer record that starts at the display state byte.
 * @behavior Player_DrawMatchCountdown draws while timer is positive.
 */
struct HudState {
    u8 pad0[0x5D4];
    /** Match countdown time. */
    f32 timer;
};

typedef struct Player16C0 Player16C0;

extern float g_playerMatchCountdownSpriteScale;

/**
 * Marker matrices of a player record.
 * @behavior Playerai_DrawAimMarker loads the matrix of the current buffer.
 */
struct Player16C0 {
    u8 pad0[0x1640];
    /** Aim marker matrix of each display buffer. */
    UnitMtx markers[2];
};

/**
 * Ammo counts inside a player record.
 * @behavior Callers read the three leading ammo counts.
 */
struct Inventory {
    char pad0[0x5F4];
    /** Ammo of the first three weapons. */
    s16 items[3];
};

typedef struct Inventory Inventory;

typedef struct TransientPlayerDamagePacket TransientPlayerDamagePacket;

typedef struct ViewState ViewState;

typedef struct Root Root;

typedef struct MenuWeaponsUpdateWorldPlayers MenuWeaponsUpdateWorldPlayers;

struct CPlayerPool_t;
extern s32 Playerai_FindHighestScoringPlayerIndex(struct CPlayerPool_t *game);

extern float g_playerMatchCountdownDigitScales;

extern float g_playerMatchCountdownTimeScale;

typedef struct PlayerWorldActorTables PlayerWorldActorTables;

extern float g_playerMatchCountdownFractionLimit;

typedef struct PlayerDamageVisualState PlayerDamageVisualState;


extern char g_playerRideViewAngleParameters;
extern f32 g_playerRideMovementParameters;
extern CVector3 g_playerRideOffset;

void Playerai_ClearPlayerResetFlags(char *);
void Playerai_ResetAllPlayerHealth(void *);
s32 Playerai_CountEligiblePlayers(char *);
extern f32 g_fragTagRotatingBannerHalfWidth;
extern f32 g_fragTagRotatingBannerSize;
extern f32 g_fragTagRotatingViewCenterScale;
extern f32 g_fragTagRotatingViewIconOffset;
extern f32 g_fragTagChosenViewCenterScale;
extern f32 g_fragTagChosenViewIconOffset;
extern f32 g_fragTagChosenBannerHalfWidth;
extern f32 g_fragTagChosenBannerSize;
extern s32 g_pickupSavedMusicPlaybackEnabled;

extern void Gobjinst_UpdateModelBounds(void *actorStorage, s32 model);

extern void Playerai_AddReactionReserve(void *actor, f32 amount, void *source);

extern void Playerai_DrawCachedModelAndShadow(void *actorIn, s32 shadowMode);
extern s32 Gobjinst_BuildAnimatedPose(void *actorStorage, s32 resourceRequestMode);
#endif
