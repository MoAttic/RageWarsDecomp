#ifndef COMMON_STAGEPRESET_H
#define COMMON_STAGEPRESET_H
#include "types.h"

struct StagePreset;
/**
 * Stage entry of the match being set up: recorded flag, seven opponents, score, limit, time and laps.
 * @behavior One record MUST serve the frontend, results and in game readers.
 */
struct StagePreset {
    /** Nonzero when finishing the level is recorded per save slot; also the variant code. @behavior Results MUST record the level only when it is nonzero. */
    u8 recorded;
    /** Switch states of the four stage switch models; trial results read the same bytes as up to four linked trial numbers. @behavior A zero entry MUST disable its switch and MUST name no linked trial. */
    u8 reservedAfterRecorded[4];
    /** Seven opponent records, kind first then settings. @behavior Match setup MUST read them in order. */
    u8 opponents[7][4];
    /** Target score. @behavior MUST be applied to the match rules. */
    u8 score;
    /** Match limit. @behavior MUST be applied to the match rules. */
    u8 limit;
    /** Extra match rule value. @behavior MUST be applied to the match rules. */
    u8 other;
    /** Time limit. @behavior MUST be applied to the match rules. */
    u8 time;
    u8 pad25[3];
    /** Lap count. @behavior MUST be applied to the match rules. */
    u8 laps;
};
typedef struct StagePreset StagePreset;

/**
 * Head of a level challenge record: title, opponent character and starting weapons.
 * @behavior Challenge setup MUST equip the listed weapons, and the trial catalogue MUST list them.
 */
typedef struct LevelChallenge {
    u8 pad0[2];
    /** Title text index. @behavior MUST select an existing title. */
    u16 titleIndex;
    /** Character key of the opponent. @behavior MUST name a playable character. */
    u8 character;
    /** Starting weapon item ids. @behavior MUST be read in slot order. */
    u16 weapons[8];
} LevelChallenge;

extern struct StagePreset *g_currentStagePreset;

extern s32 Random_GetStageTransitionResource(void);
#endif
