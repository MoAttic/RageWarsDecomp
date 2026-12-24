#ifndef COMMON_STAGEPRESET_H
#define COMMON_STAGEPRESET_H
#include "types.h"

struct StagePreset;
/**
 * @behavior Stage entry of the match being set up, holding recorded flag, seven opponent records, score, limit, time and laps.
 * One record serves frontend, results and in-game readers.
 */
struct StagePreset {
    u8 recorded;           /* nonzero when finishing the level is recorded per save slot; also the variant code */
    u8 reservedAfterRecorded[4];
    u8 opponents[7][4];    /* seven opponent records: kind first, then the opponent's settings */
    u8 score;
    u8 limit;
    u8 other;
    u8 time;
    u8 reservedAfterTime[3];
    u8 laps;
};
typedef struct StagePreset StagePreset;

/**
 * @behavior Head of a level's challenge record, holding its title index, the opponent's character key and the starting weapon item ids.
 */
typedef struct LevelChallenge {
    u16 unusedHead;
    u16 titleIndex;
    u8 character;
    u8 unusedAfterCharacter;
    u16 weapons[8];
} LevelChallenge;

extern struct StagePreset *g_currentStagePreset;

extern s32 Random_GetStageTransitionResource(void);
#endif
