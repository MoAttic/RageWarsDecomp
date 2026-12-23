#ifndef AI_NAV_ROAM_H
#define AI_NAV_ROAM_H
#include "types.h"
#include "Common/small_records.h"


#include "Ai/source.h"
struct Shared_Actor;
extern void Nav_InitRoamingWithJumps(struct Shared_Actor *actor);
extern void Nav_ChooseNewRoamingGoal(void *actor);
extern void Nav_UpdateRoamingWithJumps(struct Shared_Actor *actor);
#endif
