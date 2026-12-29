#ifndef AI_DEVICES_DEVICECALLBACK_H
#define AI_DEVICES_DEVICECALLBACK_H
#include "Common/level_actor.h"
#include "types.h"

struct Hit;
struct Trigger;

extern unsigned int Device_GetHitStateBit(void *object);
extern void Device_EnableTriggerActor(struct Trigger *trigger);
extern void Device_DrawSpawnedModel(void *levelActor, void *spawnDispatchOwner, void *modelLookup);
extern void Device_ClearCollisionFlagsOnHit(void *levelActor, void *hitState);
extern int Device_IsHitStateBitClear(struct Hit *hitRecord);
void Device_RespondToActivation(LevelActor *actor, void *responseContext);
void Device_RequestAndSetActiveState(void *actor, void *requestContext);

#endif
