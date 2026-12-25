#ifndef AI_NAV_ROAM_H
#define AI_NAV_ROAM_H
#include "types.h"
#include "Common/small_records.h"


#include "Ai/source.h"
struct LevelActor;
extern void Nav_InitRoamingWithJumps(struct LevelActor *actor);
extern void Nav_ChooseNewRoamingGoal(void *actor);
extern void Nav_UpdateRoamingWithJumps(struct LevelActor *actor);
#endif
