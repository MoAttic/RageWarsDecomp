#ifndef AI_NAV_ATTACKTARGET_H
#define AI_NAV_ATTACKTARGET_H
#include "Common/ai_behaviour_types.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct AiController;

s32 Nav_CollectEnemyTargets(struct AiController *brain);
s32 Nav_EvaluateAttackTarget(AiController *brain, s32 index);

#endif
