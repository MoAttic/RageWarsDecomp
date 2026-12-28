#ifndef COMMON_SHARED_GAMESLOT_H
#define COMMON_SHARED_GAMESLOT_H
#include "Common/player_settings.h"
#include "types.h"
#include "MenuChoice/frontend_initplaymodemenu.h"
#include "Common/rendercounters.h"
struct Shared_Game;
typedef struct Shared_Game Shared_Game;
/**
 * @behavior The run of game settings from the scene mask to the local view byte, as the actor visibility scan addresses it.
 */
typedef struct SceneVisibilitySettings {
    u32 mask;
    u8 autoSlopePitch;
    u8 controllerMode;
    u32 lightingGamma;
    u16 packedOptions;
    u8 hudFade;
    u8 stereo;
    u8 volume[3];
    u8 bloodMode;
    u8 debugMode;
    u8 local;
} SceneVisibilitySettings;
/**
 * @behavior The 0xCAC-byte game settings record that holds option bytes, unlocked levels, multiplayer rules, eight player records and match counters.
 */
struct Shared_Game {
    u32 flags;
    s32 unlockedLevels; /* 0x04: one bit per level, tested with levelBit() */
    u32 sceneMask; /* 0x08: bits tested against each actor definition */
    u8 autoSlopePitch;
    u8 controllerMode;
    u32 lightingGamma; /* 0x10 */
    u16 packedOptions; /* 0x14 */
    u8 hudFade;
    u8 stereo;
    u8 volume[3]; /* 0x18: the three audio option bytes */
    u8 bloodMode;
    u8 debugMode;
    u8 local;
    u8 maxPlayers;
    u8 twoPlayerScreenPreference;
    f32 speedFactor; /* 0x20 */
    s8 laps; /* +0x24 */
    s8 players; /* +0x25 */
    s8 trialOther; /* +0x26: Random_StartFragTagMatch */
    s8 trialScore; /* +0x27 */
    u8 multiplayerRuleBytes[3];
    u8 bonusIcon; /* +0x2B: shows the 0x2DA HUD icon */
    u8 multiWeapon[10]; /* +0x2C: one on/off byte per multiplayer weapon; rows 2..9 of the options list are [1..9] */
    u8 trainingLevelAndLapOptions[4];
    PlayerSettings defaults; /* +0x3A: the record a new player starts from */
    PlayerSettings playerSettings[8]; /* +0xD0 */
    u8 resolution; /* +0x580 */
    u8 language;
    u8 padBeforeState[0x32];
    s32 state;
    u8 padBeforeSimpleObjectsPaused[0x14];
    s32 simpleObjectsPaused; /* +0x5CC: g_simpleObjectPauseState */
    s32 playerSpawnSelector; /* +0x5D0: g_playerSpawnSelector */
    s32 unusedSpawnWord; /* +0x5D4: no function reads it */
    CGameStatus counters; /* +0x5D8 */
    /* No field lives here: other globals start at +0x690. The 0xCAC stride stays because
     * Player_UpdatePlayerCamera reads (game - 1)->flags. */
    u8 padToRecordEnd[0xCAC - 0x688];
};
extern struct Shared_Game g_gameSettings;

#endif
