#ifndef ACHIEVE_MATCH_H
#define ACHIEVE_MATCH_H
#include "Pr/ultratypes.h"
#include "types.h"

extern char *Match_GetResultText(s32 result);
extern s32 Match_ApplyLevelCompletionReward(s32 index);
extern void Match_UpdateMatchCounters(s32 playerIndex, s32 counterIndex);
extern char *Match_UpdateRankText(s32);

#endif
