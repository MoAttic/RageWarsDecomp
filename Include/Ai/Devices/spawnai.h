#ifndef AI_DEVICES_SPAWNAI_H
#define AI_DEVICES_SPAWNAI_H
#include "Common/animationtriggerdefinition.h"
#include "Common/level_actor.h"
#include "types.h"

extern void SpawnAI_InitializeActorDispatch(void *levelActor, void *actorMotionState);
void SpawnAI_DispatchSpawnChoice(LevelActor *object, SpawnDispatchOwner *owner);
void SpawnAI_InitializeActionDelay(LevelActor *actor, Action *action);
void SpawnAI_InvokeActiveActorCallback(void *actor, ActorLinkCallbackEvent *callbackRecord);

#endif
