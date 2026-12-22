#ifndef ENGINE_ACTOR_STATE_BITS_H
#define ENGINE_ACTOR_STATE_BITS_H
#include "types.h"
#include "Common/level_actor.h"
#include "Common/world.h"
extern void Rumble_SetActorStateBit(Shared_World *world, LevelActor *actor, s32 enabled);
extern s32 Rumble_TestActorStateBit(Shared_World *worldState, void *actorPointer);
#endif
