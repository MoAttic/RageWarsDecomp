#ifndef COMMON_LEVEL_GOAL_H
#define COMMON_LEVEL_GOAL_H
#include "types.h"
struct LevelGoal;
/**
 * @behavior Level goal chosen by the rule set, holding its kind (0 rounds, 1 laps, 2 single laps, 3 targets) and the target value players race or fight to.
 */
typedef struct LevelGoal {
    s32 kind;
    s32 goal;
} LevelGoal;
extern struct LevelGoal g_currentResultMode;
#endif
